#ifndef PIXELSHADER_RENDERER_H
#define PIXELSHADER_RENDERER_H

#include "BaseRenderer.h"
#include "utils\Stdafx.h"

class CPixelShaderRenderer : public CBaseRenderer
{
public:
	CPixelShaderRenderer(LPDIRECT3DDEVICE9 pDevice);
	virtual ~CPixelShaderRenderer();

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

	bool m_bPrepared;

	IDirect3DVertexBuffer9*			m_pVB;           // Buffer to hold vertices
	IDirect3DVertexDeclaration9*	m_pVertexDecl;   // Vertex format decl
	IDirect3DVertexShader9*			m_pVertexShader; // Vertex Shader
	IDirect3DPixelShader9*			m_pPixelShader;  // Pixel Shader
	IDirect3DTexture9*				m_pFrameU;
	IDirect3DTexture9*				m_pFrameV;
	IDirect3DTexture9*				m_pFrameY;
};

#endif //PIXELSHADER_RENDERER_H