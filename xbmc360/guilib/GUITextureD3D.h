#ifndef GUILIB_GUITEXTURED3D_H
#define GUILIB_GUITEXTURED3D_H

#include "GUITexture.h"

#define CGUITexture CGUITextureD3D

class CGUITextureD3D : public CGUITextureBase
{
public:
	CGUITextureD3D(float posX, float posY, float width, float height, const CTextureInfo& texture);

	// Shared GPU resources (compiled once, used by all instances)
	static void AllocateShared(LPDIRECT3DDEVICE9 pDevice);
	static void FreeShared();

protected:
	void Begin();
	void Draw(float *x, float *y, float *z, const CRect &texture, const CRect &diffuse, color_t color, int orientation);
	void End();

	virtual void Allocate();
	virtual void Free();

private:
	struct D3DCUSTOMVERTEX
	{
		float   Position[3];
		float   TexCoord[2];
		float   TexCoord2[2];
	};

	LPDIRECT3DDEVICE9 m_pd3dDevice;

	// Shared static resources
	static IDirect3DVertexDeclaration9*	s_pVertexDecl;
	static IDirect3DVertexShader9*		s_pVertexShader;
	static IDirect3DPixelShader9*		s_pPixelShader;
	static IDirect3DPixelShader9*		s_pPixelShaderDiffuse;
	static bool							s_bSharedAllocated;

	// State cache - Avoids redundant GPU state changes between consecutive textures
	static IDirect3DPixelShader9*		s_pLastPixelShader;
	static bool							s_bLastHadDiffuse;
	static bool							s_bVertexStateSet;

public:
	// Call once per frame (from ApplyStateBlock) to reset the state cache
	static void ResetStateCache();

	// Draws a part of an existing D3D texture over a rectangle of screen pixels (not GUI
	// coordinates), using the same shaders and quad as every other texture. Used by the busy
	// dialog to repaint the screen it saved, which never goes through the texture manager.
	// Call between BeginScene()/EndScene() with ApplyStateBlock() set.
	static void DrawTexture(LPDIRECT3DTEXTURE9 pTexture, const CRect &screenRect, const CRect &textureRect);
};

#endif //GUILIB_GUITEXTURED3D_H