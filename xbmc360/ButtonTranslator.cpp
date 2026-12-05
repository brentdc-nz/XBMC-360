#include "ButtonTranslator.h"
#include "utils\Log.h"
#include "utils\StringUtils.h"
#include "utils\Util.h"
#include "interfaces\Builtins.h"

using namespace std;

typedef struct
{
	const char* name;
	int action;
} ActionMapping;

// Remember the fixed length names (hence max 31 char)!
static const ActionMapping actions[] = 
		{{"left"             , ACTION_MOVE_LEFT},
		{"right"             , ACTION_MOVE_RIGHT},
		{"up"                , ACTION_MOVE_UP},
        {"down"              , ACTION_MOVE_DOWN},
        {"select"            , ACTION_SELECT_ITEM},
        {"highlight"         , ACTION_HIGHLIGHT_ITEM},
        {"parentdir"         , ACTION_NAV_BACK}, // Backward compatibility
        {"back"              , ACTION_NAV_BACK},
        {"previousmenu"      , ACTION_PREVIOUS_MENU},
        {"pause"             , ACTION_PAUSE},
        {"stop"              , ACTION_STOP},
        {"skipnext"          , ACTION_NEXT_ITEM},
        {"skipprevious"      , ACTION_PREV_ITEM},
        {"fastforward"       , ACTION_PLAYER_FORWARD},
        {"rewind"            , ACTION_PLAYER_REWIND},
        {"queue"             , ACTION_QUEUE_ITEM},
        {"fullscreen"        , ACTION_SHOW_GUI},
        {"nextpicture"       , ACTION_NEXT_PICTURE},
        {"previouspicture"   , ACTION_PREV_PICTURE},
        {"playlist"          , ACTION_SHOW_PLAYLIST},
        {"queue"             , ACTION_QUEUE_ITEM},
        {"zoomnormal"        , ACTION_ZOOM_LEVEL_NORMAL},
        {"stepforward"       , ACTION_STEP_FORWARD},
        {"stepback"          , ACTION_STEP_BACK},
        {"bigstepforward"    , ACTION_BIG_STEP_FORWARD},
        {"bigstepback"       , ACTION_BIG_STEP_BACK},
        {"info"              , ACTION_SHOW_INFO},
        {"codecinfo"         , ACTION_SHOW_CODEC},
        {"nextcalibration"   , ACTION_CALIBRATE_SWAP_ARROWS},
        {"resetcalibration"  , ACTION_CALIBRATE_RESET},
        {"analogmove"        , ACTION_ANALOG_MOVE},
        {"nextresolution"    , ACTION_CHANGE_RESOLUTION},
        {"close"             , ACTION_NAV_BACK}, // Backwards compatibility
        {"contextmenu"       , ACTION_CONTEXT_MENU},
        {"volumeup"          , ACTION_VOLUME_UP},
        {"volumedown"        , ACTION_VOLUME_DOWN},
        {"mute"              , ACTION_MUTE},
        {"scrollup"          , ACTION_SCROLL_UP},
        {"scrolldown"        , ACTION_SCROLL_DOWN},
        {"analogseekforward" , ACTION_ANALOG_SEEK_FORWARD},
        {"analogseekback"    , ACTION_ANALOG_SEEK_BACK},
        {"showpreset"        , ACTION_VIS_PRESET_SHOW},
        {"presetlist"        , ACTION_VIS_PRESET_LIST},
        {"nextpreset"        , ACTION_VIS_PRESET_NEXT},
        {"previouspreset"    , ACTION_VIS_PRESET_PREV},
        {"lockpreset"        , ACTION_VIS_PRESET_LOCK},
        {"randompreset"      , ACTION_VIS_PRESET_RANDOM},
        {"increasevisrating" , ACTION_VIS_RATE_PRESET_PLUS},
        {"decreasevisrating" , ACTION_VIS_RATE_PRESET_MINUS},
        {"subtitledelayminus", ACTION_SUBTITLE_DELAY_MIN},
        {"subtitledelay"     , ACTION_SUBTITLE_DELAY},
        {"subtitledelayplus" , ACTION_SUBTITLE_DELAY_PLUS},
        {"audiodelayminus"   , ACTION_AUDIO_DELAY_MIN},
        {"audiodelay"        , ACTION_AUDIO_DELAY},
        {"audiodelayplus"    , ACTION_AUDIO_DELAY_PLUS},
        {"delete"            , ACTION_DELETE_ITEM},
        {"screenshot"        , ACTION_TAKE_SCREENSHOT},
        {"backspace"         , ACTION_BACKSPACE},
        {"analogfastforward" , ACTION_ANALOG_FORWARD},
        {"analogrewind"      , ACTION_ANALOG_REWIND},
        {"shift"             , ACTION_SHIFT},
        {"symbols"           , ACTION_SYMBOLS},
        {"cursorleft"        , ACTION_CURSOR_LEFT},
        {"cursorright"       , ACTION_CURSOR_RIGHT},
        {"enter"             , ACTION_ENTER},
        {"osd"               , ACTION_SHOW_OSD},
        {"smallstepback"     , ACTION_SMALL_STEP_BACK},
        {"aspectratio"       , ACTION_ASPECT_RATIO},
        {"showvideomenu"     , ACTION_SHOW_VIDEOMENU},
        {"zoomin"            , ACTION_ZOOM_IN},
        {"zoomout"           , ACTION_ZOOM_OUT},
        {"rotate"            , ACTION_ROTATE_PICTURE},
        {"increasepar"       , ACTION_INCREASE_PAR},
        {"decreasepar"       , ACTION_DECREASE_PAR},
        {"nextscene"         , ACTION_NEXT_SCENE},
        {"previousscene"     , ACTION_PREV_SCENE},
};

static const ActionMapping windows[] =
       {{"home"                     , WINDOW_HOME},
        {"programs"                 , WINDOW_PROGRAMS},
        {"pictures"                 , WINDOW_PICTURES},
        {"filemanager"              , WINDOW_FILES},
        {"files"                    , WINDOW_FILES},
        {"settings"                 , WINDOW_SETTINGS_MENU},
        {"music"                    , WINDOW_MUSIC},
        {"video"                    , WINDOW_VIDEOS},
        {"videos"                   , WINDOW_VIDEOS},
        {"systeminfo"               , WINDOW_SYSTEM_INFORMATION},
        {"screencalibration"        , WINDOW_SCREEN_CALIBRATION},
        {"guicalibration"           , WINDOW_SCREEN_CALIBRATION},
        {"picturessettings"         , WINDOW_SETTINGS_MYPICTURES},
        {"programssettings"         , WINDOW_SETTINGS_MYPROGRAMS},
        {"weathersettings"          , WINDOW_SETTINGS_MYWEATHER},
        {"musicsettings"            , WINDOW_SETTINGS_MYMUSIC},
        {"systemsettings"           , WINDOW_SETTINGS_SYSTEM},
        {"videossettings"           , WINDOW_SETTINGS_MYVIDEOS},
        {"networksettings"          , WINDOW_SETTINGS_NETWORK},
        {"appearancesettings"       , WINDOW_SETTINGS_APPEARANCE},
        {"scripts"                  , WINDOW_SCRIPTS},
        {"videofiles"               , WINDOW_VIDEO_FILES},
        {"videolibrary"             , WINDOW_VIDEO_NAV},
        {"videoplaylist"            , WINDOW_VIDEO_PLAYLIST},
        {"loginscreen"              , WINDOW_LOGIN_SCREEN},
        {"profiles"                 , WINDOW_SETTINGS_PROFILES},
        {"yesnodialog"              , WINDOW_DIALOG_YES_NO},
        {"progressdialog"           , WINDOW_DIALOG_PROGRESS},
        {"virtualkeyboard"          , WINDOW_DIALOG_KEYBOARD},
        {"volumebar"                , WINDOW_DIALOG_VOLUME_BAR},
        {"submenu"                  , WINDOW_DIALOG_SUB_MENU},
        {"contextmenu"              , WINDOW_DIALOG_CONTEXT_MENU},
        {"numericinput"             , WINDOW_DIALOG_NUMERIC},
        {"gamepadinput"             , WINDOW_DIALOG_GAMEPAD},
        {"shutdownmenu"             , WINDOW_DIALOG_BUTTON_MENU},
        {"musicscan"                , WINDOW_DIALOG_MUSIC_SCAN},
        {"mutebug"                  , WINDOW_DIALOG_MUTE_BUG},
        {"playercontrols"           , WINDOW_DIALOG_PLAYER_CONTROLS},
        {"seekbar"                  , WINDOW_DIALOG_SEEK_BAR},
        {"musicosd"                 , WINDOW_DIALOG_MUSIC_OSD},
        {"pluginsettings"           , WINDOW_DIALOG_PLUGIN_SETTINGS},
        {"visualisationsettings"    , WINDOW_DIALOG_VIS_SETTINGS},
        {"visualisationpresetlist"  , WINDOW_DIALOG_VIS_PRESET_LIST},
        {"osdvideosettings"         , WINDOW_DIALOG_VIDEO_OSD_SETTINGS},
        {"osdaudiosettings"         , WINDOW_DIALOG_AUDIO_OSD_SETTINGS},
        {"videobookmarks"           , WINDOW_DIALOG_VIDEO_BOOKMARKS},
        {"filebrowser"              , WINDOW_DIALOG_FILE_BROWSER},
        {"networksetup"             , WINDOW_DIALOG_NETWORK_SETUP},
        {"mediasource"              , WINDOW_DIALOG_MEDIA_SOURCE},
        {"profilesettings"          , WINDOW_DIALOG_PROFILE_SETTINGS},
        {"locksettings"             , WINDOW_DIALOG_LOCK_SETTINGS},
        {"contentsettings"          , WINDOW_DIALOG_CONTENT_SETTINGS},
        {"favourites"               , WINDOW_DIALOG_FAVOURITES},
        {"songinformation"          , WINDOW_DIALOG_SONG_INFO},
        {"smartplaylisteditor"      , WINDOW_DIALOG_SMART_PLAYLIST_EDITOR},
        {"smartplaylistrule"        , WINDOW_DIALOG_SMART_PLAYLIST_RULE},
        {"busydialog"               , WINDOW_DIALOG_BUSY},
        {"pictureinfo"              , WINDOW_DIALOG_PICTURE_INFO},
        {"fullscreeninfo"           , WINDOW_DIALOG_FULLSCREEN_INFO},
        {"sliderdialog"             , WINDOW_DIALOG_SLIDER},
        {"musicplaylist"            , WINDOW_MUSIC_PLAYLIST},
        {"musicfiles"               , WINDOW_MUSIC_FILES},
        {"musiclibrary"             , WINDOW_MUSIC_NAV},
        {"musicplaylisteditor"      , WINDOW_MUSIC_PLAYLIST_EDITOR},
        {"selectdialog"             , WINDOW_DIALOG_SELECT},
        {"musicinformation"         , WINDOW_MUSIC_INFO},
        {"okdialog"                 , WINDOW_DIALOG_OK},
        {"movieinformation"         , WINDOW_VIDEO_INFO},
        {"textviewer"               , WINDOW_DIALOG_TEXT_VIEWER},
        {"fullscreenvideo"          , WINDOW_FULLSCREEN_VIDEO},
        {"visualisation"            , WINDOW_VISUALISATION},
        {"slideshow"                , WINDOW_SLIDESHOW},
        {"filestackingdialog"       , WINDOW_DIALOG_FILESTACKING},
        {"weather"                  , WINDOW_WEATHER},
        {"screensaver"              , WINDOW_SCREENSAVER},
        {"videoosd"                 , WINDOW_OSD},
        {"videomenu"                , WINDOW_VIDEO_MENU},
        {"videotimeseek"            , WINDOW_VIDEO_TIME_SEEK},
        {"musicoverlay"             , WINDOW_MUSIC_OVERLAY},
        {"videooverlay"             , WINDOW_VIDEO_OVERLAY},
        {"startwindow"              , WINDOW_START},
        {"startup"                  , WINDOW_STARTUP_ANIM}
};

CButtonTranslator& CButtonTranslator::GetInstance()
{
	static CButtonTranslator sInstance;
	return sInstance;
}

extern CStdString g_LoadErrorStr;

CButtonTranslator::CButtonTranslator()
{
}

CButtonTranslator::~CButtonTranslator()
{
}

bool CButtonTranslator::Load()
{
	// load our xml file, and fill up our mapping tables
	TiXmlDocument xmlDoc;

	CStdString strPath = "D:\\system\\keymap.xml";

	CLog::Log(LOGINFO, "Loading %s", strPath);

	// Load the config file
	if (!xmlDoc.LoadFile(strPath))
	{
		g_LoadErrorStr.Format("D:\\system\\keymap.xml, Line %d\n%s", xmlDoc.ErrorRow(), xmlDoc.ErrorDesc());
		return false;
	}

	TiXmlElement* pRoot = xmlDoc.RootElement();
	CStdString strValue = pRoot->Value();
	
	if (strValue != "keymap")
	{
		CLog::Log(LOGERROR, "%s Doesn't contain <keymap>", strPath);
		return false;
	}
	
	// Run through our window groups
	TiXmlNode* pWindow = pRoot->FirstChild();
	
	while (pWindow)
	{
		if (pWindow->Type() == TiXmlNode::ELEMENT)
		{
			int windowID = WINDOW_INVALID;
			const char *szWindow = pWindow->Value();
			
			if (szWindow)
			{
				if (strcmpi(szWindow, "global") == 0)
					windowID = -1;
				else
					windowID = TranslateWindow(szWindow);
			}
			MapWindowActions(pWindow, windowID);
		}
		pWindow = pWindow->NextSibling();
	}
	return true;
}

void CButtonTranslator::MapWindowActions(TiXmlNode *pWindow, WORD wWindowID)
{
	if (!pWindow || wWindowID == WINDOW_INVALID)
		return;
	
	buttonMap map;
	
	TiXmlNode* pDevice;
	if ((pDevice = pWindow->FirstChild("gamepad")) != NULL)
	{
		// Map gamepad actions
		TiXmlElement *pButton = pDevice->FirstChildElement();
		while (pButton)
		{
			WORD wButtonCode = TranslateGamepadString(pButton->Value());
			
			if (pButton->FirstChild()) 
				MapAction(wButtonCode, pButton->FirstChild()->Value(), map);

			pButton = pButton->NextSiblingElement();
		}
	}
	
	// Add our map to our table
	if (map.size() > 0)
		translatorMap.insert(pair<WORD, buttonMap>( wWindowID, map));
}

WORD CButtonTranslator::TranslateGamepadString(const char *szButton)
{
	if (!szButton) return 0;
	WORD wButtonCode = 0;
	CStdString strButton = szButton;
	strButton.ToLower();

	if (strButton.Equals("a")) wButtonCode = KEY_BUTTON_A;
	else if (strButton.Equals("b")) wButtonCode = KEY_BUTTON_B;
	else if (strButton.Equals("x")) wButtonCode = KEY_BUTTON_X;
	else if (strButton.Equals("y")) wButtonCode = KEY_BUTTON_Y;
	else if (strButton.Equals("rightshoulder")) wButtonCode = KEY_BUTTON_RIGHT_SHOULDER;//KEY_BUTTON_WHITE;
	else if (strButton.Equals("leftshoulder")) wButtonCode = KEY_BUTTON_LEFT_SHOULDER;//KEY_BUTTON_BLACK;
	else if (strButton.Equals("start")) wButtonCode = KEY_BUTTON_START;
	else if (strButton.Equals("back")) wButtonCode = KEY_BUTTON_BACK;
	else if (strButton.Equals("leftthumbbutton")) wButtonCode = KEY_BUTTON_LEFT_THUMB_BUTTON;
	else if (strButton.Equals("rightthumbbutton")) wButtonCode = KEY_BUTTON_RIGHT_THUMB_BUTTON;
	else if (strButton.Equals("leftthumbstick")) wButtonCode = KEY_BUTTON_LEFT_THUMB_STICK;
	else if (strButton.Equals("leftthumbstickup")) wButtonCode = KEY_BUTTON_LEFT_THUMB_STICK_UP;
	else if (strButton.Equals("leftthumbstickdown")) wButtonCode = KEY_BUTTON_LEFT_THUMB_STICK_DOWN;
	else if (strButton.Equals("leftthumbstickleft")) wButtonCode = KEY_BUTTON_LEFT_THUMB_STICK_LEFT;
	else if (strButton.Equals("leftthumbstickright")) wButtonCode = KEY_BUTTON_LEFT_THUMB_STICK_RIGHT;
	else if (strButton.Equals("rightthumbstick")) wButtonCode = KEY_BUTTON_RIGHT_THUMB_STICK;
	else if (strButton.Equals("rightthumbstickup")) wButtonCode = KEY_BUTTON_RIGHT_THUMB_STICK_UP;
	else if (strButton.Equals("rightthumbstickdown")) wButtonCode = KEY_BUTTON_RIGHT_THUMB_STICK_DOWN;
	else if (strButton.Equals("rightthumbstickleft")) wButtonCode = KEY_BUTTON_RIGHT_THUMB_STICK_LEFT;
	else if (strButton.Equals("rightthumbstickright")) wButtonCode = KEY_BUTTON_RIGHT_THUMB_STICK_RIGHT;
	else if (strButton.Equals("lefttrigger")) wButtonCode = KEY_BUTTON_LEFT_TRIGGER;
	else if (strButton.Equals("righttrigger")) wButtonCode = KEY_BUTTON_RIGHT_TRIGGER;
	else if (strButton.Equals("leftanalogtrigger")) wButtonCode = KEY_BUTTON_LEFT_ANALOG_TRIGGER;
	else if (strButton.Equals("rightanalogtrigger")) wButtonCode = KEY_BUTTON_RIGHT_ANALOG_TRIGGER;
	else if (strButton.Equals("dpadleft")) wButtonCode = KEY_BUTTON_DPAD_LEFT;
	else if (strButton.Equals("dpadright")) wButtonCode = KEY_BUTTON_DPAD_RIGHT;
	else if (strButton.Equals("dpadup")) wButtonCode = KEY_BUTTON_DPAD_UP;
	else if (strButton.Equals("dpaddown")) wButtonCode = KEY_BUTTON_DPAD_DOWN;
	else CLog::Log(LOGERROR, "Gamepad Translator: Can't find button %s", strButton.c_str());
	
	return wButtonCode;
}

bool CButtonTranslator::TranslateActionString(const char *szAction, int &action)
{
	action = ACTION_NONE;
	CStdString strAction = szAction;
	strAction.ToLower();
	
	if (CBuiltins::HasCommand(strAction)) action = ACTION_BUILT_IN_FUNCTION;

	if (strAction.Equals("noop"))
		return true;
  
	for (unsigned int index=0;index < sizeof(actions)/sizeof(actions[0]);++index)
	{
		if (strAction.Equals(actions[index].name))
		{
			action = actions[index].action;
			break;
		}
	}

	if (action == ACTION_NONE)
	{
		CLog::Log(LOGERROR, "Keymapping error: no such action '%s' defined", strAction.c_str());
		return false;
	}

	return true;
}

void CButtonTranslator::MapAction(WORD wButtonCode, const char *szAction, buttonMap &map)
{
	int iAction = ACTION_NONE;
	if (!TranslateActionString(szAction, iAction) || !wButtonCode)
		return; // No valid action, or an invalid buttoncode

	// Have a valid action, and a valid button - map it.
	// check to see if we've already got this (button,action) pair defined

	buttonMap::iterator it = map.find(wButtonCode);
	if (it == map.end() || (*it).second.iID != iAction)
	{
		//char szTmp[128];
		//sprintf(szTmp,"  action:%i button:%i\n", wAction,wButtonCode);
		//OutputDebugString(szTmp);
		CButtonAction button;
		button.iID = iAction;
		button.strID = szAction;
		map.insert(pair<WORD, CButtonAction>(wButtonCode, button));
	}
}

WORD CButtonTranslator::GetActionCode(WORD wWindow, const CKey &key, CStdString &strAction)
{
	WORD wKey = (WORD)key.GetButtonCode();
	map<WORD, buttonMap>::iterator it = translatorMap.find(wWindow);
	
	if (it == translatorMap.end())
		return 0;
	
	buttonMap::iterator it2 = (*it).second.find(wKey);
	WORD wAction = 0;
	
	while (it2 != (*it).second.end())
	{
		wAction = (*it2).second.iID;
		strAction = (*it2).second.strID;
		it2 = (*it).second.end();
	}
	
	return wAction;
}

CAction CButtonTranslator::GetAction(int window, const CKey &key)
{
	CStdString strAction;
	
	// Try to get the action from the current window
	WORD wAction = GetActionCode(window, key, strAction);

	// If it's invalid, try to get it from the global map
	if (wAction == 0)
		wAction = GetActionCode( -1, key, strAction);
	
	// Now fill our action structure
//	action.SetID((int)wAction);
//	action.SetActionString(strAction);

	CAction action((int)wAction, strAction, key);
	return action;
}

int CButtonTranslator::TranslateWindow(const CStdString &window)
{
	CStdString strWindow(window);

	if (strWindow.IsEmpty()) return WINDOW_INVALID;
		strWindow.ToLower();

	// Eliminate .xml
	if (strWindow.Mid(strWindow.GetLength() - 4) == ".xml" )
		strWindow = strWindow.Mid(0, strWindow.GetLength() - 4);

	// window12345, for custom window to be keymapped
	if (strWindow.length() > 6 && strWindow.Left(6).Equals("window"))
		strWindow = strWindow.Mid(6);

	if (strWindow.Left(2) == "my")  // drop "my" prefix
		strWindow = strWindow.Mid(2);

	if (CStringUtils::IsNaturalNumber(strWindow))
	{
		// Allow a full window id or a delta id
		int iWindow = atoi(strWindow.c_str());
		
		if (iWindow > WINDOW_INVALID)
			return iWindow;
		
		return WINDOW_HOME + iWindow;
	}

	// Run through the window structure
	for (unsigned int index = 0; index < sizeof(windows) / sizeof(windows[0]); ++index)
	{
		if (strWindow.Equals(windows[index].name))
			return windows[index].action;
	}

	CLog::Log(LOGERROR, "Window Translator: Can't find window %s", strWindow.c_str());
	return WINDOW_INVALID;
}

void CButtonTranslator::Clear()
{
	translatorMap.clear();
}