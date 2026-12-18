#include "Settings.h"
#include "Application.h"
#include "utils\Log.h"
#include "GUISettings.h"
#include "guilib\XMLUtils.h"
#include "utils\URIUtils.h"
#include "AdvancedSettings.h"
#include "URL.h"
#include "filesystem\File.h"
#include "filesystem\Directory.h"
#include "filesystem\SpecialProtocol.h"
#include "guilib\GUIInfoManager.h"
#include "guilib\GUIWindowManager.h"
#include "guilib\GUIUserMessages.h"
#include "guilib\dialogs\GUIDialogYesNo.h"
#include "guilib\windows\GUIWindowFileManager.h"
#include "guilib\LocalizeStrings.h"
#include "LangInfo.h"
#include "ButtonTranslator.h"
#include "utils\CharsetConverter.h"

class CSettings g_settings;
extern CStdString g_LoadErrorStr;

CSettings::CSettings()
{
}

CSettings::~CSettings()
{
}

void CSettings::Initialize()
{
	for(int i = HDTV_1080p; i <= PAL60_16x9; i++)
	{
		g_graphicsContext.ResetScreenParameters((RESOLUTION)i);
		g_graphicsContext.ResetOverscan((RESOLUTION)i, m_ResInfo[i].Overscan);
	}

	m_iMyMusicStartWindow = WINDOW_MUSIC_FILES;
	m_bMyMusicSongThumbInVis = false; // Used for music info in vis screen

	m_nVolumeLevel = 0;
	m_dynamicRangeCompressionLevel = 0;
	m_iPreMuteVolumeLevel = 0;
	m_bMute = false;
	m_bStartVideoWindowed = false;

	m_fZoomAmount = 1.0f;
	m_fPixelRatio = 1.0f;

	m_strVideoExtensions = ".m4v|.3gp|.nsv|.ts|.ty|.strm|.pls|.rm|.rmvb|.m3u|.ifo|.mov|.qt|.divx|.xvid|.bivx|.vob|.nrg|.img|.iso|.pva|.wmv|.asf|.asx|.ogm|.m2v|.avi|.bin|.dat|.mpg|.mpeg|.mp4|.mkv|.avc|.vp3|.svq3|.nuv|.viv|.dv|.fli|.flv|.rar|.001|.wpl|.zip|.vdr|.dvr-ms";
	m_strAudioExtensions = ".nsv|.m4a|.flac|.aac|.strm|.pls|.rm|.mpa|.wav|.wma|.ogg|.mp3|.mp2|.m3u|.mod|.amf|.669|.dmf|.dsm|.far|.gdm|.imf|.it|.m15|.med|.okt|.s3m|.stm|.sfx|.ult|.uni|.xm|.sid|.ac3|.dts|.cue|.aif|.aiff|.wpl|.ape|.mac|.mpc|.mp+|.mpp|.shn|.zip|.rar|.wv|.nsf|.spc|.gym|.adplug|.adx|.dsp|.adp|.ymf|.ast|.afc|.hps|.xsp|.xwav|.waa|.wvs|.wam|.gcm|.idsp|.mpdsp|.mss|.spt|.rsd";
	m_strPictureExtensions = ".png|.jpg|.jpeg|.bmp|.gif|.ico|.tif|.tiff|.tga|.pcx|.cbz|.zip|.cbr|.rar|.m3u";

	m_logFolder = "D:\\"; // Log file location //TODO: Set in App:Create
	m_iSystemTimeTotalUp = 0;

	m_usingLoginScreen = false;
	m_lastUsedProfile = 0;
	m_currentProfile = 0;
}

bool CSettings::Load()
{
	CSpecialProtocol::SetProfilePath(GetProfileUserDataFolder());

	// Load settings file...
	CLog::Log(LOGNOTICE, "loading %s", GetSettingsFile().c_str());

	if(!LoadSettings(GetSettingsFile()))
	{
		CLog::Log(LOGERROR, "Unable to load %s, creating new %s with default values", GetSettingsFile().c_str(), GetSettingsFile().c_str());
		Save();
		return false;
	}

	LoadRSSFeeds();

	// Clear sources, then load xml file...
	m_fileSources.clear();
	m_musicSources.clear();
	m_pictureSources.clear();
	m_programSources.clear();
	m_videoSources.clear();

	CStdString strXMLFile = GetSourcesFile();

	CLog::Log(LOGNOTICE, "%s", strXMLFile.c_str());
	TiXmlDocument xmlDoc;
	TiXmlElement *pRootElement = NULL;

	if(xmlDoc.LoadFile(strXMLFile))
	{
		pRootElement = xmlDoc.RootElement();
		CStdString strValue;

		if(pRootElement)
			strValue = pRootElement->Value();

		if(strValue != "sources")
			CLog::Log(LOGERROR, "%s sources.xml file does not contain <sources>", __FUNCTION__);
	}
	else if(XFILE::CFile::Exists(strXMLFile))
		CLog::Log(LOGERROR, "%s Error loading %s: Line %d, %s", __FUNCTION__, strXMLFile.c_str(), xmlDoc.ErrorRow(), xmlDoc.ErrorDesc());

	if(pRootElement)
	{
		// Parse sources...
		GetSources(pRootElement, "programs", m_programSources);
		GetSources(pRootElement, "pictures", m_pictureSources);
		GetSources(pRootElement, "files", m_fileSources);
		GetSources(pRootElement, "music", m_musicSources);
		GetSources(pRootElement, "video", m_videoSources);
	}	

	return true;
}

bool CSettings::LoadSettings(const CStdString& strSettingsFile)
{
	// load the xml file
	TiXmlDocument xmlDoc;

	if(!xmlDoc.LoadFile(strSettingsFile))
	{
		g_LoadErrorStr.Format("%s, Line %d\n%s", strSettingsFile.c_str(), xmlDoc.ErrorRow(), xmlDoc.ErrorDesc());
		return false;
	}

	TiXmlElement *pRootElement = xmlDoc.RootElement();
	if(strcmpi(pRootElement->Value(), "settings") != 0)
	{
		g_LoadErrorStr.Format("%s\nDoesn't contain <settings>", strSettingsFile.c_str());
		return false;
	}

	// My Music settings
	TiXmlElement *pElement = pRootElement->FirstChildElement("mymusic");
	if (pElement)
	{
		XMLUtils::GetBoolean(pElement, "songthumbinvis", m_bMyMusicSongThumbInVis);
	}

	// My Videos settings
	pElement = pRootElement->FirstChildElement("myvideos");
	if (pElement)
	{
		// TODO
	}

	pElement = pRootElement->FirstChildElement("viewstates");
	if (pElement)
	{
		GetViewState(pElement, "musicnavartists", m_viewStateMusicNavArtists);
		GetViewState(pElement, "musicnavalbums", m_viewStateMusicNavAlbums);
		GetViewState(pElement, "musicnavsongs", m_viewStateMusicNavSongs);
		GetViewState(pElement, "musicshoutcast", m_viewStateMusicShoutcast);
		GetViewState(pElement, "musiclastfm", m_viewStateMusicLastFM);
		GetViewState(pElement, "videonavactors", m_viewStateVideoNavActors);
		GetViewState(pElement, "videonavyears", m_viewStateVideoNavYears);
		GetViewState(pElement, "videonavgenres", m_viewStateVideoNavGenres);
		GetViewState(pElement, "videonavtitles", m_viewStateVideoNavTitles);
		GetViewState(pElement, "videonavepisodes", m_viewStateVideoNavEpisodes, SORT_METHOD_EPISODE);
		GetViewState(pElement, "videonavseasons", m_viewStateVideoNavSeasons);
		GetViewState(pElement, "videonavtvshows", m_viewStateVideoNavTvShows);
		GetViewState(pElement, "videonavmusicvideos", m_viewStateVideoNavMusicVideos);

		GetViewState(pElement, "programs", m_viewStatePrograms, SORT_METHOD_LABEL, DEFAULT_VIEW_AUTO);
		GetViewState(pElement, "pictures", m_viewStatePictures, SORT_METHOD_LABEL, DEFAULT_VIEW_AUTO);
		GetViewState(pElement, "videofiles", m_viewStateVideoFiles, SORT_METHOD_LABEL, DEFAULT_VIEW_AUTO);
		GetViewState(pElement, "musicfiles", m_viewStateMusicFiles, SORT_METHOD_LABEL, DEFAULT_VIEW_AUTO);
	}

	// General settings
	pElement = pRootElement->FirstChildElement("general");
	if (pElement)
	{
		GetInteger(pElement, "systemtotaluptime", m_iSystemTimeTotalUp, 0, 0, INT_MAX);
	}

	pElement = pRootElement->FirstChildElement("defaultvideosettings");
	if (pElement)
	{
		GetInteger(pElement, "viewmode", m_currentVideoSettings.m_ViewMode, VIEW_MODE_NORMAL, VIEW_MODE_NORMAL, VIEW_MODE_CUSTOM);
		XMLUtils::GetFloat(pElement, "zoomamount", m_currentVideoSettings.m_CustomZoomAmount);
		XMLUtils::GetFloat(pElement, "pixelratio", m_currentVideoSettings.m_CustomPixelRatio);
	}

	// Audio settings
	pElement = pRootElement->FirstChildElement("audio");
	if (pElement)
	{
		GetInteger(pElement, "volumelevel", m_nVolumeLevel, VOLUME_MAXIMUM, VOLUME_MINIMUM, VOLUME_MAXIMUM);
		GetInteger(pElement, "dynamicrangecompression", m_dynamicRangeCompressionLevel, VOLUME_DRC_MINIMUM, VOLUME_DRC_MINIMUM, VOLUME_DRC_MAXIMUM);
		// TODO
	}

	g_guiSettings.LoadXML(pRootElement);	

	// Advanced settings
	g_advancedSettings.Load();

	return true;
}

void CSettings::Save() const
{
	if(g_application.IsStopping())
	{
		// Don't save settings when we're busy stopping the application
		// a lot of screens try to save settings on deinit and deinit is called
		// for every screen when the application is stopping.
		return;
	}
	if (!SaveSettings(GetSettingsFile()))
	{
		CLog::Log(LOGERROR, "Unable to save settings to %s", GetSettingsFile().c_str());
	}
}

bool CSettings::SaveSettings(const CStdString& strSettingsFile, CGUISettings *localSettings /* = NULL */) const
{
	TiXmlDocument xmlDoc;
	TiXmlElement xmlRootElement("settings");

	TiXmlNode *pRoot = xmlDoc.InsertEndChild(xmlRootElement);
	if(!pRoot) return false;

	// Write our tags one by one, just a big list for now (can be flashed up later)

	// General settings
	TiXmlElement generalNode("general");
	TiXmlNode *pNode = pRoot->InsertEndChild(generalNode);
	if(!pNode) return false;
	XMLUtils::SetInt(pNode, "systemtotaluptime", m_iSystemTimeTotalUp);

	// Audio settings
	TiXmlElement volumeNode("audio");
	pNode = pRoot->InsertEndChild(volumeNode);
	if (!pNode) return false;
	XMLUtils::SetInt(pNode, "volumelevel", m_nVolumeLevel);
	XMLUtils::SetInt(pNode, "dynamicrangecompression", m_dynamicRangeCompressionLevel);

	// My Music settings
	TiXmlElement mymusicNode("mymusic");
	pNode = pRoot->InsertEndChild(mymusicNode);
	if (pNode)
	{
		XMLUtils::SetBoolean(pNode, "songthumbinvis", m_bMyMusicSongThumbInVis);
	}

	// Default video settings
	TiXmlElement videoSettingsNode("defaultvideosettings");
	pNode = pRoot->InsertEndChild(videoSettingsNode);
	if (!pNode) return false;
	XMLUtils::SetInt(pNode, "viewmode", g_settings.m_currentVideoSettings.m_ViewMode);
	XMLUtils::SetFloat(pNode, "zoomamount", g_settings.m_currentVideoSettings.m_CustomZoomAmount);
	XMLUtils::SetFloat(pNode, "pixelratio", g_settings.m_currentVideoSettings.m_CustomPixelRatio);

	// View states
	TiXmlElement viewStateNode("viewstates");
	pNode = pRoot->InsertEndChild(viewStateNode);
	if (pNode)
	{
		SetViewState(pNode, "musicnavartists", m_viewStateMusicNavArtists);
		SetViewState(pNode, "musicnavalbums", m_viewStateMusicNavAlbums);
		SetViewState(pNode, "musicnavsongs", m_viewStateMusicNavSongs);
		SetViewState(pNode, "musicshoutcast", m_viewStateMusicShoutcast);
		SetViewState(pNode, "musiclastfm", m_viewStateMusicLastFM);
		SetViewState(pNode, "videonavactors", m_viewStateVideoNavActors);
		SetViewState(pNode, "videonavyears", m_viewStateVideoNavYears);
		SetViewState(pNode, "videonavgenres", m_viewStateVideoNavGenres);
		SetViewState(pNode, "videonavtitles", m_viewStateVideoNavTitles);
		SetViewState(pNode, "videonavepisodes", m_viewStateVideoNavEpisodes);
		SetViewState(pNode, "videonavseasons", m_viewStateVideoNavSeasons);
		SetViewState(pNode, "videonavtvshows", m_viewStateVideoNavTvShows);
		SetViewState(pNode, "videonavmusicvideos", m_viewStateVideoNavMusicVideos);

		SetViewState(pNode, "programs", m_viewStatePrograms);
		SetViewState(pNode, "pictures", m_viewStatePictures);
		SetViewState(pNode, "videofiles", m_viewStateVideoFiles);
		SetViewState(pNode, "musicfiles", m_viewStateMusicFiles);
	}

	if (localSettings) // local settings to save
		localSettings->SaveXML(pRoot);
	else // save the global settings
		g_guiSettings.SaveXML(pRoot);

	// For mastercode
	SaveProfiles(PROFILES_FILE);

	return xmlDoc.SaveFile(strSettingsFile);
}

bool CSettings::LoadProfile(unsigned int index)
{
	unsigned int oldProfile = m_currentProfile;
	m_currentProfile = index;
	
	CStdString strOldSkin = g_guiSettings.GetString("lookandfeel.skin");
	CStdString strOldFont = g_guiSettings.GetString("lookandfeel.font");
	CStdString strOldTheme = g_guiSettings.GetString("lookandfeel.skintheme");
	CStdString strOldColors = g_guiSettings.GetString("lookandfeel.skincolors");
	
	//int iOldRes = g_guiSettings.GetInt("videoscreen.resolution");
	if (Load())
	{
		CreateProfileFolders();
		// initialize our charset converter
		g_charsetConverter.reset();
		// Load the langinfo to have user charset <-> utf-8 conversion
		CStdString strLanguage = g_guiSettings.GetString("locale.language");
		strLanguage[0] = toupper(strLanguage[0]);
		CStdString strLangInfoPath;
		strLangInfoPath.Format("special://xbmc/language/%s/langinfo.xml", strLanguage.c_str());
		CLog::Log(LOGINFO, "load language info file:%s", strLangInfoPath.c_str());
		g_langInfo.Load(strLangInfoPath);
		// TODO: keyboardLayoutConfiguration not ported - xbmc4xbox: g_keyboardLayoutConfiguration.Load(...)
		CButtonTranslator::GetInstance().Load();
		g_localizeStrings.Load("special://xbmc/language/", strLanguage);
		g_infoManager.ResetCache();
		g_infoManager.ResetLibraryBools();
		// always reload the skin - we need it for the new language strings
		g_application.LoadSkin(g_guiSettings.GetString("lookandfeel.skin"));
		
		if (m_currentProfile != 0)
		{
			TiXmlDocument doc;
			if (doc.LoadFile(URIUtils::AddFileToFolder(GetUserDataFolder(),"guisettings.xml")))
				g_guiSettings.LoadMasterLock(doc.RootElement());
		}
		
		// TODO: fan / LED control not ported - xbmc4xbox starts CFanController and g_application.StartLEDControl() here
		// init windows
		CGUIMessage msg(GUI_MSG_NOTIFY_ALL,0,0,GUI_MSG_WINDOW_RESET);
		g_windowManager.SendMessage(msg);
		// TODO: database directory caches not ported - xbmc4xbox: CUtil::DeleteMusicDatabaseDirectoryCache(); CUtil::DeleteVideoDatabaseDirectoryCache();
		return true;
	}
	
	m_currentProfile = oldProfile;
	return false;
}

bool CSettings::DeleteProfile(unsigned int index)
{
	const CProfile *profile = GetProfile(index);
	
	if (!profile)
		return false;
	
	CGUIDialogYesNo* dlgYesNo = (CGUIDialogYesNo*)g_windowManager.GetWindow(WINDOW_DIALOG_YES_NO);
	
	if (dlgYesNo)
	{
		CStdString message;
		CStdString str = g_localizeStrings.Get(13201);
		message.Format(str.c_str(), profile->getName());
		dlgYesNo->SetHeading(13200);
		dlgYesNo->SetLine(0, message);
		dlgYesNo->SetLine(1, "");
		dlgYesNo->SetLine(2, "");
		dlgYesNo->DoModal();
		
		if (dlgYesNo->IsConfirmed())
		{
			// Delete profile
			CStdString strDirectory = profile->getDirectory();
			m_vecProfiles.erase(m_vecProfiles.begin()+index);
			
			if (index == m_currentProfile)
			{
				LoadProfile(0);
				Save();
			}
			
			CFileItem item(URIUtils::AddFileToFolder(GetUserDataFolder(), strDirectory));
			item.SetPath(URIUtils::AddFileToFolder(GetUserDataFolder(), strDirectory + "\\"));
			item.m_bIsFolder = true;
			item.Select(true);
			CGUIWindowFileManager::DeleteItem(&item);
		}
		else
			return false;
	}
	
	SaveProfiles(PROFILES_FILE);
	return true;
}

void CSettings::DeleteAllProfiles()
{
	m_vecProfiles.erase(g_settings.m_vecProfiles.begin()+1,g_settings.m_vecProfiles.end());
}

void CSettings::LoadProfiles(const CStdString& profilesFile)
{
	// Clear out our profiles
	m_vecProfiles.clear();
	TiXmlDocument profilesDoc;
	
	if (XFILE::CFile::Exists(profilesFile))
	{
		if (profilesDoc.LoadFile(profilesFile))
		{
			TiXmlElement *rootElement = profilesDoc.RootElement();
			
			if (rootElement && strcmpi(rootElement->Value(),"profiles") == 0)
			{
				XMLUtils::GetUInt(rootElement, "lastloaded", m_lastUsedProfile);
				XMLUtils::GetBoolean(rootElement, "useloginscreen", m_usingLoginScreen);
				TiXmlElement* pProfile = rootElement->FirstChildElement("profile");
				CStdString defaultDir("special://home/userdata");
				
				if (!XFILE::CDirectory::Exists(defaultDir))
					defaultDir = "special://xbmc/userdata";
				
				while (pProfile)
				{
					CProfile profile(defaultDir);
					profile.Load(pProfile);
					m_vecProfiles.push_back(profile);
					pProfile = pProfile->NextSiblingElement("profile");
				}
			}
			else
				CLog::Log(LOGERROR, "Error loading %s, no <profiles> node", profilesFile.c_str());
		}
		else
			CLog::Log(LOGERROR, "Error loading %s, Line %d\n%s", profilesFile.c_str(), profilesDoc.ErrorRow(), profilesDoc.ErrorDesc());
	}
	
	if (m_vecProfiles.empty())
	{
		// Add the master user
		CProfile profile("special://masterprofile/", "Master user");
		m_vecProfiles.push_back(profile);
	}
	
	// Check the validity of the previous profile index
	if (m_lastUsedProfile >= m_vecProfiles.size())
		m_lastUsedProfile = 0;
	
	m_currentProfile = m_lastUsedProfile;
	
	// The login screen runs as the master profile, so if we're using this, we need to ensure
	// we switch to the master profile
	if (m_usingLoginScreen)
		m_currentProfile = 0;
}

bool CSettings::SaveProfiles(const CStdString& profilesFile) const
{
	TiXmlDocument xmlDoc;
	TiXmlElement xmlRootElement("profiles");
	TiXmlNode *pRoot = xmlDoc.InsertEndChild(xmlRootElement);
	
	if (!pRoot) return false;
	
	XMLUtils::SetInt(pRoot,"lastloaded", m_currentProfile);
	XMLUtils::SetBoolean(pRoot,"useloginscreen",m_usingLoginScreen);
	
	for (unsigned int i = 0; i < m_vecProfiles.size(); ++i)
		m_vecProfiles[i].Save(pRoot);
	
	// Save the file
	return xmlDoc.SaveFile(profilesFile);
}

bool CSettings::UpdateShare(const CStdString &type, const CStdString oldName, const CMediaSource &share)
{
	VECSOURCES *pShares = GetSourcesFromType(type);

	if (!pShares) return false;

	// update our current share list
	CMediaSource* pShare=NULL;
	for (IVECSOURCES it = pShares->begin(); it != pShares->end(); it++)
	{
		if ((*it).strName == oldName)
		{
			(*it).strName = share.strName;
			(*it).strPath = share.strPath;
			(*it).vecPaths = share.vecPaths;
			pShare = &(*it);
			break;
		}
	}

	if (!pShare)
		return false;

	// Update our XML file as well
	return SaveSources();
}

bool CSettings::UpdateSource(const CStdString &strType, const CStdString strOldName, const CStdString &strUpdateElement, const CStdString &strUpdateText)
{
	VECSOURCES *pShares = GetSourcesFromType(strType);
	
	if (!pShares) return false;
	
	for (IVECSOURCES it = pShares->begin(); it != pShares->end(); it++)
	{
		if ((*it).strName == strOldName)
		{
			if ("name" == strUpdateElement)
				(*it).strName = strUpdateText;
			else if ("lockmode" == strUpdateElement)
				(*it).m_iLockMode = LockType(atoi(strUpdateText));
			else if ("lockcode" == strUpdateElement)
				(*it).m_strLockCode = strUpdateText;
			else if ("badpwdcount" == strUpdateElement)
				(*it).m_iBadPwdCount = atoi(strUpdateText);
			else if ("thumbnail" == strUpdateElement)
				(*it).m_strThumbnailImage = strUpdateText;
			else if ("path" == strUpdateElement)
			{
				(*it).vecPaths.clear();
				(*it).strPath = strUpdateText;
				(*it).vecPaths.push_back(strUpdateText);
			}
			else
				return false;
			return true;
		}
	}
	return false;
}

bool CSettings::AddShare(const CStdString &type, const CMediaSource &share)
{
	VECSOURCES *pShares = GetSourcesFromType(type);
	if (!pShares) return false;

	// Translate dir and add to our current shares
	CStdString strPath1 = share.strPath;
	strPath1.ToUpper();

	if(strPath1.IsEmpty())
	{
		CLog::Log(LOGERROR, "unable to add empty path");
		return false;
	}

	CMediaSource shareToAdd = share;

/* // TODO - No special shares yet
	if (strPath1.at(0) == '$')
	{
		shareToAdd.strPath = CUtil::TranslateSpecialSource(strPath1);
		
		if (!share.strPath.IsEmpty())
			CLog::Log(LOGDEBUG, "%s Translated (%s) to Path (%s)",__FUNCTION__ ,strPath1.c_str(),shareToAdd.strPath.c_str());
		else
		{
			CLog::Log(LOGDEBUG, "%s Skipping invalid special directory token: %s",__FUNCTION__,strPath1.c_str());
			return false;
		}
	}
*/
	pShares->push_back(shareToAdd);

	if (!share.m_ignore)
	{
		return SaveSources();
	}
	return true;
}

VECSOURCES *CSettings::GetSourcesFromType(const CStdString &type)
{
	if (type == "programs" || type == "myprograms")
		return &m_programSources;
	else if (type == "files")
		return &m_fileSources;
	else if (type == "music")
		return &m_musicSources;
	else if (type == "video")
		return &m_videoSources;
	else if (type == "pictures")
		return &m_pictureSources;

	return NULL;
}

bool CSettings::DeleteSource(const CStdString &strType, const CStdString strName, const CStdString strPath, bool virtualSource)
{
	VECSOURCES *pShares = GetSourcesFromType(strType);
	if (!pShares) return false;

	bool found(false);

	for (IVECSOURCES it = pShares->begin(); it != pShares->end(); it++)
	{
		if ((*it).strName == strName && (*it).strPath == strPath)
		{
			CLog::Log(LOGDEBUG,"found share, removing!");
			pShares->erase(it);
			found = true;
			break;
		}
	}

	if (virtualSource)
		return found;

	return SaveSources();
}

void CSettings::Clear()
{
	m_programSources.clear();
	m_pictureSources.clear();
	m_fileSources.clear();
	m_musicSources.clear();
	m_videoSources.clear();
	m_skinBools.clear();
	m_skinStrings.clear();
	m_vecProfiles.clear();
	m_mapRssUrls.clear();
}

CStdString CSettings::GetProfileUserDataFolder() const
{
	CStdString folder;
	
	if (m_currentProfile == 0)
		return GetUserDataFolder();
	
	URIUtils::AddFileToFolder(GetUserDataFolder(),GetCurrentProfile().getDirectory(),folder);
	
	return folder;
}

CStdString CSettings::GetUserDataItem(const CStdString& strFile) const
{
	CStdString folder;
	folder = "special://profile/"+strFile;

	// Check if item exists in the profile
	// (either for folder or for a file (depending on slashAtEnd of strFile)
	// otherwise return path to masterprofile
	if ( (URIUtils::HasSlashAtEnd(folder) && !XFILE::CDirectory::Exists(folder)) || !XFILE::CFile::Exists(folder))
		folder = "special://masterprofile/"+strFile;

	return folder;
}

CStdString CSettings::GetUserDataFolder() const
{
	return GetMasterProfile().getDirectory();
}

CStdString CSettings::GetDatabaseFolder() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Database", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Database", folder);
	
	return folder;
}

CStdString CSettings::GetThumbnailsFolder() const
{
	CStdString folder;

	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Thumbnails", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails", folder);

	return folder;
}

CStdString CSettings::GetMusicThumbFolder() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Thumbnails/Music", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails/Music", folder);
	
	return folder;
}

CStdString CSettings::GetVideoThumbFolder() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Thumbnails/Video", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails/Video", folder);
	
	return folder;
}

CStdString CSettings::GetPicturesThumbFolder() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Thumbnails/Pictures", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails/Pictures", folder);
	
	return folder;
}

CStdString CSettings::GetProgramsThumbFolder() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Thumbnails/Programs", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails/Programs", folder);
	
	return folder;
}

CStdString CSettings::GetProfilesThumbFolder() const
{
	CStdString folder;
	URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails/Profiles", folder);
	
	return folder;
}

CStdString CSettings::GetSourcesFile() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasSources())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(),"sources.xml",folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(),"sources.xml",folder);

	return folder;
}

CStdString CSettings::GetVideoFanartFolder() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Thumbnails/Video/Fanart", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails/Video/Fanart", folder);
	
	return folder;
}

CStdString CSettings::GetMusicFanartFolder() const
{
	CStdString folder;
	
	if (GetCurrentProfile().hasDatabases())
		URIUtils::AddFileToFolder(GetProfileUserDataFolder(), "Thumbnails/Music/Fanart", folder);
	else
		URIUtils::AddFileToFolder(GetUserDataFolder(), "Thumbnails/Music/Fanart", folder);
	
	return folder;
}

CStdString CSettings::GetSettingsFile() const
{
	CStdString settings;
	
	if (m_currentProfile == 0)
		settings = "special://masterprofile/guisettings.xml";
	else
		settings = "special://profile/guisettings.xml";
	
	return settings;
}

void CSettings::CreateProfileFolders()
{
	XFILE::CDirectory::Create(GetDatabaseFolder());
	
	// Thumbnails/
	XFILE::CDirectory::Create(GetThumbnailsFolder());
	XFILE::CDirectory::Create(GetMusicThumbFolder());
	XFILE::CDirectory::Create(GetVideoThumbFolder());
	XFILE::CDirectory::Create(GetVideoFanartFolder());
	XFILE::CDirectory::Create(GetMusicFanartFolder());
	XFILE::CDirectory::Create(GetProgramsThumbFolder());
	XFILE::CDirectory::Create(GetPicturesThumbFolder());
	CLog::Log(LOGINFO, "thumbnails folder: %s", GetThumbnailsFolder().c_str());
	
	for (unsigned int hex=0; hex < 16; hex++)
	{
		CStdString strHex;
		strHex.Format("%x",hex);
		XFILE::CDirectory::Create(URIUtils::AddFileToFolder(GetPicturesThumbFolder(), strHex));
		XFILE::CDirectory::Create(URIUtils::AddFileToFolder(GetVideoThumbFolder(), strHex));
		XFILE::CDirectory::Create(URIUtils::AddFileToFolder(GetMusicThumbFolder(), strHex));
		XFILE::CDirectory::Create(URIUtils::AddFileToFolder(GetProgramsThumbFolder(), strHex));
	}
	
	XFILE::CDirectory::Create("special://profile/visualisations");
}

static CProfile emptyProfile;

const CProfile &CSettings::GetMasterProfile() const
{
	if (GetNumProfiles())
		return m_vecProfiles[0];
	
	CLog::Log(LOGERROR, "%s - master profile requested while none exists", __FUNCTION__);
	
	return emptyProfile;
}

const CProfile &CSettings::GetCurrentProfile() const
{
	if (m_currentProfile < m_vecProfiles.size())
		return m_vecProfiles[m_currentProfile];
	
	CLog::Log(LOGERROR, "%s - last profile index (%u) is outside the valid range (%u)", __FUNCTION__, m_currentProfile, m_vecProfiles.size());
	
	return emptyProfile;
}

void CSettings::UpdateCurrentProfileDate()
{
	if (m_currentProfile < m_vecProfiles.size())
		m_vecProfiles[m_currentProfile].setDate();
}

const CProfile *CSettings::GetProfile(unsigned int index) const
{
	if (index < GetNumProfiles())
		return &m_vecProfiles[index];
	
	return NULL;
}

CProfile *CSettings::GetProfile(unsigned int index)
{
	if (index < GetNumProfiles())
		return &m_vecProfiles[index];
	
	return NULL;
}

int CSettings::GetProfileIndex(const CStdString &name) const
{
	for (unsigned int i = 0; i < m_vecProfiles.size(); i++)
		if (m_vecProfiles[i].getName().Equals(name))
			return i;
	
	return -1;
}

void CSettings::AddProfile(const CProfile &profile)
{
	m_vecProfiles.push_back(profile);
}

void CSettings::LoadMasterForLogin()
{
	// Save the previous user
	m_lastUsedProfile = m_currentProfile;
	
	if (m_currentProfile != 0)
		LoadProfile(0);
}

unsigned int CSettings::GetNumProfiles() const
{
	return m_vecProfiles.size();
}

void CSettings::LoadRSSFeeds()
{
	CStdString rssXML;
	rssXML = GetUserDataItem("RssFeeds.xml");
	TiXmlDocument rssDoc;

	if (!XFILE::CFile::Exists(rssXML))
	{
		// Set defaults, or assume no rss feeds??
		return;
	}

	if (!rssDoc.LoadFile(rssXML))
	{
		CLog::Log(LOGERROR, "Error loading %s, Line %d\n%s", rssXML.c_str(), rssDoc.ErrorRow(), rssDoc.ErrorDesc());
		return;
	}

	TiXmlElement *pRootElement = rssDoc.RootElement();
	if (!pRootElement || strcmpi(pRootElement->Value(),"rssfeeds") != 0)
	{
		CLog::Log(LOGERROR, "Error loading %s, no <rssfeeds> node", rssXML.c_str());
		return;
	}

	m_mapRssUrls.clear();
	TiXmlElement* pSet = pRootElement->FirstChildElement("set");

	while (pSet)
	{
		int iId;
		
		if (pSet->QueryIntAttribute("id", &iId) == TIXML_SUCCESS)
		{
			RssSet set;
			set.rtl = pSet->Attribute("rtl") && stricmp(pSet->Attribute("rtl"),"true")==0;
			TiXmlElement* pFeed = pSet->FirstChildElement("feed");
			
			while (pFeed)
			{
				int iInterval;
				
				if ( pFeed->QueryIntAttribute("updateinterval",&iInterval) != TIXML_SUCCESS)
				{
					iInterval=30; // default to 30 min
					CLog::Log(LOGDEBUG,"no interval set, default to 30!");
				}
				if (pFeed->FirstChild())
				{
					CStdString strUrl = pFeed->FirstChild()->Value();
					set.url.push_back(strUrl);
					set.interval.push_back(iInterval);
				}
				
				pFeed = pFeed->NextSiblingElement("feed");
			}
			m_mapRssUrls.insert(std::make_pair(iId,set));
		}
		else
			CLog::Log(LOGERROR,"found rss url set with no id in RssFeeds.xml, ignored");

		pSet = pSet->NextSiblingElement("set");
	}
}

int CSettings::TranslateSkinString(const CStdString &setting)
{
	CStdString settingName;
	settingName.Format("%s.%s", g_guiSettings.GetString("lookandfeel.skin").c_str(), setting);
	
	// Run through and see if we have this setting
	for (map<int, CSkinString>::const_iterator it = m_skinStrings.begin(); it != m_skinStrings.end(); it++)
	{
		if (settingName.Equals((*it).second.name))
			return (*it).first;
	}
	
	// Didn't find it - insert it
	CSkinString skinString;
	skinString.name = settingName;
	m_skinStrings.insert(pair<int, CSkinString>(m_skinStrings.size() + m_skinBools.size(), skinString));
	
	return m_skinStrings.size() + m_skinBools.size() - 1;
}

const CStdString &CSettings::GetSkinString(int setting) const
{
	map<int, CSkinString>::const_iterator it = m_skinStrings.find(setting);

	if (it != m_skinStrings.end())
		return (*it).second.value;

	return CStringUtils::EmptyString;
}

void CSettings::SetSkinString(int setting, const CStdString &label)
{
	map<int, CSkinString>::iterator it = m_skinStrings.find(setting);
	
	if (it != m_skinStrings.end())
	{
		(*it).second.value = label;
		return;
	}

	assert(false);
	CLog::Log(LOGFATAL, "%s : Unknown setting requested", __FUNCTION__);
}

void CSettings::ResetSkinSetting(const CStdString &setting)
{
	CStdString settingName;
	settingName.Format("%s.%s", g_guiSettings.GetString("lookandfeel.skin").c_str(), setting);
	
	// Run through and see if we have this setting as a string
	for (map<int, CSkinString>::iterator it = m_skinStrings.begin(); it != m_skinStrings.end(); it++)
	{
		if (settingName.Equals((*it).second.name))
		{
			(*it).second.value = "";
			return;
		}
	}
	
	// and now check for the skin bool
	for (map<int, CSkinBool>::iterator it = m_skinBools.begin(); it != m_skinBools.end(); it++)
	{
		if (settingName.Equals((*it).second.name))
		{
			(*it).second.value = false;
			return;
		}
	}
}

int CSettings::TranslateSkinBool(const CStdString &setting)
{
	CStdString settingName;
	settingName.Format("%s.%s", g_guiSettings.GetString("lookandfeel.skin").c_str(), setting);
	
	// Run through and see if we have this setting
	for (map<int, CSkinBool>::const_iterator it = m_skinBools.begin(); it != m_skinBools.end(); it++)
	{
		if (settingName.Equals((*it).second.name))
			return (*it).first;
	}
	
	// Didn't find it - insert it
	CSkinBool skinBool;
	skinBool.name = settingName;
	skinBool.value = false;
	m_skinBools.insert(pair<int, CSkinBool>(m_skinBools.size() + m_skinStrings.size(), skinBool));
	
	return m_skinBools.size() + m_skinStrings.size() - 1;
}

bool CSettings::GetSkinBool(int setting) const
{
	map<int, CSkinBool>::const_iterator it = m_skinBools.find(setting);
	
	if (it != m_skinBools.end())
		return (*it).second.value;

	// Default is to return false
	return false;
}

void CSettings::SetSkinBool(int setting, bool set)
{
	map<int, CSkinBool>::iterator it = m_skinBools.find(setting);
	
	if (it != m_skinBools.end())
	{
		(*it).second.value = set;
		return;
	}

	assert(false);
	CLog::Log(LOGFATAL,"%s : Unknown setting requested", __FUNCTION__);
}

void CSettings::ResetSkinSettings()
{
	CStdString currentSkin = g_guiSettings.GetString("lookandfeel.skin") + ".";

	// Clear all the settings and strings from this skin.
	map<int, CSkinBool>::iterator it = m_skinBools.begin();
	while (it != m_skinBools.end())
	{
		CStdString skinName = (*it).second.name;
		if (skinName.Left(currentSkin.size()) == currentSkin)
			(*it).second.value = false;

		it++;
	}
	
	map<int, CSkinString>::iterator it2 = m_skinStrings.begin();
	while (it2 != m_skinStrings.end())
	{
		CStdString skinName = (*it2).second.name;
		if (skinName.Left(currentSkin.size()) == currentSkin)
			(*it2).second.value = "";

		it2++;
	}
	g_infoManager.ResetCache();
}

void CSettings::GetSources(const TiXmlElement* pRootElement, const CStdString& strTagName, VECSOURCES& items)
{
	CLog::Log(LOGDEBUG, "Parsing <%s> tag", strTagName.c_str());

	items.clear();
	const TiXmlNode *pChild = pRootElement->FirstChild(strTagName.c_str());

	if(pChild)
	{
		pChild = pChild->FirstChild();
		while(pChild > 0)
		{
			CStdString strValue = pChild->Value();
			if(strValue == "source")
			{
				CMediaSource share;
				if(GetSource(strTagName, pChild, share))
				{
					items.push_back(share);
				}
				else
				{
					CLog::Log(LOGERROR, "Missing or invalid <name> and/or <path> in source");
				}
			}
			pChild = pChild->NextSibling();
		}
	}
	else
	{
		CLog::Log(LOGDEBUG, "  <%s> tag is missing or sources.xml is malformed", strTagName.c_str());
	}
}

bool CSettings::SetSources(TiXmlNode *root, const char *section, const VECSOURCES &shares) //TODO: Thumbnails
{
	TiXmlElement sectionElement(section);
	TiXmlNode *sectionNode = root->InsertEndChild(sectionElement);
	
	if (sectionNode)
	{
		XMLUtils::SetPath(sectionNode, "default", /*defaultPath*/"todo"); // TODO
		for (unsigned int i = 0; i < shares.size(); i++)
		{
			const CMediaSource &share = shares[i];
			
			if (share.m_ignore)
				continue;
			
			TiXmlElement source("source");

			XMLUtils::SetString(&source, "name", share.strName);

			for (unsigned int i = 0; i < share.vecPaths.size(); i++)
				XMLUtils::SetPath(&source, "path", share.vecPaths[i]);

			if (share.m_iHasLock)
			{
				XMLUtils::SetInt(&source, "lockmode", share.m_iLockMode);
				XMLUtils::SetString(&source, "lockcode", share.m_strLockCode);
				XMLUtils::SetInt(&source, "badpwdcount", share.m_iBadPwdCount);
			}

			if (!share.m_strThumbnailImage.IsEmpty())
				XMLUtils::SetPath(&source, "thumbnail", share.m_strThumbnailImage);

			sectionNode->InsertEndChild(source);
		}
	}
	return true;
}

bool CSettings::SaveSources()
{
	TiXmlDocument doc;
	TiXmlElement xmlRootElement("sources");
	TiXmlNode *pRoot = doc.InsertEndChild(xmlRootElement);

	if(!pRoot) return false;

	// Ok, now run through and save each sources section
	SetSources(pRoot, "programs", m_programSources);
	SetSources(pRoot, "video", m_videoSources);
	SetSources(pRoot, "music", m_musicSources);
	SetSources(pRoot, "pictures", m_pictureSources);
	SetSources(pRoot, "files", m_fileSources);

	return doc.SaveFile(GetSourcesFile());
}

bool CSettings::GetSource(const CStdString &category, const TiXmlNode *source, CMediaSource &share)
{
	CLog::Log(LOGDEBUG,"    ---- SOURCE START ----");

	const TiXmlNode *pNodeName = source->FirstChild("name");
	CStdString strName;
	
	if (pNodeName && pNodeName->FirstChild())
	{
		strName = pNodeName->FirstChild()->Value();
		CLog::Log(LOGDEBUG,"    Found name: %s", strName.c_str());
	}
	
	// Get multiple paths
	vector<CStdString> vecPaths;
	const TiXmlElement *pPathName = source->FirstChildElement("path");
	
	while (pPathName)
	{
		if (pPathName->FirstChild())
		{
			int pathVersion = 0;
			pPathName->Attribute("pathversion", &pathVersion);
			CStdString strPath = pPathName->FirstChild()->Value();
//			strPath = CSpecialProtocol::ReplaceOldPath(strPath, pathVersion); // TODO - No special paths yet
			
			// Make sure there are no virtualpaths or stack paths defined in xboxmediacenter.xml
			CLog::Log(LOGDEBUG,"    Found path: %s", strPath.c_str());
			
			if (/*!URIUtils::IsStack(strPath)*/1) // TODO
			{
				// Translate special tags
				if (!strPath.IsEmpty() && strPath.at(0) == '$')
				{
					CStdString strPathOld(strPath);
					strPath = strPath;//CUtil::TranslateSpecialSource(strPath); // TODO - No special paths yet
					
					if (!strPath.IsEmpty())
					{
						CLog::Log(LOGDEBUG,"    -> Translated to path: %s", strPath.c_str());
					}
					else
					{
						CLog::Log(LOGERROR,"    -> Skipping invalid token: %s", strPathOld.c_str());
						pPathName = pPathName->NextSiblingElement("path");
						continue;
					}
				}
				URIUtils::AddSlashAtEnd(strPath);
				vecPaths.push_back(strPath);
			}
			else
				CLog::Log(LOGERROR,"    Invalid path type (%s) in source", strPath.c_str());
		}
		pPathName = pPathName->NextSiblingElement("path");
	}

	const TiXmlNode *pLockMode = source->FirstChild("lockmode");
	const TiXmlNode *pLockCode = source->FirstChild("lockcode");
	const TiXmlNode *pBadPwdCount = source->FirstChild("badpwdcount");
	const TiXmlNode *pThumbnailNode = source->FirstChild("thumbnail");

	if (!strName.IsEmpty() && vecPaths.size() > 0)
	{
		vector<CStdString> verifiedPaths;
		
		// Disallowed for files, or theres only a single path in the vector
		if ((category.Equals("files")) || (vecPaths.size() == 1))
			verifiedPaths.push_back(vecPaths[0]);
		// Multiple paths?
		else
		{
			// Validate the paths
			for (int j = 0; j < (int)vecPaths.size(); ++j)
			{
				CURL url(vecPaths[j]);
				CStdString protocol = url.GetProtocol();
				bool bIsInvalid = false;

				// For my programs
				if (category.Equals("programs") || category.Equals("myprograms"))
				{
					// Only allow HD and plugins
					if (url.IsLocal() || protocol.Equals("plugin"))
						verifiedPaths.push_back(vecPaths[j]);
					else
					bIsInvalid = true;
				}
				// For others allow everything (if the user does something silly, we can't stop them)
				else
					verifiedPaths.push_back(vecPaths[j]);

				// Error message
				if (bIsInvalid)
					CLog::Log(LOGERROR,"    Invalid path type (%s) for multipath source", vecPaths[j].c_str());
			}

			// No valid paths? skip to next source
			if (verifiedPaths.size() == 0)
			{
				CLog::Log(LOGERROR,"    Missing or invalid <name> and/or <path> in source");
				return false;
			}
		}

		share.FromNameAndPaths(category, strName, verifiedPaths);

		share.m_iBadPwdCount = 0;
		
		if (pLockMode)
		{
			share.m_iLockMode = LockType(atoi(pLockMode->FirstChild()->Value()));
			share.m_iHasLock = 2;
		}

		if (pLockCode)
		{
			if (pLockCode->FirstChild())
				share.m_strLockCode = pLockCode->FirstChild()->Value();
		}

		if (pBadPwdCount)
		{
			if (pBadPwdCount->FirstChild())
				share.m_iBadPwdCount = atoi( pBadPwdCount->FirstChild()->Value() );
		}

		if (pThumbnailNode)
		{
			if (pThumbnailNode->FirstChild())
				share.m_strThumbnailImage = pThumbnailNode->FirstChild()->Value();
		}

		return true;
	}
	return false;
}

void CSettings::GetInteger(const TiXmlElement* pRootElement, const CStdString& strTagName, int& iValue, const int iDefault, const int iMin, const int iMax)
{
	const TiXmlNode *pChild = pRootElement->FirstChild(strTagName.c_str());
	if(pChild)
	{
		iValue = atoi( pChild->FirstChild()->Value() );
		if((iValue < iMin) || (iValue > iMax)) iValue = iDefault;
	}
	else
		iValue = iDefault;

	CLog::Log(LOGDEBUG, "  %s: %d", strTagName.c_str(), iValue);
}

void CSettings::GetViewState(const TiXmlElement* pRootElement, const CStdString& strTagName, CViewState &viewState, SORT_METHOD defaultSort, int defaultView)
{
	const TiXmlElement* pNode = pRootElement->FirstChildElement(strTagName);
	if (!pNode)
	{
		viewState.m_sortMethod = defaultSort;
		viewState.m_viewMode = defaultView;
		return;
	}
	GetInteger(pNode, "viewmode", viewState.m_viewMode, defaultView, DEFAULT_VIEW_LIST, DEFAULT_VIEW_MAX);

	int sortMethod;
	GetInteger(pNode, "sortmethod", sortMethod, defaultSort, SORT_METHOD_NONE, SORT_METHOD_MAX);
	viewState.m_sortMethod = (SORT_METHOD)sortMethod;

	int sortOrder;
	GetInteger(pNode, "sortorder", sortOrder, SORT_ORDER_ASC, SORT_ORDER_NONE, SORT_ORDER_DESC);
	viewState.m_sortOrder = (SORT_ORDER)sortOrder;
}

void CSettings::SetViewState(TiXmlNode* pRootNode, const CStdString& strTagName, const CViewState &viewState) const
{
	TiXmlElement newElement(strTagName);
	TiXmlNode *pNewNode = pRootNode->InsertEndChild(newElement);
	if (pNewNode)
	{
		XMLUtils::SetInt(pNewNode, "viewmode", viewState.m_viewMode);
		XMLUtils::SetInt(pNewNode, "sortmethod", (int)viewState.m_sortMethod);
		XMLUtils::SetInt(pNewNode, "sortorder", (int)viewState.m_sortOrder);
	}
}