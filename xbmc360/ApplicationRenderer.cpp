//#include "system.h"
#include "utils\log.h"
#include "Application.h"
#include "ApplicationRenderer.h"
#include "guilib\GUIImage.h"
#include "guilib\GUITextureD3D.h"
#include "AdvancedSettings.h"
#include "guilib\GUIWindowManager.h"
#include "utils\SingleLock.h"
#include "utils\TimeUtils.h"

CApplicationRenderer g_ApplicationRenderer;

CApplicationRenderer::CApplicationRenderer(void)
{
}

CApplicationRenderer::~CApplicationRenderer()
{
	Stop();
}

void CApplicationRenderer::OnStartup()
{
	m_time = CTimeUtils::timeGetTime();
	m_enabled = true;
	m_busyShown = false;
	m_explicitbusy = 0;
	m_busycount = 0;
	m_prevbusycount = 0;
	m_lpSurface = NULL;
	m_pWindow = NULL;
	m_Resolution = g_graphicsContext.GetVideoResolution();
}

void CApplicationRenderer::OnExit()
{
	m_busycount = m_prevbusycount = m_explicitbusy = 0;
	m_busyShown = false;

	if (m_pWindow) m_pWindow->Close(true);
	m_pWindow = NULL;

	SAFE_RELEASE(m_lpSurface);
}

void CApplicationRenderer::Process()
{
	int iWidth = 0;
	int iHeight = 0;
	int iLeft = 0;
	int iTop = 0;

	while (!m_bStop)
	{
		if (!m_enabled || g_graphicsContext.IsFullScreenVideo())
		{
			Sleep(50);
			continue;
		}

		if (!m_pWindow || iWidth == 0 || iHeight == 0 || m_Resolution != g_graphicsContext.GetVideoResolution())
		{
			m_pWindow = (CGUIDialogBusy*)g_windowManager.GetWindow(WINDOW_DIALOG_BUSY);
			
			if (m_pWindow)
			{
				m_pWindow->Initialize();//need to load the window to determine size.
				
				if (m_pWindow->GetID() == WINDOW_INVALID)
				{
					//busywindow couldn't be loaded so stop this thread.
					m_pWindow = NULL;
					m_bStop = true;
					break;
				}

				SAFE_RELEASE(m_lpSurface);
				FRECT rect = m_pWindow->GetScaledBounds();
				m_pWindow->ClearAll(); //unload

				iLeft = (int)floor(rect.left);
				iTop =  (int)floor(rect.top);
				iWidth = (int)ceil(rect.right - rect.left);
				iHeight = (int)ceil(rect.bottom - rect.top);

				// make sure we scale these to within the actual available space on screen
				if (iLeft < 0) iLeft = 0;
				if (iTop < 0) iTop = 0;
				if (iLeft >= g_graphicsContext.GetWidth()) iLeft = g_graphicsContext.GetWidth() - 1;
				if (iTop >= g_graphicsContext.GetHeight()) iTop = g_graphicsContext.GetHeight() - 1;
				if (iTop + iHeight > g_graphicsContext.GetHeight()) iHeight = g_graphicsContext.GetHeight() - iTop;
				if (iLeft + iWidth > g_graphicsContext.GetWidth()) iWidth = g_graphicsContext.GetWidth() - iLeft;

				m_Resolution = g_graphicsContext.GetVideoResolution();
			}
		}

		float t0 = (1000.0f/(float)g_graphicsContext.GetFPS());
		float t1 = m_time + t0; //time when we expect a new render
		float t2 = (float)CTimeUtils::timeGetTime();
		
		if (t1 < t2) //we're late rendering
		{
			try
			{
				if (CTimeUtils::timeGetTime() >= (m_time + g_advancedSettings.m_busyDialogDelay))
				{
					CSingleLock lockg (g_graphicsContext);
					
					// Xbox 360 port: the D3D device is thread owned, hold TLock() for the device calls below
					g_graphicsContext.TLock();
					
					if (m_prevbusycount != m_busycount)
					{
						g_graphicsContext.TUnlock();
						Sleep(1);
						continue;
					}
					
					if (!m_pWindow || iWidth == 0 || iHeight == 0)
					{
						g_graphicsContext.TUnlock();
						lockg.Leave();
						Sleep(1000);
						continue;
					}
					
					if (m_Resolution != g_graphicsContext.GetVideoResolution())
					{
						g_graphicsContext.TUnlock();
						continue;
					}
					
					if (m_busycount > 0) m_busycount--;
					//no busy indicator if a progress dialog is showing
					
					if ((g_windowManager.HasModalDialog() && (g_windowManager.GetTopMostModalDialogID() != WINDOW_VIDEO_INFO) && (g_windowManager.GetTopMostModalDialogID() != WINDOW_MUSIC_INFO)) || (g_windowManager.GetTopMostModalDialogID() == WINDOW_DIALOG_PROGRESS))
					{
						//TODO: render progress dialog here instead of in dialog::Progress
						m_time = CTimeUtils::timeGetTime();
						g_graphicsContext.TUnlock();
						lockg.Leave();
						Sleep(1);
						continue;
					}
					
					if (m_lpSurface == NULL)
					{
						D3DSURFACE_DESC desc;
						LPDIRECT3DTEXTURE9 lpSurfaceFront = NULL;
						
						// Xbox 360 port: the front buffer is the picture on screen, and on the 360
						// GetFrontBuffer() hands it back as a texture. It is the same buffer the
						// original's Xbox path reads with GetBackBuffer( -1, ... ). The back buffer
						// is no use here: it is blank once it has been presented.
						if (SUCCEEDED(g_graphicsContext.Get3DDevice()->GetFrontBuffer( &lpSurfaceFront)) && lpSurfaceFront)
						{
							lpSurfaceFront->GetLevelDesc( 0, &desc );
							iLeft = 0;
							iTop = 0;
							iWidth = desc.Width;
							iHeight = desc.Height;
						}
						else
						{
							SAFE_RELEASE(lpSurfaceFront);
							g_graphicsContext.TUnlock();
							lockg.Leave();
							Sleep(1000);
							continue;
						}
						
						if (!SUCCEEDED(CreateImageSurface(iWidth, iHeight, desc.Format, &m_lpSurface)))
						{
							SAFE_RELEASE(lpSurfaceFront);
							g_graphicsContext.TUnlock();
							lockg.Leave();
							Sleep(1000);
							continue;
						}
						
						//copy the screen; only the whole front buffer can be untiled in one go
						if (!CopySurface(lpSurfaceFront, NULL, m_lpSurface, NULL))
						{
							SAFE_RELEASE(lpSurfaceFront);
							SAFE_RELEASE(m_lpSurface);
							g_graphicsContext.TUnlock();
							lockg.Leave();
							Sleep(1000);
							continue;
						}
						
						SAFE_RELEASE(lpSurfaceFront);
					}
					
					g_graphicsContext.Get3DDevice()->BeginScene();
					
					// Xbox 360 port: the GUI is shader based, set its render states for this frame
					g_graphicsContext.ApplyStateBlock();
					
					//copy dialog background to backbuffer
					const RECT rc = { iLeft, iTop, iLeft + iWidth, iTop + iHeight };
					const RECT rcDest = { iLeft, iTop, iLeft + iWidth, iTop + iHeight };
					
					// Xbox 360 port: the saved screen is drawn straight onto the back buffer, so it is
					// the destination here and there is no source surface, unlike the original, which
					// copied from m_lpSurface onto the back buffer it had fetched.
					if (!CopySurface(NULL, &rc, m_lpSurface, &rcDest))
					{
						g_graphicsContext.Get3DDevice()->EndScene();
						g_graphicsContext.TUnlock();
						lockg.Leave();
						Sleep(1000);
						continue;
					}
					
					if (!m_busyShown)
					{
						m_pWindow->Show();
						m_busyShown = true;
					}
					
					m_pWindow->Render();

					g_graphicsContext.Get3DDevice()->EndScene();
					//D3DSWAPEFFECT_DISCARD is used so we can't just present the busy rect but can only present the entire screen.
					g_graphicsContext.Get3DDevice()->Present( NULL, NULL, NULL, NULL );
					g_graphicsContext.TUnlock();
				}
				m_busycount++;
				m_prevbusycount = m_busycount;
			}
			catch (...)
			{
				CLog::Log(LOGERROR, __FUNCTION__" - Exception caught when  busy rendering");
				SAFE_RELEASE(m_lpSurface);
				// Xbox 360 port: pairs the TLock() at the top of this block, which every other exit
				// does for itself.
				g_graphicsContext.TUnlock();
			}
		}
		Sleep(1);
	}
}

// Xbox 360 port: replaces the Xbox 1 CreateImageSurface(). The front buffer is a texture on the
// 360, so the copy of it is a texture too.
HRESULT CApplicationRenderer::CreateImageSurface(UINT Width, UINT Height, D3DFORMAT Format, LPDIRECT3DTEXTURE9* ppTexture)
{
	// A linear copy of the front buffer's format: the front buffer is tiled, and a linear texture
	// is the kind that can be locked and written by the CPU.
	Format = (D3DFORMAT)MAKELINFMT(Format);

	return g_graphicsContext.Get3DDevice()->CreateTexture(Width, Height, 1, 0, Format, D3DPOOL_MANAGED, ppTexture, NULL);
}

// Xbox 360 port: replaces the Xbox 1 CopyRects() / D3DXLoadSurfaceFromSurface(). Neither exists
// on the 360, and both lock their source, which the EDRAM back buffer refuses. The front buffer
// is not in EDRAM: it is a tiled texture in memory that can be locked, which is how the XDK's
// ASFWriter sample captures the screen.
bool CApplicationRenderer::CopySurface(LPDIRECT3DTEXTURE9 pTexture, const RECT* rcSource, LPDIRECT3DTEXTURE9 pTextureDest, const RECT* rcDest)
{
	if (pTexture)
	{
		// Saving the screen: read the front buffer and untile it into the copy, as ASFWriter does.
		// The whole buffer is taken in one go, so the source rectangle is ignored.
		D3DSURFACE_DESC desc;

		if (FAILED(pTexture->GetLevelDesc(0, &desc)))
			return false;

		// Xbox 360 port: only the tiled front buffer can be untiled. Once this thread has presented
		// a busy frame of its own, GetFrontBuffer() hands back that frame, which is linear. It is
		// not the screen that was underneath the dialog, so it is refused rather than copied.
		if (!(desc.Format & D3DFORMAT_TILED_MASK))
			return false;

		D3DLOCKED_RECT tiled, linear;

		if (FAILED(pTexture->LockRect(0, &tiled, NULL, D3DLOCK_READONLY)))
			return false;

		HRESULT hr = pTextureDest->LockRect(0, &linear, NULL, 0);

		if (SUCCEEDED(hr))
		{
			XGUntileSurface(linear.pBits, linear.Pitch, NULL, tiled.pBits, desc.Width, desc.Height, NULL, 4);
			pTextureDest->UnlockRect(0);
		}

		pTexture->UnlockRect(0);
		return SUCCEEDED(hr);
	}

	// Restoring the saved screen: drawn with the same quad and shaders as every other texture
	// in the GUI, so the CPU never reads the pixels back.
	D3DSURFACE_DESC desc;

	if (FAILED(pTextureDest->GetLevelDesc(0, &desc)))
		return false;

	CRect screenRect((float)rcDest->left, (float)rcDest->top, (float)rcDest->right, (float)rcDest->bottom);
	CRect textureRect((float)rcSource->left / (float)desc.Width, (float)rcSource->top / (float)desc.Height,
		(float)rcSource->right / (float)desc.Width, (float)rcSource->bottom / (float)desc.Height);

	CGUITextureD3D::DrawTexture(pTextureDest, screenRect, textureRect);
	return true;
}


void CApplicationRenderer::UpdateBusyCount()
{
	if (m_busycount == 0)
	{
		m_prevbusycount = 0;
	}
	else
	{
		m_busycount--;
		m_prevbusycount = m_busycount;

		if (m_pWindow && m_busyShown)
		{
			m_busyShown = false;
			m_pWindow->Close();
		}
	}
}

void CApplicationRenderer::Render(bool bFullscreen)
{
	CSingleLock lockg (g_graphicsContext);
	
	Disable();
	UpdateBusyCount();
	SAFE_RELEASE(m_lpSurface);

	if(bFullscreen)
	{
		g_application.DoRenderFullScreen();
	}
	else
	{
		g_application.DoRender();
	}

	m_time = CTimeUtils::timeGetTime();
	Enable();
}

void CApplicationRenderer::Enable()
{
	m_enabled = true;
}

void CApplicationRenderer::Disable()
{
	m_enabled = false;
}

bool CApplicationRenderer::Start()
{
	if (g_advancedSettings.m_busyDialogDelay <= 0) return false; //delay of 0 is considered disabled.
	Create();
	return true;
}

void CApplicationRenderer::Stop()
{
	StopThread();
}

bool CApplicationRenderer::IsBusy() const
{
	return ((m_explicitbusy > 0) || m_busyShown);
}

void CApplicationRenderer::SetBusy(bool bBusy)
{
	if (g_advancedSettings.m_busyDialogDelay <= 0) return; // Never show it if disabled.
	
	bBusy?m_explicitbusy++:m_explicitbusy--;

	if (m_explicitbusy < 0) m_explicitbusy = 0;
	
	if (m_pWindow)
	{
		if (m_explicitbusy > 0)
			m_pWindow->Show();
		else
			m_pWindow->Close();
	}
}

