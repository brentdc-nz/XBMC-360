#include "PixelShaderRendererXenos.h"
#include "..\..\guilib\GUIWindowManager.h"
#include "..\..\Application.h"
#include "..\..\guilib\GraphicContext.h"
#include "..\..\utils\Log.h"
#include "..\..\Settings.h"

// High quality pixel shader renderer for the Xenos GPU (Xbox 360).
//
// The XBMC "render method" setting has always offered a low quality and a high
// quality shader renderer (RENDER_LQ_RGB_SHADER / RENDER_HQ_RGB_SHADER). On the
// original Xbox the HQ path was CRGBRenderer, a CPU interleave + lookup table
// shader that existed only because the NV2A could not do the YUV->RGB maths in
// one pass. Xenos can, so the HQ path here is the same single pass pixel shader
// technique as CPixelShaderRenderer, tuned for the 360:
//   * the Y, U and V planes are linear textures (D3DFMT_LIN_L8) with a 32 texel
//     aligned pitch, which Xenos samples directly, so the CPU writes rows in
//     plain linear order with no swizzle cost (a tiled D3DFMT_L8 texture would
//     make LockRect hand back tiled memory and scramble the picture);
//   * the planes are triple buffered, so the decoder writes one set while the
//     GPU samples the previous one (CXBoxRenderer's NUM_BUFFERS scheme);
//   * the colour conversion is a single ps_3_0 pass with no CPU interleave and
//     no lookup textures;
//   * the quad is built with the same half texel screen offset and chroma
//     siting offset as CXBoxRenderer::RenderLowMem, so texel alignment and
//     chroma position match the original Xbox output.

namespace PixelShaderRendererXenosShaders
{
//-------------------------------------------------------------------------------------
// Vertex shader: screen pixel -> clip space via matWVP (same contract as the GUI)
//-------------------------------------------------------------------------------------
const char* g_strVertexShaderProgram =
	" float4x4 matWVP : register(c0);              "
	"                                              "
	" struct VS_IN                                 "
	" {                                            "
	"     float4 ObjPos   : POSITION;              "
	"     float2 TexCoord : TEXCOORD0;             "
	" };                                           "
	"                                              "
	" struct VS_OUT                                "
	" {                                            "
	"     float4 ProjPos  : POSITION;              "
	"     float2 TexCoord : TEXCOORD0;             "
	" };                                           "
	"                                              "
	" VS_OUT main( VS_IN In )                      "
	" {                                            "
	"     VS_OUT Out;                              "
	"     Out.ProjPos = mul( matWVP, In.ObjPos );  "
	"     Out.TexCoord = In.TexCoord;              "
	"     return Out;                              "
	" }                                            ";

//-------------------------------------------------------------------------------------
// Pixel shader: ITU-R BT.601 limited range YUV -> full range RGB, one pass.
// The texel centre offsets (c0) line the chroma samples up with luma exactly
// like RenderLowMem's CHROMAOFFSET_HORIZ did on the NV2A.
//-------------------------------------------------------------------------------------
const char* g_strPixelShaderProgram =
" sampler2D  YTexture : register( s0 );         "
" sampler2D  UTexture : register( s1 );         "
" sampler2D  VTexture : register( s2 );         "
" float4      TexelSize : register( c0 );       "
"                                              "
" struct PS_IN                                 "
" {                                            "
"     float2 Uv : TEXCOORD0;                    "
" };                                           "
"                                              "
" float4 main( PS_IN In ) : COLOR              "
" {                                            "
"     float2 chromaUv = In.Uv + TexelSize.xy;   "
"     float Y = tex2D( YTexture, In.Uv ).r;     "
"     float U = tex2D( UTexture, chromaUv ).r;  "
"     float V = tex2D( VTexture, chromaUv ).r;  "
"                                              "
"     float Yn = 1.164 * ( Y - 0.0625 );        "
"     float R  = Yn + 1.596 * ( V - 0.5 );      "
"     float G  = Yn - 0.391 * ( U - 0.5 ) - 0.813 * ( V - 0.5 ); "
"     float B  = Yn + 2.018 * ( U - 0.5 );      "
"                                              "
"     return float4( R, G, B, 1.0 );            "
" }                                            ";
}

#define CHROMAOFFSET_HORIZ 0.25f

CPixelShaderRendererXenos::CPixelShaderRendererXenos(LPDIRECT3DDEVICE9 pDevice)
{
	m_pd3dDevice = pDevice;

	m_pVertexDecl = NULL;
	m_pVertexShader = NULL;
	m_pPixelShader = NULL;

	for (int i = 0; i < PIXELSHADER_NUM_BUFFERS; i++)
		m_pFrameY[i] = m_pFrameU[i] = m_pFrameV[i] = NULL;

	m_iSourceWidth = 0;
	m_iSourceHeight = 0;
	m_iTextureWidth = 0;
	m_iTextureHeight = 0;

	m_iScreenWidth = 0;
	m_iScreenHeight = 0;

	m_iActiveWidth = 0;
	m_iActiveHeight = 0;
	m_iActivePosX = 0;
	m_iActivePosY = 0;

	m_fSourceFrameRatio = 1.0f;
	memset(&rd, 0, sizeof(rd));

	m_bInitialized = false;
	m_bConfigured = false;
	m_bPrepared = false;
	m_bImageLocked = false;

	m_iYV12RenderBuffer = 0;
	m_iYV12DecodeBuffer = 0;
}

CPixelShaderRendererXenos::~CPixelShaderRendererXenos()
{
}

void CPixelShaderRendererXenos::Update(bool bPauseDrawing)
{
	if (!m_bConfigured) return;

	CSingleLock lock(g_graphicsContext);
	ManageDisplay();
}

void CPixelShaderRendererXenos::RenderUpdate(bool clear, DWORD flags, DWORD alpha)
{
	if (!m_bConfigured) return;

	ManageDisplay();

	if(clear)
	{
		g_graphicsContext.TLock();
		m_pd3dDevice->Clear( 0L, NULL, D3DCLEAR_TARGET, 0xff000000, 1.0f, 0L );
		g_graphicsContext.TUnlock();
	}

	Render();
}

bool CPixelShaderRendererXenos::PreInit()
{
	if(!m_pd3dDevice)
		return false;

	if(m_bInitialized)
		return true;

	m_bConfigured = false;

	m_iScreenWidth = g_graphicsContext.GetWidth();
	m_iScreenHeight = g_graphicsContext.GetHeight();

	ID3DXBuffer* pVertexShaderCode = NULL;
	ID3DXBuffer* pVertexErrorMsg = NULL;
	ID3DXBuffer* pPixelShaderCode = NULL;
	ID3DXBuffer* pPixelErrorMsg = NULL;

	D3DXCompileShader(PixelShaderRendererXenosShaders::g_strVertexShaderProgram,
		(UINT)strlen(PixelShaderRendererXenosShaders::g_strVertexShaderProgram),
		NULL, NULL, "main", "vs_3_0", 0,
		&pVertexShaderCode, &pVertexErrorMsg, NULL);

	D3DXCompileShader(PixelShaderRendererXenosShaders::g_strPixelShaderProgram,
		(UINT)strlen(PixelShaderRendererXenosShaders::g_strPixelShaderProgram),
		NULL, NULL, "main", "ps_3_0", 0,
		&pPixelShaderCode, &pPixelErrorMsg, NULL);

	if (!pVertexShaderCode || !pPixelShaderCode)
	{
		CLog::Log(LOGERROR, "%s - shader compilation failed (vs:%s ps:%s)", __FUNCTION__,
			pVertexErrorMsg ? (const char*)pVertexErrorMsg->GetBufferPointer() : "ok",
			pPixelErrorMsg ? (const char*)pPixelErrorMsg->GetBufferPointer() : "ok");
		if (pVertexShaderCode) pVertexShaderCode->Release();
		if (pVertexErrorMsg) pVertexErrorMsg->Release();
		if (pPixelShaderCode) pPixelShaderCode->Release();
		if (pPixelErrorMsg) pPixelErrorMsg->Release();
		return false;
	}

	g_graphicsContext.TLock();

	m_pd3dDevice->CreateVertexShader((DWORD*)pVertexShaderCode->GetBufferPointer(), &m_pVertexShader);
	m_pd3dDevice->CreatePixelShader((DWORD*)pPixelShaderCode->GetBufferPointer(), &m_pPixelShader);

	static const D3DVERTEXELEMENT9 VertexElements[3] =
	{
		{ 0,  0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0 },
		{ 0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0 },
		D3DDECL_END()
	};
	m_pd3dDevice->CreateVertexDeclaration( VertexElements, &m_pVertexDecl );

	g_graphicsContext.TUnlock();

	pVertexShaderCode->Release();
	if (pVertexErrorMsg) pVertexErrorMsg->Release();
	pPixelShaderCode->Release();
	if (pPixelErrorMsg) pPixelErrorMsg->Release();

	if (!m_pVertexShader || !m_pPixelShader || !m_pVertexDecl)
	{
		CLog::Log(LOGERROR, "%s - failed to create GPU resources", __FUNCTION__);
		return false;
	}

	m_bInitialized = true;

	return true;
}

void CPixelShaderRendererXenos::ManageDisplay()
{
	const RECT& rv = g_graphicsContext.GetViewWindow();
	float fScreenWidth = (float)rv.right - rv.left;
	float fScreenHeight = (float)rv.bottom - rv.top;
	float fOffsetX1 = (float)rv.left;
	float fOffsetY1 = (float)rv.top;

	CalcNormalDisplayRect(fOffsetX1, fOffsetY1, fScreenWidth, fScreenHeight, GetAspectRatio() * g_settings.m_fPixelRatio, g_settings.m_fZoomAmount);
}

//-------------------------------------------------------------------------------------
// Texture management
//-------------------------------------------------------------------------------------
bool CPixelShaderRendererXenos::CreateTextures()
{
	if (m_iSourceWidth <= 0 || m_iSourceHeight <= 0)
		return false;

	// Xenon requires a 32 texel aligned pitch. Round the luma width up; chroma is
	// half of that so it stays 16 texel aligned (and the planes stay in lockstep).
	m_iTextureWidth  = (m_iSourceWidth  + PIXELSHADER_TEXEL_PITCH_ALIGN - 1) & ~(PIXELSHADER_TEXEL_PITCH_ALIGN - 1);
	m_iTextureHeight = (m_iSourceHeight + PIXELSHADER_TEXEL_PITCH_ALIGN - 1) & ~(PIXELSHADER_TEXEL_PITCH_ALIGN - 1);

	DeleteTextures();

	for (int i = 0; i < PIXELSHADER_NUM_BUFFERS; i++)
	{
		// Linear L8: the GPU samples it directly and LockRect gives plain linear
		// memory, so the decoder's row copy needs no swizzle.
		if (D3D_OK != m_pd3dDevice->CreateTexture(m_iTextureWidth, m_iTextureHeight, 1, 0,
			D3DFMT_LIN_L8, D3DPOOL_MANAGED, &m_pFrameY[i], NULL))
			break;
		if (D3D_OK != m_pd3dDevice->CreateTexture(m_iTextureWidth >> 1, m_iTextureHeight >> 1, 1, 0,
			D3DFMT_LIN_L8, D3DPOOL_MANAGED, &m_pFrameU[i], NULL))
			break;
		if (D3D_OK != m_pd3dDevice->CreateTexture(m_iTextureWidth >> 1, m_iTextureHeight >> 1, 1, 0,
			D3DFMT_LIN_L8, D3DPOOL_MANAGED, &m_pFrameV[i], NULL))
			break;
	}

	for (int i = 0; i < PIXELSHADER_NUM_BUFFERS; i++)
	{
		if (!m_pFrameY[i] || !m_pFrameU[i] || !m_pFrameV[i])
		{
			CLog::Log(LOGERROR, "%s - failed to create YUV textures (%dx%d)", __FUNCTION__, m_iSourceWidth, m_iSourceHeight);
			DeleteTextures();
			return false;
		}
	}

	// Texture memory is not guaranteed to be zero; make sure the padding and the
	// first frame never sample uninitialised data.
	for (int i = 0; i < PIXELSHADER_NUM_BUFFERS; i++)
	{
		D3DLOCKED_RECT lr;
		if (SUCCEEDED(m_pFrameY[i]->LockRect(0, &lr, NULL, 0)))
		{
			memset(lr.pBits, 0, lr.Pitch * m_iTextureHeight);
			m_pFrameY[i]->UnlockRect(0);
		}
		if (SUCCEEDED(m_pFrameU[i]->LockRect(0, &lr, NULL, 0)))
		{
			memset(lr.pBits, 128, lr.Pitch * (m_iTextureHeight >> 1));
			m_pFrameU[i]->UnlockRect(0);
		}
		if (SUCCEEDED(m_pFrameV[i]->LockRect(0, &lr, NULL, 0)))
		{
			memset(lr.pBits, 128, lr.Pitch * (m_iTextureHeight >> 1));
			m_pFrameV[i]->UnlockRect(0);
		}
	}

	m_iYV12RenderBuffer = 0;
	m_iYV12DecodeBuffer = 0;

	return true;
}

void CPixelShaderRendererXenos::DeleteTextures()
{
	g_graphicsContext.TLock();
	m_pd3dDevice->SetTexture(0, NULL);
	m_pd3dDevice->SetTexture(1, NULL);
	m_pd3dDevice->SetTexture(2, NULL);
	g_graphicsContext.TUnlock();

	for (int i = 0; i < PIXELSHADER_NUM_BUFFERS; i++)
	{
		if (m_pFrameY[i]) { g_graphicsContext.TLock(); m_pFrameY[i]->Release(); g_graphicsContext.TUnlock(); m_pFrameY[i] = NULL; }
		if (m_pFrameU[i]) { g_graphicsContext.TLock(); m_pFrameU[i]->Release(); g_graphicsContext.TUnlock(); m_pFrameU[i] = NULL; }
		if (m_pFrameV[i]) { g_graphicsContext.TLock(); m_pFrameV[i]->Release(); g_graphicsContext.TUnlock(); m_pFrameV[i] = NULL; }
	}
}
//***************************************************************************************
// CalculateFrameAspectRatio()
//
// Considers the source frame size and output frame size (as suggested by mplayer)
// to determine if the pixels in the source are not square.  It calculates the aspect
// ratio of the output frame.  We consider the cases of VCD, SVCD and DVD separately,
// as these are intended to be viewed on a non-square pixel TV set, so the pixels are
// defined to be the same ratio as the intended display pixels.
// These formats are determined by frame size.
//***************************************************************************************
void CPixelShaderRendererXenos::CalculateFrameAspectRatio(int desired_width, int desired_height)
{
	m_fSourceFrameRatio = (float)desired_width / desired_height;

	// Check whether the size of the video file should be changed
	// This indicates either a scaling has taken place or it has
	// found an aspect ratio parameter from the file, and is changing
	// the frame size based on that.
	if (m_iSourceWidth == desired_width && m_iSourceHeight == desired_height)
		return;

	// Scaling in one or both directions. We must alter our Source Pixel Ratio
	float fImageFrameRatio = (float)m_iSourceWidth / m_iSourceHeight;

	// For sources intended for non-square pixel output (PAL/NTSC TVs)
	// including VCD, SVCD, and DVD
	float fPALPixelRatio = 128.0f / 117.0f;
	float fNTSCPixelRatio = 4320.0f / 4739.0f;

	// Calculate the correction needed for anamorphic sources
	float fNon4by3Correction = m_fSourceFrameRatio / (4.0f / 3.0f);

	// Check for VCD, SVCD or DVD frame sizes
	if (m_iSourceWidth == 352)
	{ // VCD?
		if (m_iSourceHeight == 240) // NTSC
			m_fSourceFrameRatio = fImageFrameRatio * fNTSCPixelRatio;
		if (m_iSourceHeight == 288) // PAL
			m_fSourceFrameRatio = fImageFrameRatio * fPALPixelRatio;
	}
	if (m_iSourceWidth == 480)
	{ // SVCD?
		if (m_iSourceHeight == 480) // NTSC
			m_fSourceFrameRatio = fImageFrameRatio * 3.0f / 2.0f * fNTSCPixelRatio * fNon4by3Correction;
		if (m_iSourceHeight == 576) // PAL
			m_fSourceFrameRatio = fImageFrameRatio * 3.0f / 2.0f * fPALPixelRatio * fNon4by3Correction;
	}
	if (m_iSourceWidth == 720)
	{ // DVD?
		if (m_iSourceHeight == 480) // NTSC
			m_fSourceFrameRatio = fImageFrameRatio * fNTSCPixelRatio * fNon4by3Correction;
		if (m_iSourceHeight == 576) // PAL
			m_fSourceFrameRatio = fImageFrameRatio * fPALPixelRatio * fNon4by3Correction;
	}
}


bool CPixelShaderRendererXenos::Configure(int iWidth, int iHeight, int d_width, int d_height)
{
	// Release old textures if source dimensions have changed
	if(m_pFrameY[0] && (m_iSourceWidth != iWidth || m_iSourceHeight != iHeight))
	{
		CLog::Log(LOGDEBUG, "%s - dimensions changed from %dx%d to %dx%d, releasing old textures",
			__FUNCTION__, m_iSourceWidth, m_iSourceHeight, iWidth, iHeight);

		DeleteTextures();
	}

	m_iSourceWidth = iWidth;
	m_iSourceHeight = iHeight;

	// Calculate the input frame aspect ratio
	CalculateFrameAspectRatio(d_width, d_height);

	if(!m_pFrameY[0])
	{
		g_graphicsContext.TLock();
		bool bCreated = CreateTextures();
		g_graphicsContext.TUnlock();
		if(!bCreated)
			return false;
	}

	m_bConfigured = true;

	SetViewMode(g_settings.m_currentVideoSettings.m_ViewMode);
	ManageDisplay();

	return true;
}

bool CPixelShaderRendererXenos::GetImage(YV12Image* image)
{
	if (!image) return false;
	if (!m_pFrameY[0]) return false;

	image->width = m_iSourceWidth;
	image->height = m_iSourceHeight;

	D3DLOCKED_RECT lockRectY;
	D3DLOCKED_RECT lockRectU;
	D3DLOCKED_RECT lockRectV;

	int index = m_iYV12DecodeBuffer;

	g_graphicsContext.TLock();

	// Each plane is locked separately so ReleaseImage() can be paired with it
	// even if one of the locks fails.
	HRESULT hrY = m_pFrameY[index]->LockRect(0, &lockRectY, NULL, 0);
	HRESULT hrU = m_pFrameU[index]->LockRect(0, &lockRectU, NULL, 0);
	HRESULT hrV = m_pFrameV[index]->LockRect(0, &lockRectV, NULL, 0);

	g_graphicsContext.TUnlock();

	if (FAILED(hrY) || FAILED(hrU) || FAILED(hrV))
	{
		if (SUCCEEDED(hrY)) m_pFrameY[index]->UnlockRect(0);
		if (SUCCEEDED(hrU)) m_pFrameU[index]->UnlockRect(0);
		if (SUCCEEDED(hrV)) m_pFrameV[index]->UnlockRect(0);
		return false;
	}

	m_bImageLocked = true;

	image->plane[0] = (uint8_t*)lockRectY.pBits;
	image->plane[1] = (uint8_t*)lockRectU.pBits;
	image->plane[2] = (uint8_t*)lockRectV.pBits;

	image->stride[0] = lockRectY.Pitch;
	image->stride[1] = lockRectU.Pitch;
	image->stride[2] = lockRectV.Pitch;

	return true;
}

void CPixelShaderRendererXenos::ReleaseImage()
{
	if (!m_bImageLocked)
		return;

	int index = m_iYV12DecodeBuffer;

	// UnlockRect flushes the CPU caches so the GPU sees the new pixels.
	if (m_pFrameU[index]) m_pFrameU[index]->UnlockRect(0);
	if (m_pFrameY[index]) m_pFrameY[index]->UnlockRect(0);
	if (m_pFrameV[index]) m_pFrameV[index]->UnlockRect(0);

	m_bImageLocked = false;

	// This buffer now holds the finished frame; it becomes the one to present and
	// the decoder moves on to the next set.
	m_iYV12RenderBuffer = index;
	m_iYV12DecodeBuffer = (index + 1) % PIXELSHADER_NUM_BUFFERS;
}

//-------------------------------------------------------------------------------------
// Rendering
//-------------------------------------------------------------------------------------
void CPixelShaderRendererXenos::RenderLowMem()
{
	int index = m_iYV12RenderBuffer;

	// Source rect in texels (only the real picture, not the pitch padding) and
	// destination rect in screen pixels.
	float sx1 = 0.0f;
	float sy1 = 0.0f;
	float sx2 = (float)m_iSourceWidth  / (float)m_iTextureWidth;
	float sy2 = (float)m_iSourceHeight / (float)m_iTextureHeight;

	// D3D aligns to half pixel boundaries (CXBoxRenderer::SetScreenSpaceOffset(-0.5f, -0.5f))
	float x1 = (float)rd.left   - 0.5f;
	float y1 = (float)rd.top    - 0.5f;
	float x2 = (float)rd.right  - 0.5f;
	float y2 = (float)rd.bottom - 0.5f;

	COLORVERTEX Vertices[4] =
	{
		{ x1, y1, 0.0f, sx1, sy1 },
		{ x2, y1, 0.0f, sx2, sy1 },
		{ x1, y2, 0.0f, sx1, sy2 },
		{ x2, y2, 0.0f, sx2, sy2 },
	};

	// Chroma siting: each chroma sample sits between two luma samples horizontally
	// (a quarter texel in the half resolution chroma plane), as in RenderLowMem.
	FLOAT chromaOffset[4] = { (CHROMAOFFSET_HORIZ / (float)(m_iTextureWidth  >> 1)), 0.0f, 0.0f, 0.0f };

	m_pd3dDevice->SetVertexShaderConstantF(0, (FLOAT*)&g_graphicsContext.GetFinalMatrix(), 4);
	m_pd3dDevice->SetPixelShaderConstantF(0, chromaOffset, 1);

	m_pd3dDevice->SetVertexDeclaration(m_pVertexDecl);
	m_pd3dDevice->SetVertexShader(m_pVertexShader);
	m_pd3dDevice->SetPixelShader(m_pPixelShader);

	m_pd3dDevice->SetTexture(0, m_pFrameY[index]);
	m_pd3dDevice->SetTexture(1, m_pFrameU[index]);
	m_pd3dDevice->SetTexture(2, m_pFrameV[index]);

	for (int i = 0; i < 3; i++)
	{
		m_pd3dDevice->SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
		m_pd3dDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
		m_pd3dDevice->SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
		m_pd3dDevice->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		m_pd3dDevice->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
	}

	// 4 vertices is tiny; DrawPrimitiveUP avoids a vertex buffer lock on the
	// video thread and lets the runtime place it in the push buffer.
	m_pd3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, Vertices, sizeof(COLORVERTEX));

	m_pd3dDevice->SetTexture(0, NULL);
	m_pd3dDevice->SetTexture(1, NULL);
	m_pd3dDevice->SetTexture(2, NULL);
}

void CPixelShaderRendererXenos::Render()
{
	if( !m_pd3dDevice || !m_pVertexShader || !m_pPixelShader || !m_pVertexDecl )
	{
		CLog::Log(LOGERROR, "Direct3D rendering objects missing!");
		return;
	}

	if (!m_pFrameY[m_iYV12RenderBuffer])
		return;

	g_graphicsContext.TLock();

	RenderLowMem();

	g_graphicsContext.TUnlock();
}

void CPixelShaderRendererXenos::PrepareDisplay()
{
	if(g_graphicsContext.IsFullScreenVideo())
	{    		
		ManageDisplay();

		// Xbox 360 port: Xenon drops every draw outside BeginScene()/EndScene(), so the
		// scene is opened here (video + OSD) and closed in FlipPage() before Present().
		g_graphicsContext.TLock();
		m_pd3dDevice->BeginScene();
		m_pd3dDevice->Clear(0L, NULL, D3DCLEAR_TARGET, 0xff000000, 1.0f, 0L);
		g_graphicsContext.TUnlock();

		Render();

		if(g_application.NeedRenderFullScreen())
		{
			// Render our subtitles and OSD
			// This runs on the DVDPlayerVideo thread, so D3D thread ownership
			// must be acquired (the app render loop does this on its own thread)
			g_graphicsContext.TLock();
			g_application.RenderFullScreen();
			g_graphicsContext.TUnlock();
		}

		if (!g_application.IsPaused())
		{
			g_graphicsContext.TLock();
			g_application.RenderMemoryStatus();
			g_graphicsContext.TUnlock();
		}
	}

	m_bPrepared = true;
}

void CPixelShaderRendererXenos::FlipPage()
{
	if(!m_bPrepared)
	{
		// This will prepare for rendering, ie swapping buffers and in fullscreen even rendering
		// it can have been done way earlier
		PrepareDisplay();
	}

	m_bPrepared = false;

	// Xbox 360 port: close the scene opened in PrepareDisplay() before presenting
	if(g_graphicsContext.IsFullScreenVideo())
	{
		g_graphicsContext.TLock();
		m_pd3dDevice->EndScene();
		g_graphicsContext.TUnlock();
	}

	if(g_graphicsContext.IsFullScreenVideo() && !g_application.m_pPlayer->IsPaused())
	{   
		// Make sure the GPU is done sampling the presented buffer before the
		// decoder is allowed to overwrite it two frames from now.
		g_graphicsContext.TLock();
		while(m_pd3dDevice->IsBusy()) Sleep(1);
		g_graphicsContext.TUnlock();

		// Present the backbuffer contents to the display
		g_graphicsContext.TLock();
		m_pd3dDevice->Present(NULL, NULL, NULL, NULL);
		g_graphicsContext.TUnlock();
	}
}

void CPixelShaderRendererXenos::UnInit()
{
	if(!m_bInitialized)
		return;

	DeleteTextures();

	if(m_pVertexShader)
	{
		g_graphicsContext.TLock();
		m_pd3dDevice->SetVertexShader(NULL);
		g_graphicsContext.TUnlock();
		g_graphicsContext.TLock();
		m_pVertexShader->Release();
		g_graphicsContext.TUnlock();
		m_pVertexShader = NULL;
	}

	if(m_pVertexDecl)
	{
		g_graphicsContext.TLock();
		m_pd3dDevice->SetVertexDeclaration(NULL);
		g_graphicsContext.TUnlock();
		g_graphicsContext.TLock();
		m_pVertexDecl->Release();
		g_graphicsContext.TUnlock();
		m_pVertexDecl = NULL;
	}

	if(m_pPixelShader)
	{
		g_graphicsContext.TLock();
		m_pd3dDevice->SetPixelShader(NULL);
		g_graphicsContext.TUnlock();
		g_graphicsContext.TLock();
		m_pPixelShader->Release();
		g_graphicsContext.TUnlock();
		m_pPixelShader = NULL;
	}

	m_bConfigured = false;
	m_bInitialized = false;
}
void CPixelShaderRendererXenos::CalcNormalDisplayRect(float fOffsetX1, float fOffsetY1, float fScreenWidth, float fScreenHeight, float fInputFrameRatio, float fZoomAmount)
{
	// scale up image as much as possible
	// and keep the aspect ratio (introduces with black bars)
	// calculate the correct output frame ratio (using the users pixel ratio setting
	// and the output pixel ratio setting)

	RESOLUTION iRes = g_graphicsContext.GetVideoResolution();
	float fOutputFrameRatio = fInputFrameRatio / g_settings.m_ResInfo[iRes].fPixelRatio;

	// allow a certain error to maximize screen size
	float fCorrection = fScreenWidth / fScreenHeight / fOutputFrameRatio - 1.0f;
	float fAllowedError = 0.03f; // 3% default (same as xbmc4xbox videoplayer.errorinaspect)
	if (fCorrection > fAllowedError)
		fCorrection = fAllowedError;
	if (fCorrection < -fAllowedError)
		fCorrection = -fAllowedError;

	fOutputFrameRatio *= 1.0f + fCorrection;

	// maximize the movie width
	float fNewWidth = fScreenWidth;
	float fNewHeight = fNewWidth / fOutputFrameRatio;

	if (fNewHeight > fScreenHeight)
	{
		fNewHeight = fScreenHeight;
		fNewWidth = fNewHeight * fOutputFrameRatio;
	}

	// Scale the movie up by set zoom amount
	fNewWidth *= fZoomAmount;
	fNewHeight *= fZoomAmount;

	// Centre the movie
	float fPosY = (fScreenHeight - fNewHeight) / 2;
	float fPosX = (fScreenWidth - fNewWidth) / 2;

	rd.left = (int)(fPosX + fOffsetX1);
	rd.right = (int)(rd.left + fNewWidth + 0.5f);
	rd.top = (int)(fPosY + fOffsetY1);
	rd.bottom = (int)(rd.top + fNewHeight + 0.5f);
}

void CPixelShaderRendererXenos::SetViewMode(int iViewMode)
{
	if (iViewMode < VIEW_MODE_NORMAL || iViewMode > VIEW_MODE_CUSTOM)
		iViewMode = VIEW_MODE_NORMAL;

	g_settings.m_currentVideoSettings.m_ViewMode = iViewMode;

	if (g_settings.m_currentVideoSettings.m_ViewMode == VIEW_MODE_NORMAL)
	{
		g_settings.m_fPixelRatio = 1.0;
		g_settings.m_fZoomAmount = 1.0;
		return;
	}

	if (g_settings.m_currentVideoSettings.m_ViewMode == VIEW_MODE_CUSTOM)
	{
		g_settings.m_fZoomAmount = g_settings.m_currentVideoSettings.m_CustomZoomAmount;
		g_settings.m_fPixelRatio = g_settings.m_currentVideoSettings.m_CustomPixelRatio;
		return;
	}

	// get our calibrated full screen resolution
	RESOLUTION iRes = g_graphicsContext.GetVideoResolution();
	float fOffsetX1 = (float)g_settings.m_ResInfo[iRes].Overscan.left;
	float fOffsetY1 = (float)g_settings.m_ResInfo[iRes].Overscan.top;
	float fScreenWidth = (float)(g_settings.m_ResInfo[iRes].Overscan.right - g_settings.m_ResInfo[iRes].Overscan.left);
	float fScreenHeight = (float)(g_settings.m_ResInfo[iRes].Overscan.bottom - g_settings.m_ResInfo[iRes].Overscan.top);

	// and the source frame ratio
	float fSourceFrameRatio = GetAspectRatio();

	if (g_settings.m_currentVideoSettings.m_ViewMode == VIEW_MODE_ZOOM)
	{ // zoom image so no black bars
		g_settings.m_fPixelRatio = 1.0;
		// calculate the desired output ratio
		float fOutputFrameRatio = fSourceFrameRatio * g_settings.m_fPixelRatio / g_settings.m_ResInfo[iRes].fPixelRatio;
		// now calculate the correct zoom amount.  First zoom to full height.
		float fNewHeight = fScreenHeight;
		float fNewWidth = fNewHeight * fOutputFrameRatio;
		g_settings.m_fZoomAmount = fNewWidth / fScreenWidth;
		if (fNewWidth < fScreenWidth)
		{ // zoom to full width
			fNewWidth = fScreenWidth;
			fNewHeight = fNewWidth / fOutputFrameRatio;
			g_settings.m_fZoomAmount = fNewHeight / fScreenHeight;
		}
	}
	else if (g_settings.m_currentVideoSettings.m_ViewMode == VIEW_MODE_STRETCH_4x3)
	{ // stretch image to 4:3 ratio
		g_settings.m_fZoomAmount = 1.0;
		if (iRes == PAL_4x3 || iRes == PAL60_4x3 || iRes == NTSC_4x3 || iRes == HDTV_480p_4x3)
		{ // stretch to the limits of the 4:3 screen.
			g_settings.m_fPixelRatio = (fScreenWidth / fScreenHeight) * g_settings.m_ResInfo[iRes].fPixelRatio / fSourceFrameRatio;
		}
		else
		{
			// now we need to set g_settings.m_fPixelRatio so that
			// fOutputFrameRatio = 4:3.
			g_settings.m_fPixelRatio = (4.0f / 3.0f) / fSourceFrameRatio;
		}
	}
	else if (g_settings.m_currentVideoSettings.m_ViewMode == VIEW_MODE_STRETCH_14x9)
	{ // stretch image to 14:9 ratio
		// now we need to set g_settings.m_fPixelRatio so that
		// fOutputFrameRatio = 14:9.
		g_settings.m_fPixelRatio = (14.0f / 9.0f) / fSourceFrameRatio;
		// calculate the desired output ratio
		float fOutputFrameRatio = fSourceFrameRatio * g_settings.m_fPixelRatio / g_settings.m_ResInfo[iRes].fPixelRatio;
		// now calculate the correct zoom amount.  First zoom to full height.
		float fNewHeight = fScreenHeight;
		float fNewWidth = fNewHeight * fOutputFrameRatio;
		g_settings.m_fZoomAmount = fNewWidth / fScreenWidth;
		if (fNewWidth < fScreenWidth)
		{ // zoom to full width
			fNewWidth = fScreenWidth;
			fNewHeight = fNewWidth / fOutputFrameRatio;
			g_settings.m_fZoomAmount = fNewHeight / fScreenHeight;
		}
	}
	else if (g_settings.m_currentVideoSettings.m_ViewMode == VIEW_MODE_STRETCH_16x9)
	{ // stretch image to 16:9 ratio
		g_settings.m_fZoomAmount = 1.0;
		if (iRes == PAL_4x3 || iRes == PAL60_4x3 || iRes == NTSC_4x3 || iRes == HDTV_480p_4x3)
		{ // now we need to set g_settings.m_fPixelRatio so that
			// fOutputFrameRatio = 16:9.
			g_settings.m_fPixelRatio = (16.0f / 9.0f) / fSourceFrameRatio;
		}
		else
		{ // stretch to the limits of the 16:9 screen.
			g_settings.m_fPixelRatio = (fScreenWidth / fScreenHeight) * g_settings.m_ResInfo[iRes].fPixelRatio / fSourceFrameRatio;
		}
	}
	else // if (g_settings.m_currentVideoSettings.m_ViewMode == VIEW_MODE_ORIGINAL)
	{ // zoom image so that the height is the original size
		g_settings.m_fPixelRatio = 1.0;
		// calculate the desired output ratio
		float fOutputFrameRatio = fSourceFrameRatio * g_settings.m_fPixelRatio / g_settings.m_ResInfo[iRes].fPixelRatio;
		// now calculate the correct zoom amount.  First zoom to full width.
		float fNewWidth = fScreenWidth;
		float fNewHeight = fNewWidth / fOutputFrameRatio;
		if (fNewHeight > fScreenHeight)
		{ // zoom to full height
			fNewHeight = fScreenHeight;
			fNewWidth = fNewHeight * fOutputFrameRatio;
		}
		// now work out the zoom amount so that no zoom is done
		g_settings.m_fZoomAmount = (float)m_iSourceHeight / fNewHeight;
	}
}
