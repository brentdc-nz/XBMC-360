#pragma once

#include "utils\Thread.h"
#include "utils\CriticalSection.h"
#include "guilib\dialogs\GUIDialogBusy.h"

class CApplicationRenderer : public CThread
{
public:
	CApplicationRenderer(void);
	~CApplicationRenderer(void);

	bool Start();
	void Stop();
	void Render(bool bFullscreen = false);
	void Disable();
	void Enable();
	bool IsBusy() const;
	void SetBusy(bool bBusy);

private:
	virtual void OnStartup();
	virtual void OnExit();
	virtual void Process();
	void UpdateBusyCount();
	bool CopySurface(LPDIRECT3DTEXTURE9 pTexture, const RECT* rcSource, LPDIRECT3DTEXTURE9 pTextureDest, const RECT* rcDest); // Xbox 360 port: replaces the Xbox 1 surface copy
	HRESULT CreateImageSurface(UINT Width, UINT Height, D3DFORMAT Format, LPDIRECT3DTEXTURE9* ppTexture); // Xbox 360 port: replaces the Xbox 1 CreateImageSurface()

	DWORD m_time;
	bool m_enabled;
	int m_explicitbusy;
	int m_busycount;
	int m_prevbusycount;
	bool m_busyShown;
	CCriticalSection m_criticalSection;
	LPDIRECT3DTEXTURE9 m_lpSurface; // Xbox 360 port: a texture, the front buffer is one on the 360
	CGUIDialogBusy* m_pWindow;
	RESOLUTION m_Resolution;
};

extern CApplicationRenderer g_ApplicationRenderer;