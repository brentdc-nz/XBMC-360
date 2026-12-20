#include "Application.h"
#include "GUILargeTextureManager.h"
#include "guilib\GraphicContext.h"
#include "utils\Log.h"
#include "utils\Util.h"
#include "utils\SingleLock.h"
#include "GUISettings.h"
#include "LangInfo.h"
#include "guilib\GUIWindowManager.h"
#include "cores\VideoRenderers\RenderManager.h"
#include "guilib\GUIFontManager.h"
#include "guilib\GUIInfoManager.h"
#include "cores\DVDPlayer\DVDPlayer.h"
#include "utils\StreamDetails.h"
#include "video\VideoInfoTag.h"
#include "video\VideoDatabase.h"
#include "guilib\LocalizeStrings.h"
#include "Settings.h"
#include "GUIPassword.h"
#include "filesystem\File.h"
#include "filesystem\Directory.h"
#include "filesystem\CurlSessionPool.h"
#include "filesystem\SpecialProtocol.h"
#include "ApplicationMessenger.h"
#include "ButtonTranslator.h"
#include "guilib\AudioContext.h"
#include "guilib\GUIAudioManager.h"
#include "cores\PlayerCoreFactory.h"
#include "AdvancedSettings.h"
#include "utils\URIUtils.h"
#include "guilib\SkinInfo.h"
#include "interfaces\Builtins.h"
#include "interfaces\json-rpc\JSONRPC.h"
#include "interfaces\python\XBPython.h"
#include "guilib\GUIColorManager.h"
#include "ApplicationRenderer.h"
#include "PlayListPlayer.h"
#include "guilib\GUITextureD3D.h"
#include "cores\FFmpegThreading.h"

// Window includes
#include "guilib\windows\GUIWindowHome.h"
#include "guilib\windows\GUIWindowPrograms.h"
#include "guilib\windows\GUIWindowScripts.h"
#include "guilib\windows\GUIWindowScriptsInfo.h"
#include "guilib\windows\GUIWindowFullScreen.h"
#include "guilib\windows\GUIWindowVisualisation.h"
#include "guilib\windows\GUIWindowVideoFiles.h"
#include "guilib\windows\GUIWindowMusicSongs.h"
#include "guilib\windows\GUIWindowPictures.h"
#include "pictures\GUIWindowSlideShow.h"
#include "pictures\GUIDialogPictureInfo.h"
#include "guilib\windows\GUIWindowSettings.h"
#include "guilib\windows\GUIWindowSettingsCategory.h"
#include "guilib\windows\GUIWindowSettingsProfile.h"
#include "guilib\windows\GUIWindowLoginScreen.h"
#include "guilib\windows\GUIWindowScreensaver.h"
#include "guilib\windows\GUIWindowSystemInfo.h"
#include "guilib\windows\GUIWindowFileManager.h"
#include "guilib\windows\GUIWindowOSD.h"
#include "guilib\dialogs\GUIDialogVideoSettings.h"
#include "guilib\dialogs\GUIDialogAudioSubtitleSettings.h"
#include "guilib\dialogs\GUIDialogVideoBookmarks.h"
#include "guilib\dialogs\GUIDialogFullScreenInfo.h"
#include "guilib\windows\GUIWindowWeather.h"

// Dialog includes
#include "guilib\dialogs\GUIDialogButtonMenu.h"
#include "guilib\dialogs\GUIDialogNetworkSetup.h"
#include "guilib\dialogs\GUIDialogMediaSource.h"
#include "guilib\dialogs\GUIDialogContextMenu.h"
#include "guilib\dialogs\GUIDialogYesNo.h"
#include "guilib\dialogs\GUIDialogProgress.h"
#include "guilib\dialogs\GUIDialogKeyboard.h"
#include "guilib\dialogs\GUIDialogNumeric.h"
#include "guilib\dialogs\GUIDialogGamepad.h"
#include "guilib\dialogs\GUIDialogProfileSettings.h"
#include "guilib\dialogs\GUIDialogLockSettings.h"
#include "guilib\dialogs\GUIDialogOK.h"
#include "guilib\dialogs\GUIDialogSelect.h"
#include "guilib\dialogs\GUIDialogFavourites.h"
#include "guilib\dialogs\GUIDialogSlider.h"
#include "guilib\dialogs\GUIDialogSubMenu.h"
#include "guilib\GUIStandardWindow.h"
#include "guilib\GUIControlFactory.h"
#include "utils\CharsetConverter.h"

using namespace PLAYLIST;

#define MAX_FFWD_SPEED 5

CStdString g_LoadErrorStr;

CApplication::CApplication() 
: m_ctrDpad(220, 220), m_itemCurrentFile(new CFileItem), m_progressTrackingItem(new CFileItem)
{
	m_pPlayer = NULL;
	m_eForcedNextPlayer = EPC_NONE;
	m_iPlaySpeed = 1;
	m_strPlayListFile = "";
	m_bPlaybackStarting = false;
	m_dwSkinTime = 0;
	m_bScreenSave = false;
	m_iScreenSaveLock = 0;
	m_bInitializing = true;
	m_splash = NULL;
	m_nextPlaylistItem = -1;
	m_progressTrackingPlayCountUpdate = false;
}

CApplication::~CApplication()
{
}

bool CApplication::Create()
{
	// Needed to decode multithreaded
	ffmpeg_threading_init();

#ifdef _DEBUG
	g_advancedSettings.m_logLevel = LOG_LEVEL_DEBUG;
#else
	g_advancedSettings.m_logLevel = LOG_LEVEL_NORMAL;
#endif
	CLog::SetLogLevel(g_advancedSettings.m_logLevel);

	g_guiSettings.Initialize();  // Initialize default GUI Settings
	g_settings.Initialize(); // Initialize default Settings

	// Grab a handle to our thread to be used later in identifying the render thread
	m_threadID = GetCurrentThreadId();

	// TODO: Move to it's own function like xbmc4xbox
	// Map our special:// protocol roots (special://xbmc, special://home,
	CSpecialProtocol::SetXBMCPath("D:\\");
	CSpecialProtocol::SetHomePath("D:\\");
	CSpecialProtocol::SetTempPath("D:\\cache");

	// First profile is always the Master Profile
	// Xbox 360 port: the master profile's folder is this port's D:\UserData (xbmc4xbox: "Q:\\UserData")
	CSpecialProtocol::SetMasterProfilePath("D:\\UserData");

	g_settings.LoadProfiles(PROFILES_FILE);

	CSpecialProtocol::LogPaths();

	// Check logpath
	CStdString strLogFile, strLogFileOld;
	URIUtils::AddSlashAtEnd(g_settings.m_logFolder);
	strLogFile.Format("%sxbmc.log", g_settings.m_logFolder);
	strLogFileOld.Format("%sxbmc.old.log", g_settings.m_logFolder);

	// Rotate the log (xbmc.log -> xbmc.old.log)
	::DeleteFile(strLogFileOld.c_str());
	::MoveFile(strLogFile.c_str(), strLogFileOld.c_str());

	CLog::Log(LOGNOTICE, "-----------------------------------------------------------------------");
	CLog::Log(LOGNOTICE, "Starting XBox Media Center 360.  Built on %s", __DATE__);
	CLog::Log(LOGNOTICE, "-----------------------------------------------------------------------");

	CLog::Log(LOGNOTICE, "Setup DirectX");

	// Create the Direct3D object
	if(!(m_pD3D = Direct3DCreate9(D3D_SDK_VERSION)))
	{
		CLog::Log(LOGFATAL, "Unable to create Direct3D!");
		Sleep(INFINITE); // die
	}

	// Transfer the resolution information to our graphics context
	g_graphicsContext.SetD3DParameters(&m_d3dpp);
	g_graphicsContext.SetVideoResolution(g_guiSettings.m_LookAndFeelResolution, TRUE);

	if(m_pD3D->CreateDevice(0, D3DDEVTYPE_HAL, NULL, D3DCREATE_HARDWARE_VERTEXPROCESSING, &m_d3dpp, &m_pd3dDevice) != S_OK)
	{
		CLog::Log(LOGFATAL, "Unable to create D3D Device!");
		Sleep(INFINITE); // die
	}

	g_graphicsContext.SetD3DDevice(m_pd3dDevice);

	CUtil::InitGamma();

	// Allocate shared GPU resources (shaders, vertex declarations) once
	CGUITextureD3D::AllocateShared(m_pd3dDevice);

	// Set GUI res and force the clear of the screen
	g_graphicsContext.SetVideoResolution(g_guiSettings.m_LookAndFeelResolution, TRUE, true);

	m_splash = new CSplash("D:\\media\\splash.png");
	m_splash->Start();

	int iResolution = g_graphicsContext.GetVideoResolution();
	CLog::Log(LOGINFO, "GUI format %ix%i %s",
		g_settings.m_ResInfo[iResolution].iWidth,
		g_settings.m_ResInfo[iResolution].iHeight,
		g_settings.m_ResInfo[iResolution].strMode);

	// Mount our drives
	CLog::Log(LOGNOTICE, "Mounting the drives..");
	m_drivesManager.Init();

	if(!m_drivesManager.MountAll())
		CLog::Log(LOGERROR, "Failed to mount..");

	// Start XAudio2
	if(!g_audioContext.Initialize())
		CLog::Log(LOGERROR, "Unable to initialize XAudio2!");

	CLog::Log(LOGNOTICE, "Load settings...");	
	if(!g_settings.Load())
		FatalErrorHandler(true);

	// Load the langinfo to have user charset <-> utf-8 conversion
	CStdString strLanguage = g_guiSettings.GetString("locale.language");
	strLanguage[0] = toupper(strLanguage[0]);

	// Load the langinfo to have user charset <-> utf-8 conversion
	CStdString strLangInfoPath;
	strLangInfoPath.Format("D:\\language\\%s\\langinfo.xml", strLanguage.c_str());

	CLog::Log(LOGINFO, "load language info file:%s", strLangInfoPath.c_str());
	g_langInfo.Load(strLangInfoPath);

	CStdString strLanguagePath = "D:\\language\\";

	CLog::Log(LOGINFO, "load %s language file, from path: %s", strLanguage.c_str(), strLanguagePath.c_str());
	if (!g_localizeStrings.Load(strLanguagePath, strLanguage))
		FatalErrorHandler(true);

	CLog::Log(LOGINFO, "Load keymapping");
	if(!CButtonTranslator::GetInstance().Load())
		FatalErrorHandler(true);

	return CXBApplicationEX::Create();
}

// This function does not return!
void CApplication::FatalErrorHandler(bool InitD3D)
{
	// XBMC couldn't start for some reason...
	// g_LoadErrorStr should contain the reason
	CLog::Log(LOGWARNING, "Emergency recovery console starting...");

	if(m_splash)
		m_splash->Stop();

	//
	// TODO
	//
}

bool CApplication::Initialize()
{
	CLog::Log(LOGINFO, "creating subdirectories");

	CLog::Log(LOGINFO, "userdata folder: %s", g_settings.GetProfileUserDataFolder().c_str());
	// TODO: recording / screenshots folder log lines not ported - xbmc4xbox logs the
	// audiocds.recordingpath and debug.screenshotpath settings here

	// UserData folder layout:
	//   Database/
	//     CDDb/
	//   Thumbnails/
	//     Music/
	//       temp/
	//     0 .. F/

	XFILE::CDirectory::Create(g_settings.GetUserDataFolder());
	XFILE::CDirectory::Create(g_settings.GetProfileUserDataFolder());
	g_settings.CreateProfileFolders();

	XFILE::CDirectory::Create(g_settings.GetProfilesThumbFolder());

	// Setup network based on our settings
	// network will start it's init procedure
	m_network.SetupNetwork();

	StartServices();

	g_windowManager.Add(new CGUIWindowHome); // window id = 0

	CLog::Log(LOGNOTICE, "load default skin:[%s]", g_guiSettings.GetString("lookandfeel.skin").c_str());
	LoadSkin(g_guiSettings.GetString("lookandfeel.skin"));

	// Windows
	g_windowManager.Add(new CGUIWindowPrograms);
	g_windowManager.Add(new CGUIWindowPictures);
	g_windowManager.Add(new CGUIWindowFileManager);     	// window id = 10003
	g_windowManager.Add(new CGUIWindowVideoFiles);
	g_windowManager.Add(new CGUIWindowSettings);
	g_windowManager.Add(new CGUIWindowSystemInfo);
	g_windowManager.Add(new CGUIWindowSettingsCategory);
	g_windowManager.Add(new CGUIWindowScripts);
	g_windowManager.Add(new CGUIWindowLoginScreen);			// window id = 29
	g_windowManager.Add(new CGUIWindowSettingsProfile);		// window id = 34
	g_windowManager.Add(new CGUIWindowMusicSongs);
	g_windowManager.Add(new CGUIWindowScriptsInfo);
	g_windowManager.Add(new CGUIWindowFullScreen);
	g_windowManager.Add(new CGUIWindowVisualisation);		// window id = 2006
	g_windowManager.Add(new CGUIWindowSlideShow);			// window id = 2007
	g_windowManager.Add(new CGUIWindowOSD);					// window id = 2901
	g_windowManager.Add(new CGUIWindowScreensaver);

	// Dialogs
	g_windowManager.Add(new CGUIDialogYesNo);				// window id = 100
	g_windowManager.Add(new CGUIDialogProgress);			// window id = 101
	g_windowManager.Add(new CGUIDialogKeyboard);			// window id = 103
	g_windowManager.Add(&m_guiDialogVolumeBar);				// window id = 104
	g_windowManager.Add(&m_guiDialogSeekBar);				// window id = 115
	g_windowManager.Add(new CGUIDialogContextMenu);			// window id = 106
	g_windowManager.Add(new CGUIDialogNumeric);				// window id = 109
	g_windowManager.Add(new CGUIDialogGamepad);				// window id = 110
	g_windowManager.Add(new CGUIDialogButtonMenu);			// window id = 111
	g_windowManager.Add(new CGUIDialogSlider);				// window id = 145
	g_windowManager.Add(new CGUIDialogVideoSettings);		// window id = 123
	g_windowManager.Add(new CGUIDialogAudioSubtitleSettings); // window id = 124
	g_windowManager.Add(new CGUIDialogVideoBookmarks);		// window id = 125
	g_windowManager.Add(new CGUIDialogNetworkSetup);		// window id = 128
	g_windowManager.Add(new CGUIDialogMediaSource);			// window id = 129
	g_windowManager.Add(new CGUIDialogProfileSettings);		// window id = 130
	g_windowManager.Add(new CGUIDialogLockSettings);		// window id = 131
	g_windowManager.Add(new CGUIDialogFavourites);			// window id = 134
	g_windowManager.Add(new CGUIDialogBusy);				// window id = 138
	g_windowManager.Add(new CGUIDialogPictureInfo);			// window id = 139
	g_windowManager.Add(new CGUIDialogSelect);				// window id = 2000
	g_windowManager.Add(new CGUIDialogOK);					// window id = 2002
	g_windowManager.Add(new CGUIWindowWeather);				// Window id = 2600 WEATHER

	/* window id's 3000 - 3100 are reserved for python */
	// TODO: DownloadManager not ported - xbmc4xbox: g_DownloadManager.Initialize();

	m_ctrDpad.SetDelays(100, 500);

	if(m_splash)
		m_splash->Stop();

	SAFE_DELETE(m_splash);

	if (g_guiSettings.GetBool("masterlock.startuplock") &&
		g_settings.GetMasterProfile().getLockMode() != LOCK_MODE_EVERYONE &&
		!g_settings.GetMasterProfile().getLockCode().IsEmpty())
	{
		g_passwordManager.CheckStartUpLock();
	}

	// Check if we should use the login screen
	if (g_settings.UsingLoginScreen())
	{
		g_windowManager.ActivateWindow(WINDOW_LOGIN_SCREEN);
	}
	else
	{
		g_windowManager.ActivateWindow(/*g_SkinInfo.GetFirstWindow()*/WINDOW_HOME);
	}

	g_pythonParser.bStartup = true;

	//  Show mute symbol
	if (g_settings.m_nVolumeLevel == VOLUME_MINIMUM)
		Mute();
	m_slowTimer.StartZero();

	CLog::Log(LOGNOTICE, "Initialize done");

	m_bInitializing = false;

	// Reset our screensaver (starts timers etc.)
	ResetScreenSaver();

	return true;
}

void CApplication::StartServices()
{
	StartIdleThread();
}

void CApplication::StopServices()
{
	m_network.NetworkMessage(CNetwork::SERVICES_DOWN, 0);

	CLog::Log(LOGNOTICE, "stop python");
	g_pythonParser.FreeResources();

#ifdef HAS_WEB_SERVER
	StopWebServer();
#endif
#ifdef HAS_UPNP
	StopUPnP();
#endif
	StopIdleThread();
}

void CApplication::DelayLoadSkin()
{
	m_dwSkinTime = GetTickCount() + 2000;
	return;
}

void CApplication::CancelDelayLoadSkin()
{
	m_dwSkinTime = 0;
}

void CApplication::LoadSkin(const CStdString& strSkin)
{
	bool bPreviousPlayingState=false;
	bool bPreviousRenderingState=false;
	
	if (g_application.m_pPlayer && g_application.IsPlayingVideo())
	{
		bPreviousPlayingState = !g_application.m_pPlayer->IsPaused();

		if (bPreviousPlayingState)
			g_application.m_pPlayer->Pause();

		if (g_windowManager.GetActiveWindow() == WINDOW_FULLSCREEN_VIDEO)
		{
			g_windowManager.ActivateWindow(WINDOW_HOME);
			bPreviousRenderingState = true;
		}
	}

	// Stop the busy renderer if it's running before we lock the graphiccontext or we could deadlock.
	g_ApplicationRenderer.Stop();
	// close the music and video overlays (they're re-opened automatically later)
	CSingleLock lock(g_graphicsContext);

	m_dwSkinTime = 0;

	CStdString strHomePath;
	CStdString strSkinPath = "D:\\skins\\";
	strSkinPath += strSkin;

	CLog::Log(LOGINFO, "Load skin from:%s", strSkinPath.c_str());

	// Save the current window details
	int currentWindow = g_windowManager.GetActiveWindow();
	std::vector<int> currentModelessWindows;
	g_windowManager.GetActiveModelessWindows(currentModelessWindows);

	CLog::Log(LOGINFO, "Delete old skin...");
	UnloadSkin();

	// Load in the skin.xml file if it exists
	g_SkinInfo.Load(strSkinPath);

	CLog::Log(LOGINFO, "Load fonts for skin...");
	g_graphicsContext.SetMediaDir(strSkinPath);

	if (g_langInfo.ForceUnicodeFont() && !g_fontManager.IsFontSetUnicode(g_guiSettings.GetString("lookandfeel.font")))
	{
		CLog::Log(LOGINFO, "  language needs a ttf font, loading first ttf font available");
		CStdString strFontSet;

		if (g_fontManager.GetFirstFontSetUnicode(strFontSet))
		{
			CLog::Log(LOGINFO, "  new font is '%s'", strFontSet.c_str());
			g_guiSettings.SetString("lookandfeel.font", strFontSet);
			g_settings.Save();
		}
		else
			CLog::Log(LOGERROR, "  no ttf font found, but needed for the language %s.", g_guiSettings.GetString("locale.language").c_str());
	}

	g_colorManager.Load(g_guiSettings.GetString("lookandfeel.skincolors"));

	g_fontManager.LoadFonts(g_guiSettings.GetString("lookandfeel.font"));

	// Load in the skin strings
	CStdString langPath;
	URIUtils::AddFileToFolder(strSkinPath, "language", langPath);
	URIUtils::AddSlashAtEnd(langPath);

	g_localizeStrings.LoadSkinStrings(langPath, g_guiSettings.GetString("locale.language"));

	LARGE_INTEGER start;
	QueryPerformanceCounter(&start);

	CLog::Log(LOGINFO, "  load new skin...");
	CGUIWindowHome *pHome = (CGUIWindowHome *)g_windowManager.GetWindow(WINDOW_HOME);
	
	if (!g_SkinInfo.Check(strSkinPath) || !pHome || !pHome->Load("Home.xml"))
	{
		// Failed to load home.xml
		// fallback to default skin
		if (strcmpi(strSkin.c_str(), DEFAULT_SKIN) != 0)
		{
			CLog::Log(LOGERROR, "failed to load home.xml for skin:%s, fallback to \"%s\" skin", strSkin.c_str(), DEFAULT_SKIN);
			g_guiSettings.SetString("lookandfeel.skin", DEFAULT_SKIN);
			LoadSkin(g_guiSettings.GetString("lookandfeel.skin"));
			return;
		}
	}

	// Load the user windows
	LoadUserWindows();

	LARGE_INTEGER end, freq;
	QueryPerformanceCounter(&end);
	QueryPerformanceFrequency(&freq);
	CLog::Log(LOGDEBUG,"Load Skin XML: %.2fms", 1000.f * (end.QuadPart - start.QuadPart) / freq.QuadPart);

	CLog::Log(LOGINFO, "  initialize new skin...");
	// Load all bundle textures into cache now (while splash is visible)
	// so AllocResources finds everything already in memory with zero disk I/O
	g_TextureManager.LoadAllBundleTextures();

	m_guiDialogVolumeBar.AllocResources(true);
	m_guiDialogSeekBar.AllocResources(true);
	m_guiDialogMuteBug.AllocResources(true);
	g_windowManager.AddMsgTarget(this);
	g_windowManager.AddMsgTarget(&g_playlistPlayer);
	g_windowManager.SetCallback(*this);
	g_windowManager.Initialize();
	g_audioManager.Initialize();
	g_audioManager.Load();

	if (g_SkinInfo.HasSkinFile("DialogFullScreenInfo.xml"))
		g_windowManager.Add(new CGUIDialogFullScreenInfo);

	// Preload all GUI sounds into memory now (while splash is still visible)
	// so PlayWindowSound() never hits the disk during window activation
	// we have enough memory on Xbox 360, and stops I/O stutters
	g_audioManager.PreloadSounds();

	CLog::Log(LOGINFO, "Skin loaded...");

	// Leave the graphics lock
	lock.Leave();
	g_ApplicationRenderer.Start();

	// Restore windows
	if (currentWindow != WINDOW_INVALID)
	{
		g_windowManager.ActivateWindow(currentWindow);
		for (unsigned int i = 0; i < currentModelessWindows.size(); i++)
		{
			CGUIDialog *dialog = (CGUIDialog *)g_windowManager.GetWindow(currentModelessWindows[i]);
			if (dialog) dialog->Show();
		}
	}

	if (g_application.m_pPlayer && g_application.IsPlayingVideo())
	{
		if (bPreviousPlayingState)
			g_application.m_pPlayer->Pause();
		if (bPreviousRenderingState)
			g_windowManager.ActivateWindow(WINDOW_FULLSCREEN_VIDEO);
	}
}

void CApplication::ReloadSkin()
{
	CGUIMessage msg(GUI_MSG_LOAD_SKIN, -1, g_windowManager.GetActiveWindow());
	g_windowManager.SendMessage(msg);

	// Reload the skin, restoring the previously focused control.  We need this as
	// the window unload will reset all control states.
	CGUIWindow* pWindow = g_windowManager.GetWindow(g_windowManager.GetActiveWindow());
	int iCtrlID = pWindow->GetFocusedControlID();
	g_application.LoadSkin(g_guiSettings.GetString("lookandfeel.skin"));
	pWindow = g_windowManager.GetWindow(g_windowManager.GetActiveWindow());

	if (pWindow && pWindow->HasSaveLastControl())
	{
		CGUIMessage msg3(GUI_MSG_SETFOCUS, g_windowManager.GetActiveWindow(), iCtrlID, 0);
		pWindow->OnMessage(msg3);
	}
}

void CApplication::UnloadSkin()
{
	g_ApplicationRenderer.Stop();
	g_audioManager.DeInitialize();

	g_windowManager.DeInitialize();

	// These windows are not handled by the windowmanager (why not?) so we should unload them manually
	CGUIMessage msg(GUI_MSG_WINDOW_DEINIT, 0, 0);
	m_guiDialogMuteBug.OnMessage(msg);
	m_guiDialogMuteBug.ResetControlStates();
	m_guiDialogMuteBug.FreeResources(true);

	// Remove the skin-dependent window
	g_windowManager.Delete(WINDOW_DIALOG_FULLSCREEN_INFO);

	g_TextureManager.Cleanup();

	g_fontManager.Clear();

	g_colorManager.Clear();

	g_charsetConverter.reset();

	g_infoManager.Clear();
}

bool CApplication::LoadUserWindows()
{
	// Start from wherever home.xml is

	std::vector<CStdString> vecSkinPath;
	g_SkinInfo.GetSkinPaths(vecSkinPath);
	
	for (unsigned int i = 0; i < vecSkinPath.size(); ++i)
	{
		CStdString strPath = URIUtils::AddFileToFolder(vecSkinPath[i], "custom*.xml");
		CLog::Log(LOGINFO, "Loading user windows, path %s", vecSkinPath[i].c_str());
		WIN32_FIND_DATA NextFindFileData;
		HANDLE hFind = FindFirstFile(strPath.c_str(), &NextFindFileData);
		
		while (hFind != INVALID_HANDLE_VALUE)
		{
			WIN32_FIND_DATA FindFileData = NextFindFileData;

			if (!FindNextFile(hFind, &NextFindFileData))
			{
				FindClose(hFind);
				hFind = INVALID_HANDLE_VALUE;
			}

			// skip "up" directories, which come in all queries
			if (!strcmp(FindFileData.cFileName, ".") || !strcmp(FindFileData.cFileName, ".."))
				continue;

			CStdString strFileName = URIUtils::AddFileToFolder(vecSkinPath[i], FindFileData.cFileName);
			CLog::Log(LOGINFO, "Loading skin file: %s", strFileName.c_str());
			CStdString strLower(FindFileData.cFileName);
			strLower.MakeLower();
			strLower = URIUtils::AddFileToFolder(vecSkinPath[i], strLower);
			TiXmlDocument xmlDoc;
			
			if (!xmlDoc.LoadFile(strFileName) && !xmlDoc.LoadFile(strLower))
			{
				CLog::Log(LOGERROR, "unable to load:%s, Line %d\n%s", strFileName.c_str(), xmlDoc.ErrorRow(), xmlDoc.ErrorDesc());
				continue;
			}

			// Root element should be <window>
			TiXmlElement* pRootElement = xmlDoc.RootElement();
			CStdString strValue = pRootElement->Value();
			if (!strValue.Equals("window"))
			{
				CLog::Log(LOGERROR, "file :%s doesnt contain <window>", strFileName.c_str());
				continue;
			}

			// Read the <type> element to get the window type to create
			// If no type is specified, create a CGUIWindow as default
			CGUIWindow* pWindow = NULL;
			CStdString strType;
			
			if (pRootElement->Attribute("type"))
				strType = pRootElement->Attribute("type");
			else
			{
				const TiXmlNode *pType = pRootElement->FirstChild("type");
				if (pType && pType->FirstChild())
					strType = pType->FirstChild()->Value();
			}
			
			int id = WINDOW_INVALID;
			
			if (!pRootElement->Attribute("id", &id))
			{
				const TiXmlNode *pType = pRootElement->FirstChild("id");
				if (pType && pType->FirstChild())
					id = atol(pType->FirstChild()->Value());
			}
			
			int visibleCondition = 0;
			CGUIControlFactory::GetConditionalVisibility(pRootElement, visibleCondition);

			if (strType.Equals("dialog"))
				pWindow = new CGUIDialog(id + WINDOW_HOME, FindFileData.cFileName);
			else if (strType.Equals("submenu"))
				pWindow = new CGUIDialogSubMenu(id + WINDOW_HOME, FindFileData.cFileName);
			else if (strType.Equals("buttonmenu"))
				pWindow = new CGUIDialogButtonMenu(id + WINDOW_HOME, FindFileData.cFileName);
			else
				pWindow = new CGUIStandardWindow(id + WINDOW_HOME, FindFileData.cFileName);

			// Check to make sure the pointer isn't still null
			if (pWindow == NULL)
			{
				CLog::Log(LOGERROR, "Out of memory / Failed to create new object in LoadUserWindows");
				return false;
			}
			
			if (id == WINDOW_INVALID || g_windowManager.GetWindow(WINDOW_HOME + id))
			{
				delete pWindow;
				continue;
			}
			
			pWindow->SetVisibleCondition(visibleCondition, false);
			g_windowManager.AddCustomWindow(pWindow);
		}
		CloseHandle(hFind);
	}
	return true;
}

void CApplication::Process()
{
	// Check if we need to load a new skin
	if(m_dwSkinTime && GetTickCount() >= m_dwSkinTime)
		ReloadSkin();

	// Dispatch the messages generated by python or other threads to the current window
	g_windowManager.DispatchThreadMessages();

	// Process messages, even if a movie is playing
	m_applicationMessenger.ProcessMessages();

	// Process any Python scripts
	g_pythonParser.Process();

	// Process any pending JSON-RPC input keys
	ProcessJsonRpcButtons();

	// Process messages which have to be send to the gui
	// (this can only be done after g_windowManager.Render())
	m_applicationMessenger.ProcessWindowMessages();

	// Update sound - Pump visualization data to callback
	if (m_pPlayer)
		m_pPlayer->DoAudioWork();

	// Do any processing that isn't needed on each run
	if(m_slowTimer.GetElapsedMilliseconds() > 500)
	{
		m_slowTimer.Reset();
		ProcessSlow();
	}
}

// We get called every 500ms
void CApplication::ProcessSlow()
{
	// Check our network state every 15 seconds or when net status changes
	m_network.CheckNetwork(30);

	// Store our file state for use on close()
	UpdateFileState();
	
	// Check for any idle curl connections
	g_curlSessionPool.CheckIdle();

	// Check for any needed sntp update
	if(m_pNTPClient && m_pNTPClient->UpdateNeeded())
		m_pNTPClient->SyncTime();

	// Check if we need to activate the screensaver (if enabled)
	if(g_guiSettings.GetString("screensaver.mode") != "None")
		CheckScreenSaver();

	// Check if we need to shutdown (if enabled)
	if (g_guiSettings.GetInt("system.shutdowntime"))
		CheckShutdown();

	// check if we should restart the player
	CheckDelayedPlayerRestart();

	if (!IsPlayingVideo())
		g_largeTextureManager.CleanupUnusedImages();

#ifdef HAS_UPNP
	// Update upnp renderer state
	if (CUPnP::IsInstantiated())
		CUPnP::GetInstance()->UpdateState();
#endif
}

// Handle the gamepad button presses.  We check for button down,
// then call OnKey() which handles the translation to actions, and sends the
// action to our window manager's OnAction() function, which filters the messages
// to where they're supposed to end up, returning true if the message is successfully
// processed.  If OnKey() returns false, then the key press wasn't processed at all,
// and we can safely process the next key (or next check on the same key in the
// case of the analog sticks which can produce more than 1 key event.)
bool CApplication::ProcessGamepad(float frameTime)
{
	// Handle the gamepad button presses.  We check for button down,
	// then call OnKey() which handles the translation to actions, and sends the
	// action to our window manager's OnAction() function, which filters the messages
	// to where they're supposed to end up, returning true if the message is successfully
	// processed.  If OnKey() returns false, then the key press wasn't processed at all,
	// and we can safely process the next key (or next check on the same key in the
	// case of the analog sticks which can produce more than 1 key event.)

	WORD wButtons = m_DefaultGamepad.wButtons;
	WORD wDpad = wButtons & (XINPUT_GAMEPAD_DPAD_UP | XINPUT_GAMEPAD_DPAD_DOWN | XINPUT_GAMEPAD_DPAD_LEFT | XINPUT_GAMEPAD_DPAD_RIGHT);

	BYTE bLeftTrigger = m_DefaultGamepad.bLeftTrigger;
	BYTE bRightTrigger = m_DefaultGamepad.bRightTrigger;

	// Pass dpad and triggers through the delay controller
	WORD wDir = m_ctrDpad.DpadInput(wDpad, 0 != bLeftTrigger, 0 != bRightTrigger);

	// Map all controller & remote actions to their keys
	if (m_DefaultGamepad.fX1 || m_DefaultGamepad.fY1)
	{
		CKey key(KEY_BUTTON_LEFT_THUMB_STICK, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}

	if (m_DefaultGamepad.fX2 || m_DefaultGamepad.fY2)
	{
		CKey key(KEY_BUTTON_RIGHT_THUMB_STICK, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}

	// Direction specific keys (for defining different actions for each direction)
	// We need to be able to know when it last had a direction, so that we can
	// post the reset direction code the next time around (to reset scrolling,
	// fastforwarding and other analog actions)

	// For the sticks, once it is pushed in one direction (eg up) it will only
	// detect movement in that direction of movement (eg up or down) - the other
	// direction (eg left and right) will not be registered until the stick has
	// been recentered for at least 2 frames.

	// First the right stick
	static int lastRightStickKey = 0;
	int newRightStickKey = 0;
	
	if (lastRightStickKey == KEY_BUTTON_RIGHT_THUMB_STICK_UP || lastRightStickKey == KEY_BUTTON_RIGHT_THUMB_STICK_DOWN)
	{
		if (m_DefaultGamepad.fY2 > 0)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_UP;
		else if (m_DefaultGamepad.fY2 < 0)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_DOWN;
		else if (m_DefaultGamepad.fX2 != 0)
		{
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_UP;
		}
	}
	else if (lastRightStickKey == KEY_BUTTON_RIGHT_THUMB_STICK_LEFT || lastRightStickKey == KEY_BUTTON_RIGHT_THUMB_STICK_RIGHT)
	{
		if (m_DefaultGamepad.fX2 > 0)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_RIGHT;
		else if (m_DefaultGamepad.fX2 < 0)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_LEFT;
		else if (m_DefaultGamepad.fY2 != 0)
		{
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_RIGHT;
		}
	}
	else
	{
		if (m_DefaultGamepad.fY2 > 0 && m_DefaultGamepad.fX2*2 < m_DefaultGamepad.fY2 && -m_DefaultGamepad.fX2*2 < m_DefaultGamepad.fY2)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_UP;
		else if (m_DefaultGamepad.fY2 < 0 && m_DefaultGamepad.fX2*2 < -m_DefaultGamepad.fY2 && -m_DefaultGamepad.fX2*2 < -m_DefaultGamepad.fY2)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_DOWN;
		else if (m_DefaultGamepad.fX2 > 0 && m_DefaultGamepad.fY2*2 < m_DefaultGamepad.fX2 && -m_DefaultGamepad.fY2*2 < m_DefaultGamepad.fX2)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_RIGHT;
		else if (m_DefaultGamepad.fX2 < 0 && m_DefaultGamepad.fY2*2 < -m_DefaultGamepad.fX2 && -m_DefaultGamepad.fY2*2 < -m_DefaultGamepad.fX2)
			newRightStickKey = KEY_BUTTON_RIGHT_THUMB_STICK_LEFT;
	}

	if (lastRightStickKey && newRightStickKey != lastRightStickKey)
	{
		// Was held down last time - and we have a new key now
		// post old key reset message...
		CKey key(lastRightStickKey, 0, 0, 0, 0, 0, 0);
		lastRightStickKey = newRightStickKey;

		if (OnKey(key)) return true;
	}

	lastRightStickKey = newRightStickKey;

	// Post the new key's message
	if (newRightStickKey)
	{
		CKey key(newRightStickKey, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}

	// Now the left stick
	static int lastLeftStickKey = 0;
	int newLeftStickKey = 0;

	if (lastLeftStickKey == KEY_BUTTON_LEFT_THUMB_STICK_UP || lastLeftStickKey == KEY_BUTTON_LEFT_THUMB_STICK_DOWN)
	{
		if (m_DefaultGamepad.fY1 > 0)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_UP;
		else if (m_DefaultGamepad.fY1 < 0)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_DOWN;
	}
	else if (lastLeftStickKey == KEY_BUTTON_LEFT_THUMB_STICK_LEFT || lastLeftStickKey == KEY_BUTTON_LEFT_THUMB_STICK_RIGHT)
	{
		if (m_DefaultGamepad.fX1 > 0)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_RIGHT;
		else if (m_DefaultGamepad.fX1 < 0)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_LEFT;
	}
	else
	{
		// Check for a new control movement
		if (m_DefaultGamepad.fY1 > 0 && m_DefaultGamepad.fX1 < m_DefaultGamepad.fY1 && -m_DefaultGamepad.fX1 < m_DefaultGamepad.fY1)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_UP;
		else if (m_DefaultGamepad.fY1 < 0 && m_DefaultGamepad.fX1 < -m_DefaultGamepad.fY1 && -m_DefaultGamepad.fX1 < -m_DefaultGamepad.fY1)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_DOWN;
		else if (m_DefaultGamepad.fX1 > 0 && m_DefaultGamepad.fY1 < m_DefaultGamepad.fX1 && -m_DefaultGamepad.fY1 < m_DefaultGamepad.fX1)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_RIGHT;
		else if (m_DefaultGamepad.fX1 < 0 && m_DefaultGamepad.fY1 < -m_DefaultGamepad.fX1 && -m_DefaultGamepad.fY1 < -m_DefaultGamepad.fX1)
			newLeftStickKey = KEY_BUTTON_LEFT_THUMB_STICK_LEFT;
	}

	if (lastLeftStickKey && newLeftStickKey != lastLeftStickKey)
	{
		// Was held down last time - and we have a new key now
		// post old key reset message...
		CKey key(lastLeftStickKey, 0, 0, 0, 0, 0, 0);
		lastLeftStickKey = newLeftStickKey;
		if (OnKey(key)) return true;
	}

	lastLeftStickKey = newLeftStickKey;

	// Post the new key's message
	if (newLeftStickKey)
	{
		CKey key(newLeftStickKey, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}

	// Trigger detection
	static int lastTriggerKey = 0;
	int newTriggerKey = 0;

	if (bLeftTrigger)
		newTriggerKey = KEY_BUTTON_LEFT_ANALOG_TRIGGER;
	else if (bRightTrigger)
		newTriggerKey = KEY_BUTTON_RIGHT_ANALOG_TRIGGER;

	if (lastTriggerKey && newTriggerKey != lastTriggerKey)
	{
		// Was held down last time - and we have a new key now
		// post old key reset message...
		CKey key(lastTriggerKey, 0, 0, 0, 0, 0, 0);
		lastTriggerKey = newTriggerKey;
		if (OnKey(key)) return true;
	}

	lastTriggerKey = newTriggerKey;

	// Post the new key's message
	if (newTriggerKey)
	{
		CKey key(newTriggerKey, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}

	// Now the digital buttons via the delay controller...
	if ( wDir & DC_LEFTTRIGGER)
	{
		CKey key(KEY_BUTTON_LEFT_TRIGGER, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if ( wDir & DC_RIGHTTRIGGER)
	{
		CKey key(KEY_BUTTON_RIGHT_TRIGGER, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if ( wDir & DC_LEFT )
	{
		CKey key(KEY_BUTTON_DPAD_LEFT, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if ( wDir & DC_RIGHT)
	{
		CKey key(KEY_BUTTON_DPAD_RIGHT, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if ( wDir & DC_UP )
	{
		CKey key(KEY_BUTTON_DPAD_UP, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if ( wDir & DC_DOWN )
	{
		CKey key(KEY_BUTTON_DPAD_DOWN, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}

	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_BACK)
	{
		CKey key(KEY_BUTTON_BACK, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_START)
	{
		CKey key(KEY_BUTTON_START, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_LEFT_THUMB)
	{
		CKey key(KEY_BUTTON_LEFT_THUMB_BUTTON, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_RIGHT_THUMB)
	{
		CKey key(KEY_BUTTON_RIGHT_THUMB_BUTTON, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_A)
	{
		CKey key(KEY_BUTTON_A, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_B)
	{
		CKey key(KEY_BUTTON_B, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_X)
	{
		CKey key(KEY_BUTTON_X, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_Y)
	{
		CKey key(KEY_BUTTON_Y, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_LEFT_SHOULDER)
	{
		CKey key(KEY_BUTTON_LEFT_SHOULDER, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}
	if (m_DefaultGamepad.wPressedButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER)
	{
		CKey key(KEY_BUTTON_RIGHT_SHOULDER, bLeftTrigger, bRightTrigger, m_DefaultGamepad.fX1, m_DefaultGamepad.fY1, m_DefaultGamepad.fX2, m_DefaultGamepad.fY2, frameTime);
		if (OnKey(key)) return true;
	}

	return false;
}

// ProcessJsonRpcButtons() - Matches Eden's CApplication::ProcessJsonRpcButtons()
// Polls for any pending key from the JSON-RPC Input operations and feeds it through OnKey/OnAction
bool CApplication::ProcessJsonRpcButtons()
{
#ifdef HAS_WEB_SERVER
	uint32_t keyCode = JSONRPC::CJSONRPC::GetInputKey();
	if (keyCode != KEY_INVALID)
	{
		// Reset screensaver on any JSON-RPC input
		ResetScreenSaver();
		if (ResetScreenSaverWindow())
			return true;

		// Translate virtual key codes to actions (matches Eden's keyboard keymap)
		int actionId = 0;
		uint32_t vkey = keyCode & ~KEY_VKEY;
		switch (vkey)
		{
			case 0x82: actionId = ACTION_MOVE_LEFT; break;   // XBMCVK_LEFT
			case 0x83: actionId = ACTION_MOVE_RIGHT; break;  // XBMCVK_RIGHT
			case 0x80: actionId = ACTION_MOVE_UP; break;     // XBMCVK_UP
			case 0x81: actionId = ACTION_MOVE_DOWN; break;   // XBMCVK_DOWN
			case 0x0D: actionId = ACTION_SELECT_ITEM; break; // XBMCVK_RETURN
			case 0x08: actionId = ACTION_NAV_BACK; break;    // XBMCVK_BACK
			default: break;
		}

		if (actionId != 0)
		{
			CAction action(actionId);
			return OnAction(action);
		}

		// Fallback: try through OnKey with ButtonTranslator
		CKey tempKey(keyCode);
		return OnKey(tempKey);
	}
#endif
	return false;
}

// OnKey() translates the key into a CAction which is sent on to our Window Manager.
// The window manager will return true if the event is processed, false otherwise.
// If not already processed, this routine handles global keypresses.  It returns
// true if the key has been processed, false otherwise.
bool CApplication::OnKey(CKey& key) // FIXME : Needs updating to match!
{
	// Get the current active window
	int iWin = g_windowManager.GetActiveWindow();

	// This will be checked for certain keycodes that need
	// special handling if the screensaver is active
	CAction action = CButtonTranslator::GetInstance().GetAction(iWin, key);

	// A key has been pressed.
	// Reset the screensaver timer
	// but not for the analog thumbsticks/triggers
	if(!key.IsAnalogButton())
	{
		ResetScreenSaver();

		// Allow some keys to be processed while the screensaver is active
		if (ResetScreenSaverWindow())
			return true;
	}

	// Change this if we have a dialog up
	if(g_windowManager.HasModalDialog())
	{
		iWin = g_windowManager.GetTopMostModalDialogID() & WINDOW_ID_MASK;
	}

	if (iWin == WINDOW_FULLSCREEN_VIDEO)
	{
		// Current active window is full screen video.
		if (g_application.m_pPlayer && g_application.m_pPlayer->IsInMenu())
		{
			// If player is in some sort of menu, (ie DVDMENU) map buttons differently
			action = CButtonTranslator::GetInstance().GetAction(WINDOW_VIDEO_MENU, key);
		}
		else
		{
			// No then use the fullscreen window section of keymap.xml to map key->action
			action = CButtonTranslator::GetInstance().GetAction(iWin, key);
		}
	}
	else
	{
		// Current active window isnt the fullscreen window
		// just use corresponding section from keymap.xml
		// to map key->action
		
		// First determine if we should use keyboard input directly
/*		bool useKeyboard = key.FromKeyboard() && (iWin == WINDOW_DIALOG_KEYBOARD || iWin == WINDOW_DIALOG_NUMERIC);
		CGUIWindow *window = g_windowManager.GetWindow(iWin);
		
		if (window)
		{
			CGUIControl *control = window->GetFocusedControl();
			if (control)
			{
				if (control->GetControlType() == CGUIControl::GUICONTROL_EDIT ||
				(control->IsContainer() && g_Keyboard.GetShift()))
					useKeyboard = true;
			}
		}
		
		if (useKeyboard)
		{
			action = CAction(0); // Reset our action
			
			if (key.GetFromHttpApi())
				action = CAction(key.GetButtonCode() != KEY_INVALID ? key.GetButtonCode() : 0, key.GetUnicode());
			else
			{
				// See if we've got an ascii key
				if (g_Keyboard.GetUnicode())
					action = CAction(g_Keyboard.GetAscii() | KEY_ASCII, g_Keyboard.GetUnicode());
				else
					action = CAction(g_Keyboard.GetKey() | KEY_VKEY);
			}

			CLog::Log(LOGDEBUG, "%s: %i pressed, trying keyboard action %i", __FUNCTION__, (int) key.GetButtonCode(), action.GetID());

			if (OnAction(action))
				return true;
			
			// Failed to handle the keyboard action, drop down through to standard action
		}*/

		if (/*key.GetFromHttpApi()*/0)
		{
			if (key.GetButtonCode() != KEY_INVALID)
				action = CButtonTranslator::GetInstance().GetAction(iWin, key);
		}
		else
			action = CButtonTranslator::GetInstance().GetAction(iWin, key);
	}

	if (!key.IsAnalogButton())
		CLog::Log(LOGDEBUG, "%s: %i pressed, action is %s", __FUNCTION__, (int) key.GetButtonCode(), action.GetName().c_str());

	bool bResult = false;

	// Play sound before the action unless the button is held, 
	// where we execute after the action as held actions aren't fired every time.
	if(action.GetHoldTime())
	{
		bResult = OnAction(action);
		if(bResult)
			g_audioManager.PlayActionSound(action);
	}
	else
	{
		g_audioManager.PlayActionSound(action);
		bResult = OnAction(action);
	}

	return bResult;
}

bool CApplication::OnAction(CAction &action)
{
	// Special case for switching between GUI & fullscreen mode.
	if (action.GetID() == ACTION_SHOW_GUI)
	{ 
		// Switch to fullscreen mode if we can
		if (SwitchToFullScreen())
			return true;
	}

	// In normal case
	// just pass the action to the current window and let it handle it
	if (g_windowManager.OnAction(action))
	{
//		m_navigationTimer.StartZero(); // TODO
		return true;
	}

	/* Handle extra global presses */

	// Built in functions : Execute the built-in
	if (action.GetID() == ACTION_BUILT_IN_FUNCTION)
	{
		CBuiltins::Execute(action.GetName());
//		m_navigationTimer.StartZero();
		return true;
	}

	// show info : Shows the current video or song information
	if (action.GetID() == ACTION_SHOW_INFO)
	{
		g_infoManager.ToggleShowInfo();
		return true;
	}

	// codec info : Shows the current song, video or picture codec information
	if (action.GetID() == ACTION_SHOW_CODEC)
	{
		g_infoManager.ToggleShowCodec();
		return true;
	}

	// Stop : Stops playing current audio song
	if (action.GetID() == ACTION_STOP)
	{
		StopPlaying();
		return true;
	}

	// Previous : Play previous song from playlist
	if (action.GetID() == ACTION_PREV_ITEM)
	{
		// first check whether we're within 3 seconds of the start of the track
		// if not, we just revert to the start of the track
		if (m_pPlayer && m_pPlayer->CanSeek() && GetTime() > 3)
		{
			SeekTime(0);
			SetPlaySpeed(1);
		}
		else
		{
			g_playlistPlayer.PlayPrevious();
		}
		return true;
	}

	// Next : Play next song from playlist
	if (action.GetID() == ACTION_NEXT_ITEM)
	{
		if (IsPlaying() && m_pPlayer->SkipNext())
			return true;

		g_playlistPlayer.PlayNext();

		return true;
	}

	if (IsPlaying())
	{
		// Pause : Pauses current audio song
		if (action.GetID() == ACTION_PAUSE)
		{
			m_pPlayer->Pause();

			if (!m_pPlayer->IsPaused())
			{ 
				// unpaused - set the playspeed back to normal
				SetPlaySpeed(1);
			}
			
			g_audioManager.Enable(m_pPlayer->IsPaused());
			return true;
		}
		
		if (!m_pPlayer->IsPaused())
		{
			// If we do a FF/RW in my music then map PLAY action togo back to normal speed
			// If we are playing at normal speed, then allow play to pause
			if (action.GetID() == ACTION_PLAYER_PLAY)
			{
				if (m_iPlaySpeed != 1)
				{
					SetPlaySpeed(1);
				}
				else
				{
					m_pPlayer->Pause();
				}
				return true;
			}
			if (action.GetID() == ACTION_PLAYER_FORWARD || action.GetID() == ACTION_PLAYER_REWIND)
			{
				int iPlaySpeed = m_iPlaySpeed;
				if (action.GetID() == ACTION_PLAYER_REWIND && iPlaySpeed == 1) // Enables Rewinding
					iPlaySpeed *= -2;
				else if (action.GetID() == ACTION_PLAYER_REWIND && iPlaySpeed > 1) //goes down a notch if you're FFing
					iPlaySpeed /= 2;
				else if (action.GetID() == ACTION_PLAYER_FORWARD && iPlaySpeed < 1) //goes up a notch if you're RWing
					iPlaySpeed /= 2;
				else
					iPlaySpeed *= 2;

				if (action.GetID() == ACTION_PLAYER_FORWARD && iPlaySpeed == -1) //sets iSpeed back to 1 if -1 (didn't plan for a -1)
					iPlaySpeed = 1;
				if (iPlaySpeed > 32 || iPlaySpeed < -32)
					iPlaySpeed = 1;

				SetPlaySpeed(iPlaySpeed);
				return true;
			}
			else if ((action.GetAmount() || GetPlaySpeed() != 1) && (action.GetID() == ACTION_ANALOG_REWIND || action.GetID() == ACTION_ANALOG_FORWARD))
			{
				// calculate the speed based on the amount the button is held down
				int iPower = (int)(action.GetAmount() * MAX_FFWD_SPEED + 0.5f);
				// returns 0 -> MAX_FFWD_SPEED
				int iSpeed = 1 << iPower;
				if (iSpeed != 1 && action.GetID() == ACTION_ANALOG_REWIND)
					iSpeed = -iSpeed;
				g_application.SetPlaySpeed(iSpeed);
				if (iSpeed == 1)
					CLog::Log(LOGDEBUG,"Resetting playspeed");
				return true;
			}
		}
		// allow play to unpause
		else
		{
			if (action.GetID() == ACTION_PLAYER_PLAY)
			{
				// unpause, and set the playspeed back to normal
				m_pPlayer->Pause();
				g_audioManager.Enable(m_pPlayer->IsPaused());

				g_application.SetPlaySpeed(1);
				return true;
			}
		}
	}

	if (action.GetID() == ACTION_MUTE)
	{
		Mute();
		return true;
	}

	// Check for global volume control
	if (action.GetAmount() && (action.GetID() == ACTION_VOLUME_UP || action.GetID() == ACTION_VOLUME_DOWN)) // TODO: GetAmount()
	{
		// Increase or decrease the volume
		int volume = g_settings.m_nVolumeLevel + g_settings.m_dynamicRangeCompressionLevel;

		// Calculate speed so that a full press will equal 1 second from min to max
		float speed = float(VOLUME_MAXIMUM - VOLUME_MINIMUM);

		if(action.GetRepeat())
			speed *= action.GetRepeat();
		else
			speed /= 50; // 50 fps
		
		if (g_settings.m_bMute)
		{
			// Only unmute if volume is to be increased, otherwise leave muted
			if (action.GetID() == ACTION_VOLUME_DOWN)
				return true;
      
			if (g_settings.m_iPreMuteVolumeLevel == 0) 
				SetVolume(1); 
			else 
			{
				// In muted, unmute 
				Mute();
			}
			return true;
		}

		if (action.GetID() == ACTION_VOLUME_UP)
			volume += (int)((float)fabs(action.GetAmount()) * action.GetAmount() * speed);
		else
			volume -= (int)((float)fabs(action.GetAmount()) * action.GetAmount() * speed);

		SetHardwareVolume(volume);
		g_audioManager.SetVolume(g_settings.m_nVolumeLevel);

		// Show visual feedback of volume change...
		m_guiDialogVolumeBar.Show();
		m_guiDialogVolumeBar.OnAction(action);
		
		return true;
	}

	// Check for global seek control
	if (IsPlaying() && action.GetAmount() && (action.GetID() == ACTION_ANALOG_SEEK_FORWARD || action.GetID() == ACTION_ANALOG_SEEK_BACK))
	{
		if(!m_pPlayer->CanSeek()) return false;

		m_guiDialogSeekBar.OnAction(action);
		return true;
	}

	return false;
}

void CApplication::RenderMemoryStatus()
{
	g_infoManager.UpdateFPS();

#if !defined(_DEBUG) && !defined(PROFILE)
	if (LOG_LEVEL_DEBUG_FREEMEM <= g_advancedSettings.m_logLevel)
#endif
	{
		// Reset the window scaling and fade status
		RESOLUTION res = g_graphicsContext.GetVideoResolution();
		g_graphicsContext.SetRenderingResolution(res, false);

		CStdStringW wszText;
		MEMORYSTATUS stat;
		GlobalMemoryStatus(&stat);
		wszText.Format(L"FreeMem %d/%d KB, FPS %2.1f, CPU %2.0f%%", stat.dwAvailPhys/1024, stat.dwTotalPhys/1024, g_infoManager.GetFPS(), (1.0f - m_idleThread.GetRelativeUsage())*100);

		float x = 0.04f * g_graphicsContext.GetWidth() + g_settings.m_ResInfo[res].Overscan.left;
		float y = 0.04f * g_graphicsContext.GetHeight() + g_settings.m_ResInfo[res].Overscan.top;
		//CGUITextLayout::DrawOutlineText(g_fontManager.GetFont("font13"), x, y, 0xffffffff, 0xff000000, 2, wszText); // TODO
	}
}

void CApplication::FrameMove()
{
	// Currently we calculate the repeat time (ie time from last similar keypress) just global as fps
	float frameTime = m_frameTime.GetElapsedSeconds();
	m_frameTime.StartZero();

	// Never set a frametime less than 2 fps to avoid problems when debuggin and on breaks
	if(frameTime > 0.5) frameTime = 0.5;

	ReadInput(); // Read raw inputs

	// Process input actions
	ProcessGamepad(frameTime);

	g_windowManager.FrameMove();
}

bool CApplication::OnMessage(CGUIMessage& message)
{
	switch (message.GetMessage())
	{
		case GUI_MSG_PLAYBACK_STARTED:
		{
			// Update our infoManager with the new details etc.
			if (m_nextPlaylistItem >= 0)
			{
				// We've started a previously queued item
				CFileItemPtr item = g_playlistPlayer.GetPlaylist(g_playlistPlayer.GetCurrentPlaylist())[m_nextPlaylistItem];
				
				// Update the playlist manager
				int currentSong = g_playlistPlayer.GetCurrentSong();
				int param = ((currentSong & 0xffff) << 16) | (m_nextPlaylistItem & 0xffff);
				CGUIMessage msg(GUI_MSG_PLAYLISTPLAYER_CHANGED, 0, 0, g_playlistPlayer.GetCurrentPlaylist(), param, item);
				g_windowManager.SendThreadMessage(msg);
				g_playlistPlayer.SetCurrentSong(m_nextPlaylistItem);
				*m_itemCurrentFile = *item;
			}
			g_infoManager.SetCurrentItem(*m_itemCurrentFile);
			return true;
		}
		break;

		case GUI_MSG_QUEUE_NEXT_ITEM:
		{
			// Check to see if our playlist player has a new item for us,
			// and if so, we check whether our current player wants the file
			int iNext = g_playlistPlayer.GetNextSong();
			CPlayList& playlist = g_playlistPlayer.GetPlaylist(g_playlistPlayer.GetCurrentPlaylist());

			if (iNext < 0 || iNext >= playlist.size())
			{
				if (m_pPlayer) m_pPlayer->OnNothingToQueueNotify();
				return true; // Nothing to do
			}

			// Ok, grab the next song
			CFileItemPtr item = playlist[iNext];

			// Ok - send the file to the player if it wants it
			if (m_pPlayer && m_pPlayer->QueueNextFile(*item))
			{
				// Player wants the next file
				m_nextPlaylistItem = iNext;
			}
			return true;
		}
		break;

		case GUI_MSG_PLAYBACK_STOPPED:
		case GUI_MSG_PLAYBACK_ENDED:
		case GUI_MSG_PLAYLISTPLAYER_STOPPED:
		{
			if (message.GetMessage() == GUI_MSG_PLAYBACK_ENDED)
			{
				// Sending true to PlayNext() effectively passes bRestart to PlayFile()
				// which is not generally what we want (except for stacks, which are
				// handled above)
				g_playlistPlayer.PlayNext();
			}
			else
			{
				delete m_pPlayer;
				m_pPlayer = NULL;
			}

			if(!IsPlaying())
				g_audioManager.Enable(true);

			if (!IsPlayingVideo() && g_windowManager.GetActiveWindow() == WINDOW_FULLSCREEN_VIDEO)
			{
				g_windowManager.PreviousWindow();
			}

			if (!IsPlayingAudio() && g_windowManager.GetActiveWindow() == WINDOW_VISUALISATION)
			{
				g_settings.Save(); // Save vis settings
				ResetScreenSaverWindow();
				g_windowManager.PreviousWindow();
			}

			return true;
		}
		break;

		case GUI_MSG_FULLSCREEN:
		{
			// Switch to fullscreen, if we can
			SwitchToFullScreen();
			return true;
		}
		break;
		case GUI_MSG_EXECUTE:
			if (message.GetStringParam().length() > 0)
				return ExecuteXBMCAction(message.GetStringParam());
		break;
	}
	return false;
}

bool CApplication::NeedRenderFullScreen()
{
	if(g_windowManager.GetActiveWindow() == WINDOW_FULLSCREEN_VIDEO)
	{
		g_windowManager.UpdateModelessVisibility();

		if(g_windowManager.HasDialogOnScreen()) return true;
 
		CGUIWindowFullScreen *pFSWin = (CGUIWindowFullScreen*)g_windowManager.GetWindow(WINDOW_FULLSCREEN_VIDEO);
		if(!pFSWin)
			 return false;

		return pFSWin->NeedRenderFullScreen();
	}
	return false;
}

void CApplication::RenderFullScreen()
{
	g_ApplicationRenderer.Render(true);
}

void CApplication::DoRenderFullScreen()
{
	if (g_graphicsContext.IsFullScreenVideo()) // TODO
	{
		// Make sure our overlays are closed
/*		CGUIDialog *overlay = (CGUIDialog *)g_windowManager.GetWindow(WINDOW_VIDEO_OVERLAY);
		if (overlay) overlay->Close(true);
		
		overlay = (CGUIDialog *)g_windowManager.GetWindow(WINDOW_MUSIC_OVERLAY);
		if (overlay) overlay->Close(true);
*/
		CGUIWindowFullScreen *pFSWin = (CGUIWindowFullScreen *)g_windowManager.GetWindow(WINDOW_FULLSCREEN_VIDEO);
		if (!pFSWin)
			return;

		// Video renderer leaves its own shaders/sampler state bound.
		// Reset GUI render states before drawing any GUI elements.
		g_graphicsContext.ApplyStateBlock();
		
		pFSWin->RenderFullScreen();

		if (g_windowManager.HasDialogOnScreen())
			g_windowManager.RenderDialogs();
	}
}

void CApplication::DoRender()
{
	if(!m_pd3dDevice)
		return;

	g_graphicsContext.Lock();
	g_graphicsContext.TLock();

	m_pd3dDevice->BeginScene();

	// Set shared GUI render states once per frame
	g_graphicsContext.ApplyStateBlock();

	g_windowManager.UpdateModelessVisibility();

	//SWATHWIDTH of 4 improves fillrates (performance investigator)
#ifdef HAS_XBOX_D3D
  m_pd3dDevice->SetRenderState(D3DRS_SWATHWIDTH, 4);
#endif

	g_windowManager.Render();

	// Now render any dialogs
	g_windowManager.RenderDialogs();

	// reset image scaling and effect states
	g_graphicsContext.SetRenderingResolution(g_graphicsContext.GetVideoResolution(), false);

	RenderMemoryStatus();

	m_pd3dDevice->EndScene();

	m_pd3dDevice->Present( NULL, NULL, NULL, NULL );

	g_graphicsContext.TUnlock();
	g_graphicsContext.Unlock();

	// Reset our info cache - We do this at the end of Render so that it is
	// fresh for the next process(), or after a windowclose animation (where process()
	// isn't called)
	g_infoManager.ResetCache();
}

void CApplication::Render()
{
	// Don't do anything that would require graphiccontext to be locked before here in fullscreen.
	// that stuff should go into renderfullscreen instead as that is called from the renderin thread
	// dont show GUI when playing full screen video
	if (g_graphicsContext.IsFullScreenVideo() && IsPlaying() && !IsPaused())
	{
		Sleep(50);
		ResetScreenSaver();
		g_infoManager.ResetCache();
		return;
	}

	g_ApplicationRenderer.Render();
}

// SwitchToFullScreen() returns true if a switch is made, else returns false
bool CApplication::SwitchToFullScreen()
{
	// Don't switch if there is a dialog on screen or the slideshow is active
	if (g_windowManager.HasModalDialog() || g_windowManager.GetActiveWindow() == WINDOW_SLIDESHOW)
		return false;

	// See if we're playing a video, and are in GUI mode
	if ( IsPlayingVideo() && g_windowManager.GetActiveWindow() != WINDOW_FULLSCREEN_VIDEO)
	{
		// Then switch to fullscreen mode
		g_windowManager.ActivateWindow(WINDOW_FULLSCREEN_VIDEO);
//		g_TextureManager.Flush();
		return true;
	}
	
	// Special case for switching between GUI & visualisation mode. (only if we're playing an audio song)
	if (IsPlayingAudio() && g_windowManager.GetActiveWindow() != WINDOW_VISUALISATION)
	{
		// Then switch to visualisation
		g_windowManager.ActivateWindow(WINDOW_VISUALISATION);
		g_TextureManager.Flush();
		return true;
	}

	return false;
}

void CApplication::SaveFileState()
{
	CStdString progressTrackingFile = m_progressTrackingItem->GetPath();

	if (progressTrackingFile != "")
	{
		if (m_progressTrackingItem->IsVideo())
		{
			CLog::Log(LOGDEBUG, "%s - Saving file state for video item %s", __FUNCTION__, progressTrackingFile.c_str());

			CVideoDatabase videodatabase;
			if (videodatabase.Open())
			{
				// No resume & watched status for livetv
				if (!m_progressTrackingItem->IsLiveTV())
				{
					if (m_progressTrackingVideoResumeBookmark.timeInSeconds < 0.0f)
					{
						videodatabase.ClearBookMarksOfFile(progressTrackingFile, CBookmark::RESUME);
					}
					else if (m_progressTrackingVideoResumeBookmark.timeInSeconds > 0.0f)
					{
						videodatabase.AddBookMarkToFile(progressTrackingFile, m_progressTrackingVideoResumeBookmark, CBookmark::RESUME);
					}
				}

				videodatabase.Close();
			}
		}
	}
}

void CApplication::DelayedPlayerRestart()
{
	m_restartPlayerTimer.StartZero();
}

void CApplication::CheckDelayedPlayerRestart()
{
	if (m_restartPlayerTimer.GetElapsedSeconds() > 3)
	{
		m_restartPlayerTimer.Stop();
		m_restartPlayerTimer.Reset();
		Restart(true);
	}
}

void CApplication::Restart(bool bSamePosition)
{
	// This function gets called when the user changes a setting (like noninterleaved)
	// and which means we gotta close & reopen the current playing file

	// First check if we're playing a file
	if ( !IsPlayingVideo() && !IsPlayingAudio())
		return ;

	if( !m_pPlayer )
		return ;

	SaveFileState();

	// Do we want to return to the current position in the file
	if (false == bSamePosition)
	{
		// No, then just reopen the file and start at the beginning
		PlayFile(*m_itemCurrentFile, true);
		return ;
	}

	// else get current position
	double time = GetTime();

	// Get player state, needed for dvd's
	CStdString state = m_pPlayer->GetPlayerState();

	// set the requested starttime
	m_itemCurrentFile->m_lStartOffset = (long)(time * 75.0);

	// reopen the file
	if ( PlayFile(*m_itemCurrentFile, true) && m_pPlayer )
		m_pPlayer->SetPlayerState(state);
}

PLAYERCOREID CApplication::GetCurrentPlayer()
{
	return m_eCurrentPlayer;
}

void CApplication::UpdateFileState()
{
	// Did the file change?
	if (m_progressTrackingItem->GetPath() != "" && m_progressTrackingItem->GetPath() != CurrentFile())
	{
		SaveFileState();

		// Reset tracking item
		m_progressTrackingItem->Reset();
	}
	else
	{
		if (IsPlayingVideo() || IsPlayingAudio())
		{
			if (m_progressTrackingItem->GetPath() == "")
			{
				// Init some stuff
				*m_progressTrackingItem = CurrentFileItem();
				m_progressTrackingPlayCountUpdate = false;
			}

			if (m_progressTrackingItem->IsVideo())
			{
				// Update bookmark for save
				m_progressTrackingVideoResumeBookmark.player = CPlayerCoreFactory::GetPlayerName(m_eCurrentPlayer);
				m_progressTrackingVideoResumeBookmark.playerState = m_pPlayer->GetPlayerState();
				m_progressTrackingVideoResumeBookmark.thumbNailImage.Empty();

				if (g_advancedSettings.m_videoIgnorePercentAtEnd > 0 &&
				    GetTotalTime() - GetTime() < 0.01f * g_advancedSettings.m_videoIgnorePercentAtEnd * GetTotalTime())
				{
					// Delete the bookmark
					m_progressTrackingVideoResumeBookmark.timeInSeconds = -1.0f;
				}
				else
				if (GetTime() > g_advancedSettings.m_videoIgnoreSecondsAtStart)
				{
					// Update the bookmark
					m_progressTrackingVideoResumeBookmark.timeInSeconds = GetTime();
					m_progressTrackingVideoResumeBookmark.totalTimeInSeconds = GetTotalTime();
				}
				else
				{
					// Do nothing
					m_progressTrackingVideoResumeBookmark.timeInSeconds = 0.0f;
				}
			}
		}
	}
}

void CApplication::StopPlaying()
{
	int iWin = g_windowManager.GetActiveWindow();

	if(IsPlaying())
	{
		 if(m_pPlayer)
			m_pPlayer->CloseFile();

		// Turn off visualisation window when stopping
		if (iWin == WINDOW_VISUALISATION
		||  iWin == WINDOW_FULLSCREEN_VIDEO)
			g_windowManager.PreviousWindow();
	}
}

void CApplication::OnPlayBackEnded()
{
	if(m_bPlaybackStarting)
		return;

	CLog::Log(LOGDEBUG, "%s - Playback has finished", __FUNCTION__);

	// Informs python script currently running playback has ended
	// (does nothing if python is not loaded)
	g_pythonParser.OnPlayBackEnded();

	SaveFileState();

	CGUIMessage msg(GUI_MSG_PLAYBACK_ENDED, 0, 0);
	g_windowManager.SendThreadMessage(msg);
}

void CApplication::OnPlayBackStarted()
{
	if(m_bPlaybackStarting)
		return;

	CLog::Log(LOGDEBUG, "%s - Playback has started", __FUNCTION__);

	// Informs python script currently running playback has started
	// (does nothing if python is not loaded)
	g_pythonParser.OnPlayBackStarted();

	CGUIMessage msg(GUI_MSG_PLAYBACK_STARTED, 0, 0);
	g_windowManager.SendThreadMessage(msg);
}

void CApplication::OnQueueNextItem()
{
	// Informs python script currently running that we are requesting the next track
	// (does nothing if python is not loaded)
	g_pythonParser.OnQueueNextItem(); // Currently unimplemented

	CLog::Log(LOGDEBUG, "Player has asked for the next item");

	CGUIMessage msg(GUI_MSG_QUEUE_NEXT_ITEM, 0, 0);
	g_windowManager.SendThreadMessage(msg);
}

void CApplication::OnPlayBackStopped()
{
	if(m_bPlaybackStarting)
		return;

	CLog::Log(LOGDEBUG, "%s - Playback was stopped", __FUNCTION__);

	// Informs python script currently running playback has ended
	// (does nothing if python is not loaded)
	g_pythonParser.OnPlayBackStopped();

	SaveFileState();

	CGUIMessage msg( GUI_MSG_PLAYBACK_STOPPED, 0, 0 );
	g_windowManager.SendThreadMessage(msg);
}

void CApplication::OnPlayBackPaused()
{
	g_pythonParser.OnPlayBackPaused();

	CLog::Log(LOGDEBUG, "%s - Playback was paused", __FUNCTION__);
}

void CApplication::OnPlayBackResumed()
{
	g_pythonParser.OnPlayBackResumed();

	CLog::Log(LOGDEBUG, "%s - Playback was resumed", __FUNCTION__);
}

void CApplication::OnPlayBackSpeedChanged(int iSpeed)
{
	g_pythonParser.OnPlayBackSpeedChanged(iSpeed);
	CLog::Log(LOGDEBUG, "%s - Playback speed changed", __FUNCTION__);
}

void CApplication::OnPlayBackSeek(int iTime, int seekOffset)
{
	g_pythonParser.OnPlayBackSeek(iTime, seekOffset);

	CLog::Log(LOGDEBUG, "%s - Playback skip", __FUNCTION__);
}

void CApplication::OnPlayBackSeekChapter(int iChapter)
{
	g_pythonParser.OnPlayBackSeekChapter(iChapter);

	CLog::Log(LOGDEBUG, "%s - Playback skip", __FUNCTION__);
}

bool CApplication::PlayFile(const CFileItem& item, bool bRestart)
{
	if (!bRestart)
	{
		m_iPlaySpeed = 1;
		*m_itemCurrentFile = item;
		m_nextPlaylistItem = -1;
	}
	
	// Tell system we are starting a file
	m_bPlaybackStarting = true;
	CPlayerOptions options;

	options.starttime = item.m_lStartOffset / 75.0;

	if (item.IsVideo())
	{
		// open the d/b and retrieve the bookmarks for the current movie
		CVideoDatabase dbs;
		dbs.Open();

		if( item.m_lStartOffset == STARTOFFSET_RESUME )
		{
			options.starttime = 0.0f;
			CBookmark bookmark;
			if(dbs.GetResumeBookMark(item.GetPath(), bookmark))
			{
				options.starttime = bookmark.timeInSeconds;
				options.state = bookmark.playerState;
			}
		}

		dbs.Close();
	}

	PLAYERCOREID eNewCore = EPC_NONE;

	if (bRestart)
	{
		if (m_eForcedNextPlayer != EPC_NONE)
			eNewCore = m_eForcedNextPlayer;
		else if (m_eCurrentPlayer == EPC_NONE)
			eNewCore = CPlayerCoreFactory::GetDefaultPlayer(item);
		else
			eNewCore = m_eCurrentPlayer;
	}
	else
	{
		eNewCore = CPlayerCoreFactory::GetDefaultPlayer(item);

		if (m_eForcedNextPlayer != EPC_NONE)
			eNewCore = m_eForcedNextPlayer;
	}

	// This really aught to be inside !bRestart, but since PlayStack
	// uses that to init playback, we have to keep it outside	
	int playlist = g_playlistPlayer.GetCurrentPlaylist();
	
	if (playlist == PLAYLIST_VIDEO && g_playlistPlayer.GetPlaylist(playlist).size() > 1)
	{
		// Playing from a playlist by the looks
		// don't switch to fullscreen if we are not playing the first item...
		options.fullscreen = !g_playlistPlayer.HasPlayedFirstFile() && g_advancedSettings.m_fullScreenOnMovieStart && !g_settings.m_bStartVideoWindowed;
	}
	// TODO: stacked items (m_currentStack) not ported, keeps the fullscreen
	// decision for the first part of a stack here
	else
		options.fullscreen = g_advancedSettings.m_fullScreenOnMovieStart && !g_settings.m_bStartVideoWindowed;

	// Reset m_bStartVideoWindowed as it's a temp setting
	g_settings.m_bStartVideoWindowed = false;
	
	// Reset any forced player
	m_eForcedNextPlayer = EPC_NONE;

	// We should restart the player, unless the previous and next tracks are using
	// one of the players that allows gapless playback (paplayer, dvdplayer)
	if (m_pPlayer)
	{
		if ( !(m_eCurrentPlayer == eNewCore && (m_eCurrentPlayer == EPC_DVDPLAYER || m_eCurrentPlayer  == EPC_PAPLAYER)) )
		{
			delete m_pPlayer;
			m_pPlayer = NULL;
		}
	}

	if (!m_pPlayer)
	{
		m_eCurrentPlayer = eNewCore;
		m_pPlayer = CPlayerCoreFactory::CreatePlayer(eNewCore, *this);
	}

	bool bResult;
	if(m_pPlayer)
	{
		// Don't hold graphicscontext here since player
		// may wait on another thread, that requires gfx
//		CSingleExit ex(g_graphicsContext);
		bResult = m_pPlayer->OpenFile(item, options);
	}
	else
	{
		CLog::Log(LOGERROR, "Error creating player for item %s (File doesn't exist?)", item.GetPath());
		bResult = false;
	}

	if(bResult)
	{
		if(m_iPlaySpeed != 1)
		{
			int iSpeed = m_iPlaySpeed;
			m_iPlaySpeed = 1;
			SetPlaySpeed(iSpeed);
		}

		if(IsPlayingAudio())
		{
			if (g_windowManager.GetActiveWindow() == WINDOW_FULLSCREEN_VIDEO)
				g_windowManager.ActivateWindow(WINDOW_VISUALISATION);
		}

		if(IsPlayingVideo())
		{
			if (g_windowManager.GetActiveWindow() == WINDOW_VISUALISATION)
				g_windowManager.ActivateWindow(WINDOW_FULLSCREEN_VIDEO);

			// if player didn't manage to switch to fullscreen by itself do it here
			if(options.fullscreen && g_renderManager.IsStarted()
				&& g_windowManager.GetActiveWindow() != WINDOW_FULLSCREEN_VIDEO)
			{
				SwitchToFullScreen();
			}

			// Populate stream details (codec, resolution, etc.) from the player
			CVideoInfoTag *details = m_itemCurrentFile->GetVideoInfoTag();
			if (!details->HasStreamDetails() ||
			     details->m_streamDetails.GetVideoDuration() <= 0)
			{
				if (m_pPlayer->GetStreamDetails(details->m_streamDetails) && details->HasStreamDetails())
				{
					CLog::Log(LOGDEBUG, "%s - got stream details from player", __FUNCTION__);
					
					// TODO: Video DB
				}
			}
		}

		g_audioManager.Enable(false);
	}

	m_bPlaybackStarting = false;

	if(bResult)
	{
		// We must have started, otherwise player might send this later
		if(IsPlaying())
			OnPlayBackStarted();
		else
			OnPlayBackEnded();
	}

	return bResult;
}

bool CApplication::IsPlaying() const
{
	if(!m_pPlayer)
		return false;

	if(!m_pPlayer->IsPlaying())
		return false;

	return true;
}

bool CApplication::IsPaused() const
{
	if(!m_pPlayer)
		return false;

	if(!m_pPlayer->IsPlaying())
		return false;
	
	return m_pPlayer->IsPaused();
}

bool CApplication::IsPlayingAudio() const
{
	if(!m_pPlayer)
		return false;

	if(!m_pPlayer->IsPlaying())
		return false;
	
	if(m_pPlayer->HasVideo())
		return false;
	
	if(m_pPlayer->HasAudio())
		return true;
	
	return false;
}

bool CApplication::IsPlayingVideo() const
{
	if(!m_pPlayer)
		return false;

	if(!m_pPlayer->IsPlaying())
		return false;

	if(m_pPlayer->HasVideo())
		return true;

	return false;
}

void CApplication::SetPlaySpeed(int iSpeed)
{
	if (!IsPlayingAudio() && !IsPlayingVideo())
		return ;

	if (m_iPlaySpeed == iSpeed)
		return ;

	if (!m_pPlayer->CanSeek())
		return;

	if (m_pPlayer->IsPaused())
	{
		if (
			((m_iPlaySpeed > 1) && (iSpeed > m_iPlaySpeed)) ||
			((m_iPlaySpeed < -1) && (iSpeed < m_iPlaySpeed))
		)
		{
			iSpeed = m_iPlaySpeed; // From pause to ff/rw, do previous ff/rw speed
		}
		m_pPlayer->Pause();
	}

	m_iPlaySpeed = iSpeed;

	m_pPlayer->ToFFRW(m_iPlaySpeed);

	if (m_iPlaySpeed == 1)
	{
		// Restore volume
		m_pPlayer->SetVolume(g_settings.m_nVolumeLevel);
	}
	else
	{
		// Mute volume
		m_pPlayer->SetVolume(VOLUME_MINIMUM);
	}
}

int CApplication::GetPlaySpeed() const
{
	return m_iPlaySpeed;
}

// Returns the current time in seconds of the currently playing media.
// Fractional portions of a second are possible. This returns a double to
// be consistent with GetTotalTime() and SeekTime().
double CApplication::GetTime() const
{
	double dTime = 0.0;

	if(IsPlaying() && m_pPlayer)
		dTime = static_cast<double>(m_pPlayer->GetTime() * 0.001f);
	
	return dTime;
}

// Returns the total time in seconds of the current media. Fractional
// portions of a second are possible - but not necessarily supported by the
// player class.  This returns a double to be consistent with GetTime() and
// SeekTime().
double CApplication::GetTotalTime() const
{
	double dTime = 0.0;

	if(IsPlaying() && m_pPlayer)
		dTime = m_pPlayer->GetTotalTime();
	
	return dTime;
}

// Sets the current position of the currently playing media to the specified
// time in seconds.  Fractional portions of a second are valid. The passed
// time is the time offset from the beginning of the file as opposed to a
// delta from the current position.  This method accepts a double to be
// consistent with GetTime() and GetTotalTime().
void CApplication::SeekTime( double dTime )
{
	if (IsPlaying() && m_pPlayer && (dTime >= 0.0))
	{
		if (!m_pPlayer->CanSeek()) return;
/*		
		if (m_itemCurrentFile->IsStack() && m_currentStack->Size() > 0)
		{
			// find the item in the stack we are seeking to, and load the new
			// file if necessary, and calculate the correct seek within the new
			// file.  Otherwise, just fall through to the usual routine if the
			// time is higher than our total time.
			for (int i = 0; i < m_currentStack->Size(); i++)
			{
				if ((*m_currentStack)[i]->m_lEndOffset > dTime)
				{
					long startOfNewFile = (i > 0) ? (*m_currentStack)[i-1]->m_lEndOffset : 0;
				
					if (m_currentStackPosition == i)
						m_pPlayer->SeekTime((__int64)((dTime - startOfNewFile) * 1000.0));
					else
					{
						// seeking to a new file
						m_currentStackPosition = i;
						CFileItem item(*(*m_currentStack)[i]);
						item.m_lStartOffset = (long)((dTime - startOfNewFile) * 75.0);
					
						// Don't just call "PlayFile" here, as we are quite likely called from the
						// player thread, so we won't be able to delete ourselves.
						m_applicationMessenger.PlayFile(item, true);
					}
					return;
				}
			}
		}
		// Convert to milliseconds and perform seek
*/		m_pPlayer->SeekTime( static_cast<__int64>(dTime * 1000.0 ));
	}
}

float CApplication::GetPercentage() const
{
	if(IsPlaying() && m_pPlayer)
		return m_pPlayer->GetPercentage();

	return 0.0f;
}

void CApplication::StartIdleThread()
{
	m_idleThread.Create(false, 0x100);
}

void CApplication::StopIdleThread()
{
	m_idleThread.StopThread();
}

void CApplication::StartTimeServer()
{
	if(/*g_guiSettings.GetBool("locale.timeserver") &&*/ m_network.IsAvailable())
	{
		if(!m_pNTPClient)
		{
			CLog::Log(LOGNOTICE, "Start timeserver client");

			m_pNTPClient = new CNTPClient();
			m_pNTPClient->SyncTime();
		}
	}
}

void CApplication::StopTimeServer()
{
	if(m_pNTPClient)
	{
		CLog::Log(LOGNOTICE, "Stop time server client");
		SAFE_DELETE(m_pNTPClient);
	}
}

void CApplication::StartFtpServer()
{
	if(/*g_guiSettings.GetBool("services.ftpserver") &&*/ m_network.IsAvailable())
	{
		CLog::Log(LOGNOTICE, "FTP Server: Starting...");
		if(!m_pFTPServer)
		{
			m_pFTPServer = new CFTPServer();
			m_pFTPServer->Start();
		}
	}
}

void CApplication::StopFtpServer()
{
	if(m_pFTPServer)
	{
		CLog::Log(LOGINFO, "FTP Server: Stopping...");

		std::vector<CFTPServerConn*> vecConnections;
		m_pFTPServer->GetAllConnections(vecConnections);

		for(int i = 0; i < (int)vecConnections.size(); i++)
		{
			CFTPServerConn* pConnection = vecConnections[i];

			if(pConnection)
			{
				CLog::Log(LOGNOTICE, "%s - Closing FTP connection %i", pConnection->GetID());
				m_pFTPServer->CloseConnection(pConnection->GetID());
			}
		}

		m_pFTPServer->StopThread();
		delete m_pFTPServer;
		m_pFTPServer = NULL;

		CLog::Log(LOGINFO, "FTP Server: Stopped");
	}
}

#ifdef HAS_WEB_SERVER
bool CApplication::StartWebServer()
{
	if (g_guiSettings.GetBool("services.webserver") && m_network.IsAvailable())
	{
		int webPort = atoi(g_guiSettings.GetString("services.webserverport"));
		CLog::Log(LOGNOTICE, "Webserver: Starting...");

		if (m_WebServer.Start(webPort, g_guiSettings.GetString("services.webserverusername"), g_guiSettings.GetString("services.webserverpassword")))
		{
			CLog::Log(LOGNOTICE, "Webserver: Started on port %d", webPort);
			return true;
		}
		else
		{
			CLog::Log(LOGERROR, "Webserver: Failed to start on port %i", webPort);
		}
	}
	return false;
}

void CApplication::StopWebServer()
{
	if (m_WebServer.IsStarted())
	{
		CLog::Log(LOGNOTICE, "Webserver: Stopping...");
		
		m_WebServer.Stop();
		
		if (!m_WebServer.IsStarted())
			CLog::Log(LOGNOTICE, "Webserver: Stopped...");
		else
			CLog::Log(LOGWARNING, "Webserver: Failed to stop.");
	}
}
#endif

#ifdef HAS_UPNP
void CApplication::StartUPnP()
{
	CUPnP::GetInstance()->StartClient();
	StartUPnPRenderer();
}

void CApplication::StopUPnP()
{
	CUPnP::ReleaseInstance(false);
}

void CApplication::StartUPnPRenderer()
{
	CLog::Log(LOGNOTICE, "starting upnp renderer");
	CUPnP::GetInstance()->StartRenderer();
}

void CApplication::StopUPnPRenderer()
{
	if (CUPnP::IsInstantiated())
	{
		CLog::Log(LOGNOTICE, "stopping upnp renderer");
		CUPnP::GetInstance()->StopRenderer();
	}
}
#endif

const CStdString& CApplication::CurrentFile()
{
	return m_itemCurrentFile->GetPath();
}

bool CApplication::IsCurrentThread() const
{
	return CThread::IsCurrentThread(m_threadID);
}

void CApplication::ResetScreenSaver()
{
	// Reset our timers
	m_shutdownTimer.StartZero();
	m_idleTimer.StartZero();

	// Screen saver timer is reset only if we're not already in screensaver mode
	if(!m_bScreenSave && m_iScreenSaveLock == 0)
		m_screenSaverTimer.StartZero();
}

int CApplication::GlobalIdleTime()
{
	if(!m_idleTimer.IsRunning())
	{
		m_idleTimer.Stop();
		m_idleTimer.StartZero();
	}

	return (int)m_idleTimer.GetElapsedSeconds();
}

bool CApplication::ResetScreenSaverWindow()
{
	if (m_iScreenSaveLock == 2)
		return false;

	// If Screen saver is active
	if(m_bScreenSave)
	{
		if (m_iScreenSaveLock == 0)
			if (g_settings.GetMasterProfile().getLockMode() != LOCK_MODE_EVERYONE &&
				(g_settings.UsingLoginScreen() || g_guiSettings.GetBool("masterlock.startuplock")) &&
				g_settings.GetCurrentProfile().getLockMode() != LOCK_MODE_EVERYONE &&
				m_screenSaverMode != "Dim" && m_screenSaverMode != "Black" && m_screenSaverMode != "Visualisation")
			{
				m_iScreenSaveLock = 2;
				CGUIMessage msg(GUI_MSG_CHECK_LOCK,0,0);
				g_windowManager.GetWindow(WINDOW_SCREENSAVER)->OnMessage(msg);
			}
			
		if (m_iScreenSaveLock == -1)
		{
			m_iScreenSaveLock = 0;
			return true;
		}

		// Disable screensaver
		m_bScreenSave = false;
		m_iScreenSaveLock = 0;
		m_screenSaverTimer.StartZero();

		if(m_screenSaverMode != "None")
		{
			// We're in screensaver window
			if (g_windowManager.GetActiveWindow() == WINDOW_SCREENSAVER)
				g_windowManager.PreviousWindow(); // Show the previous window
		}

		return true;
	}
	else
		return false;
}

void CApplication::CheckScreenSaver()
{
	// If the screen saver window is active, then clearly we are already active
	if(g_windowManager.IsWindowActive(WINDOW_SCREENSAVER))
	{
		m_bScreenSave = true;
		return;
	}

	bool resetTimer = false;
	if(IsPlayingVideo() && !m_pPlayer->IsPaused()) // Are we playing video and it is not paused?
		resetTimer = true;

	if (IsPlayingAudio() && g_windowManager.GetActiveWindow() == WINDOW_VISUALISATION) // Are we playing some music in fullscreen vis?
		resetTimer = true;

	if(resetTimer)
	{
		m_screenSaverTimer.StartZero();
		return;
	}

	if(m_bScreenSave) // Already running the screensaver
		return;

	if(m_screenSaverTimer.GetElapsedSeconds() > g_guiSettings.GetInt("screensaver.time") * 60)
		ActivateScreenSaver();
}

void CApplication::CheckShutdown()
{
	// First check if we should reset the timer
	bool resetTimer = false;

	if (IsPlaying()) // is something playing?
		resetTimer = true;

	if (m_pFTPServer) // is FTP active?
	{
		std::vector<CFTPServerConn*> vecConnections;
		m_pFTPServer->GetAllConnections(vecConnections);
		
		if (!vecConnections.empty())
			resetTimer = true;
	}

	// TODO
/*	
	if (pMusicScan && pMusicScan->IsScanning()) // music scanning?
		resetTimer = true;

	if (pVideoScan && pVideoScan->IsScanning()) // video scanning?
		resetTimer = true;	
*/
	if (g_windowManager.IsWindowActive(WINDOW_DIALOG_PROGRESS)) // progress dialog is onscreen
		resetTimer = true;

	if (resetTimer)
	{
		m_shutdownTimer.StartZero();
		return;
	}

	if (m_shutdownTimer.GetElapsedSeconds() > g_guiSettings.GetInt("system.shutdowntime") * 60)
	{
		m_applicationMessenger.Shutdown(); // Turn off the box
	}
}

void CApplication::ActivateScreenSaver()
{
	// Get Screensaver Mode
	m_screenSaverMode = g_guiSettings.GetString("screensaver.mode");

	// Disable screensaver lock from the login screen
	m_iScreenSaveLock = g_windowManager.GetActiveWindow() == WINDOW_LOGIN_SCREEN ? 1 : 0;

	if(m_screenSaverMode != "None")
	{
		if (IsPlayingAudio())
		{
			// Activate the visualisation
			m_screenSaverMode = "Visualisation";
			g_windowManager.ActivateWindow(WINDOW_VISUALISATION);
			return;
		}

		g_windowManager.ActivateWindow(WINDOW_SCREENSAVER);
		return;
	}
}

int CApplication::GetVolume() const
{
	// Converts the hardware volume (in mB) to a percentage
	return int(((float)(g_settings.m_nVolumeLevel + g_settings.m_dynamicRangeCompressionLevel - VOLUME_MINIMUM)) / (VOLUME_MAXIMUM - VOLUME_MINIMUM)*100.0f + 0.5f);
}

void CApplication::SetVolume(int iPercent) // TODO
{
	// Convert the percentage to a mB (milliBell) value (*100 for dB)
	long hardwareVolume = (long)((float)iPercent * 0.01f * (VOLUME_MAXIMUM - VOLUME_MINIMUM) + VOLUME_MINIMUM);

	SetHardwareVolume(hardwareVolume);
	g_audioManager.SetVolume(g_settings.m_nVolumeLevel);
}

void CApplication::SetHardwareVolume(long hardwareVolume)
{
	if (hardwareVolume >= VOLUME_MAXIMUM) // + VOLUME_DRC_MAXIMUM
		hardwareVolume = VOLUME_MAXIMUM;// + VOLUME_DRC_MAXIMUM;
	if (hardwareVolume <= VOLUME_MINIMUM)
		hardwareVolume = VOLUME_MINIMUM;

	// Update our settings
	if (hardwareVolume > VOLUME_MAXIMUM)
	{
		g_settings.m_dynamicRangeCompressionLevel = hardwareVolume - VOLUME_MAXIMUM;
		g_settings.m_nVolumeLevel = VOLUME_MAXIMUM;
	}
	else
	{
		g_settings.m_dynamicRangeCompressionLevel = 0;
		g_settings.m_nVolumeLevel = hardwareVolume;
	}

	// Update mute state
	if(!g_settings.m_bMute && hardwareVolume <= VOLUME_MINIMUM) //TODO: WIP Need mute dialog!!
	{
		g_settings.m_bMute = true;

		if (!m_guiDialogMuteBug.IsDialogRunning())
			m_guiDialogMuteBug.Show();
	}
	else if(g_settings.m_bMute && hardwareVolume > VOLUME_MINIMUM)
	{
		g_settings.m_bMute = false;

		if (m_guiDialogMuteBug.IsDialogRunning())
			m_guiDialogMuteBug.Close();
	}

	// and tell our player to update the volume
	if(m_pPlayer)
		m_pPlayer->SetVolume(g_settings.m_nVolumeLevel);
}

void CApplication::Mute(void)
{
	if (g_settings.m_bMute)
	{
		// Muted - unmute.
		// In case our premutevolume is 0, return to 100% volume
		if(g_settings.m_iPreMuteVolumeLevel == 0)
		{
			SetVolume(100);
		}
		else
		{
			SetVolume(g_settings.m_iPreMuteVolumeLevel);
			g_settings.m_iPreMuteVolumeLevel = 0;
		}
		m_guiDialogVolumeBar.Show();
	}
	else
	{
		// mute
		g_settings.m_iPreMuteVolumeLevel = GetVolume();
		SetVolume(0);
	}
}

bool CApplication::ExecuteXBMCAction(std::string actionStr)
{
	// See if it is a user set string
	CLog::Log(LOGDEBUG,"%s : Translating %s", __FUNCTION__, actionStr.c_str());
	CGUIInfoLabel info(actionStr, "");
	actionStr = info.GetLabel(0);
	CLog::Log(LOGDEBUG,"%s : To %s", __FUNCTION__, actionStr.c_str());

	// User has asked for something to be executed
	if (CBuiltins::HasCommand(actionStr))
			CBuiltins::Execute(actionStr);
	else
	{
		// Try translating the action from our ButtonTranslator
		int actionID;

		if (CButtonTranslator::TranslateActionString(actionStr.c_str(), actionID))
		{
			OnAction(CAction(actionID));
			return true;
		}

		CFileItem item(actionStr, false);

/*		if (item.IsPythonScript()) //TODO
		{
			// A python script
			unsigned int argc = 1;
			char ** argv = new char*[argc];
			argv[0] = (char*)item.GetPath().c_str();
			g_pythonParser.evalFile(argv[0], argc, (const char**)argv);
			delete [] argv;
		}
		else if (item.IsXEX()) //TODO
		{
			// an XEX
			int iRegion;
			if (g_guiSettings.GetBool("myprograms.gameautoregion"))
			{
				CXBE xbe;
				iRegion = xbe.ExtractGameRegion(item.GetPath());

				if (iRegion < 1 || iRegion > 7)
					iRegion = 0;
				
				iRegion = xbe.FilterRegion(iRegion);
			}
			else
				iRegion = 0;
			
			CUtil::RunXEX(item.GetPath().c_str(),NULL,F_VIDEO(iRegion));
		}
		else if (item.IsAudio() || item.IsVideo())
		{
			// An audio or video file
			PlayFile(item);
		}
		else*/
			return false;
	}
	return true;
}

void CApplication::Cleanup()
{
	try
	{
		// Windows
		g_windowManager.Delete(WINDOW_HOME);
		g_windowManager.Delete(WINDOW_FULLSCREEN_VIDEO);
		g_windowManager.Delete(WINDOW_PROGRAMS);
		g_windowManager.Delete(WINDOW_SCRIPTS);
		g_windowManager.Delete(WINDOW_SCRIPTS_INFO);
		g_windowManager.Delete(WINDOW_VIDEOS);
		g_windowManager.Delete(WINDOW_MUSIC_FILES);
		g_windowManager.Delete(WINDOW_PICTURES);
		g_windowManager.Delete(WINDOW_SLIDESHOW);
		g_windowManager.Delete(WINDOW_SETTINGS_MENU);
		g_windowManager.Delete(WINDOW_SETTINGS_MYPICTURES); // All the settings categories
		g_windowManager.Delete(WINDOW_SCREENSAVER);
		g_windowManager.Delete(WINDOW_SYSTEM_INFORMATION);
		g_windowManager.Delete(WINDOW_WEATHER);
		g_windowManager.Delete(WINDOW_VISUALISATION);
		g_windowManager.Delete(WINDOW_FILES);
		g_windowManager.Delete(WINDOW_OSD);
		g_windowManager.Delete(WINDOW_LOGIN_SCREEN);
		g_windowManager.Delete(WINDOW_SETTINGS_PROFILES);

		// Settings Windows
		g_windowManager.Remove(WINDOW_SETTINGS_MYWEATHER);

		// Dialogs
		g_windowManager.Delete(WINDOW_DIALOG_YES_NO);
		g_windowManager.Delete(WINDOW_DIALOG_PROGRESS);
		g_windowManager.Delete(WINDOW_DIALOG_CONTEXT_MENU);
		g_windowManager.Delete(WINDOW_DIALOG_BUTTON_MENU);
		g_windowManager.Delete(WINDOW_DIALOG_PROFILE_SETTINGS);
		g_windowManager.Delete(WINDOW_DIALOG_LOCK_SETTINGS);
		g_windowManager.Delete(WINDOW_DIALOG_MEDIA_SOURCE);
		g_windowManager.Delete(WINDOW_DIALOG_FAVOURITES);
		g_windowManager.Delete(WINDOW_DIALOG_NETWORK_SETUP);
		g_windowManager.Delete(WINDOW_DIALOG_BUSY);
		g_windowManager.Delete(WINDOW_DIALOG_PICTURE_INFO);
		g_windowManager.Delete(WINDOW_DIALOG_KEYBOARD);
		g_windowManager.Delete(WINDOW_DIALOG_NUMERIC);
		g_windowManager.Delete(WINDOW_DIALOG_GAMEPAD);
		g_windowManager.Delete(WINDOW_DIALOG_SELECT);
		g_windowManager.Delete(WINDOW_DIALOG_OK);
		g_windowManager.Delete(WINDOW_DIALOG_VIDEO_OSD_SETTINGS);
		g_windowManager.Delete(WINDOW_DIALOG_AUDIO_OSD_SETTINGS);
		g_windowManager.Delete(WINDOW_DIALOG_VIDEO_BOOKMARKS);
		g_windowManager.Delete(WINDOW_DIALOG_SLIDER);

		g_windowManager.Remove(WINDOW_DIALOG_SEEK_BAR);
		g_windowManager.Remove(WINDOW_DIALOG_VOLUME_BAR);

		// Free shared GPU resources before releasing the device
		CGUITextureD3D::FreeShared();

		// Reset our d3d params
		g_graphicsContext.SetD3DDevice(NULL);
		g_graphicsContext.SetD3DParameters(NULL);

		g_infoManager.Clear();
		g_localizeStrings.Clear();
		g_settings.Clear();
		g_guiSettings.Clear();
		g_advancedSettings.Clear();
		CButtonTranslator::GetInstance().Clear();

		ffmpeg_threading_deinit();
	}
	catch(...)
	{
		CLog::Log(LOGERROR, "Exception in CApplication::Cleanup()");
	}
}

void CApplication::Stop()
{
	try
	{
		CLog::Log(LOGNOTICE, "Storing total System Uptime");
		g_settings.m_iSystemTimeTotalUp = g_settings.m_iSystemTimeTotalUp + (int)(CTimeUtils::GetFrameTime() / 60000);
		
		// Update the settings information (volume, uptime etc. need saving)
		if(XFILE::CFile::Exists(g_settings.GetSettingsFile()))
		{
			CLog::Log(LOGNOTICE, "Saving settings");
			g_settings.Save();
		}
		else
			CLog::Log(LOGNOTICE, "Not saving settings (settings.xml is not present)");

		m_bStop = true;

		CLog::Log(LOGNOTICE, "Stop all services");
		StopServices();

		if(m_pPlayer)
		{
			CLog::Log(LOGNOTICE, "Stop player");
			delete m_pPlayer;
			m_pPlayer = NULL;
		}

		m_applicationMessenger.Cleanup();

		CLog::Log(LOGNOTICE, "Unload skin");
		UnloadSkin();

		m_network.Deinitialize();

		// Shutdown XAudio2
		g_audioContext.DeInitialize();

		// Unmount our drives
//		m_drivesManager.Unmount(); //FIXME - Causes a crash atm

		CLog::Log(LOGNOTICE, "Stopped");
	}
	catch(...)
	{
		CLog::Log(LOGERROR, "Exception in CApplication::Stop()");
	}

	Destroy();
}