#ifndef PIXELSHADER_RENDERER_XENOS_H
#define PIXELSHADER_RENDERER_XENOS_H

#include "BaseRenderer.h"
#include "utils\Stdafx.h"

// Number of Y/U/V texture sets. The decoder fills the next set while the GPU
// samples the current one, so the two never stall on each other.
#define PIXELSHADER_NUM_BUFFERS 3

// Xenon textures must have a pitch that is a multiple of 32 texels
#define PIXELSHADER_TEXEL_PITCH_ALIGN 32

class CPixelShaderRendererXenos : public CBaseRenderer
{
public:
	CPixelShaderRendererXenos(LPDIRECT3DDEVICE9 pDevice);
	virtual ~CPixelShaderRendererXenos();

	virtual void Update(bool bPauseDrawing);
	virtual void RenderUpdate(bool clear, DWORD flags = 0, DWORD alpha = 255);
	virtual bool PreInit();
	virtual void ManageDisplay();
	virtual bool Configure(int iWidth, int iHeight, int d_width, int d_height);
	virtual bool IsConfigured() { return m_bConfigured; } 
	virtual bool GetImage(YV12Image *image);
	virtual void ReleaseImage();
	virtual void Render();
	virtual void PrepareDisplay();
	virtual void FlipPage();
	virtual void UnInit();
	virtual void SetViewMode(int iViewMode);

	void CalculateFrameAspectRatio(int desired_width, int desired_height);
	void CalcNormalDisplayRect(float fOffsetX1, float fOffsetY1, float fScreenWidth, float fScreenHeight, float fInputFrameRatio, float fZoomAmount);

private:
	struct COLORVERTEX
	{
		float   Position[3];
		float   TexCoord[2];
	};

	bool CreateTextures();
	void DeleteTextures();
	void RenderLowMem();

	bool m_bPrepared;

	IDirect3DVertexDeclaration9*	m_pVertexDecl;   // Vertex format decl
	IDirect3DVertexShader9*			m_pVertexShader; // Vertex Shader
	IDirect3DPixelShader9*			m_pPixelShader;  // Pixel Shader

	// Triple buffered YUV planes. Linear (D3DFMT_LIN_L8) so the GPU samples them
	// directly and the CPU writes plain linear rows through LockRect with no swizzle.
	IDirect3DTexture9*				m_pFrameY[PIXELSHADER_NUM_BUFFERS];
	IDirect3DTexture9*				m_pFrameU[PIXELSHADER_NUM_BUFFERS];
	IDirect3DTexture9*				m_pFrameV[PIXELSHADER_NUM_BUFFERS];

	// Pitch of the allocated textures (>= source width, texel aligned)
	int m_iTextureWidth;
	int m_iTextureHeight;

	int  m_iYV12RenderBuffer;   // buffer currently being sampled by the GPU
	int  m_iYV12DecodeBuffer;   // buffer locked by GetImage() for the decoder
	bool m_bImageLocked;        // GetImage() succeeded, ReleaseImage() pending
};

#endif //PIXELSHADER_RENDERER_XENOS_H