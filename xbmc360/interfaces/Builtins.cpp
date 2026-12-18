#include "Application.h"
#include "ApplicationMessenger.h"
#include "Builtins.h"
#include "FileItem.h"
#include "Settings.h"
#include "GUIPassword.h"
#include "PlayListPlayer.h"
#include "guilib\GUIWindowVideoBase.h"
#include "guilib\GUIUserMessages.h"
#include "guilib\windows\GUIWindowLoginScreen.h"
#include "filesystem\Directory.h"
#include "utils\StringUtils.h"
#include "utils\Util.h"
#include "utils\Log.h"
#include "utils\URIUtils.h"
#include "utils\RssReader.h"
#include "ButtonTranslator.h"
#include "guilib\GUIWindowManager.h"
#include "guilib\GUIDialog.h"
#include "guilib\dialogs\GUIDialogNumeric.h"
#include "guilib\LocalizeStrings.h"
#include "utils\AlarmClock.h"
#include "xbox\IoSupport.h"
#include "xbox\Network.h"

#include <vector>

using namespace std;
using namespace XFILE;
using namespace PLAYLIST;

typedef struct
{
	const char *command;
	bool needsParameters;
	const char *description;
} BUILT_IN;

const BUILT_IN commands[] = {
	{ "Help",                       false,  "This help message" },
	{ "Reboot",                     false,  "Reboot the xbox (power cycle)" },
	{ "Restart",                    false,  "Restart the xbox (power cycle)" },
	{ "ShutDown",                   false,  "Shutdown the xbox" },
	{ "Dashboard",                  false,  "Run your dashboard" },
	{ "Powerdown",                  false,  "Powerdown system" },
	{ "Quit",                       false,  "Quit XBMC" },
	{ "Hibernate",                  false,  "Hibernates the system" },
	{ "Suspend",                    false,  "Suspends the system" },
	{ "RestartApp",                 false,  "Restart XBMC" },
	{ "Credits",                    false,  "Run XBMCs Credits" },
	{ "Reset",                      false,  "Reset the xbox (warm reboot)" },
	{ "Mastermode",                 false,  "Control master mode" },
	{ "ActivateWindow",             true,   "Activate the specified window" },
	{ "ReplaceWindow",              true,   "Replaces the current window with the new one" },
	{ "TakeScreenshot",             false,  "Takes a Screenshot" },
	{ "RunScript",                  true,   "Run the specified script" },
	{ "RunXBE",                     true,   "Run the specified executeable" },
	{ "RunPlugin",                  true,   "Run the specified plugin" },
	{ "Extract",                    true,   "Extracts the specified archive" },
	{ "PlayMedia",                  true,   "Play the specified media file (or playlist)" },
	{ "SlideShow",                  true,   "Run a slideshow from the specified directory" },
	{ "RecursiveSlideShow",         true,   "Run a slideshow from the specified directory, including all subdirs" },
	{ "ReloadSkin",                 false,  "Reload XBMC's skin" },
	{ "RefreshRSS",                 false,  "Reload RSS feeds from RSSFeeds.xml"},
	{ "PlayerControl",              true,   "Control the music or video player" },
	{ "Playlist.PlayOffset",        true,   "Start playing from a particular offset in the playlist" },
	{ "Playlist.Clear",             false,  "Clear the current playlist" },
	{ "EjectTray",                  false,  "Close or open the DVD tray" },
	{ "AlarmClock",                 true,   "Prompt for a length of time and start an alarm clock" },
	{ "CancelAlarm",                true,   "Cancels an alarm" },
	{ "Action",                     true,   "Executes an action for the active window (same as in keymap)" },
	{ "Notification",               true,   "Shows a notification on screen, specify header, then message, and optionally time in milliseconds and a icon." },
	{ "PlayDVD",                    false,  "Plays the inserted CD or DVD media from the DVD-ROM Drive!" },
	{ "Skin.ToggleSetting",         true,   "Toggles a skin setting on or off" },
	{ "Skin.SetString",             true,   "Prompts and sets skin string" },
	{ "Skin.SetNumeric",            true,   "Prompts and sets numeric input" },
	{ "Skin.SetPath",               true,   "Prompts and sets a skin path" },
	{ "Skin.Theme",                 true,   "Control skin theme" },
	{ "Skin.SetImage",              true,   "Prompts and sets a skin image" },
	{ "Skin.SetLargeImage",         true,   "Prompts and sets a large skin images" },
	{ "Skin.SetFile",               true,   "Prompts and sets a file" },
	{ "Skin.SetBool",               true,   "Sets a skin setting on" },
	{ "Skin.Reset",                 true,   "Resets a skin setting to default" },
	{ "Skin.ResetSettings",         false,  "Resets all skin settings" },
	{ "Mute",                       false,  "Mute the player" },
	{ "SetVolume",                  true,   "Set the current volume" },
	{ "Dialog.Close",               true,   "Close a dialog" },
	{ "System.LogOff",              false,  "Log off current user" },
	{ "System.PWMControl",          true,   "Control PWM RGB LEDs" },
	{ "Resolution",                 true,   "Change XBMC's Resolution" },
	{ "SetFocus",                   true,   "Change current focus to a different control id" }, 
	{ "BackupSystemInfo",           false,  "Backup System Informations to local hdd" },
	{ "UpdateLibrary",              true,   "Update the selected library (music or video)" },
	{ "CleanLibrary",               true,   "Clean the video library" },
	{ "ExportLibrary",              true,   "Export the video/music library" },
	{ "PageDown",                   true,   "Send a page down event to the pagecontrol with given id" },
	{ "PageUp",                     true,   "Send a page up event to the pagecontrol with given id" },
	{ "LastFM.Love",                false,  "Add the current playing last.fm radio track to the last.fm loved tracks" },
	{ "LastFM.Ban",                 false,  "Ban the current playing last.fm radio track" },
	{ "Container.Refresh",          false,  "Refresh current listing" },
	{ "Container.Update",           false,  "Update current listing. Send Container.Update(path,replace) to reset the path history" },
	{ "Container.NextViewMode",     false,  "Move to the next view type (and refresh the listing)" },
	{ "Container.PreviousViewMode", false,  "Move to the previous view type (and refresh the listing)" },
	{ "Container.SetViewMode",      true,   "Move to the view with the given id" },
	{ "Container.NextSortMethod",   false,  "Change to the next sort method" },
	{ "Container.PreviousSortMethod",false, "Change to the previous sort method" },
	{ "Container.SetSortMethod",    true,   "Change to the specified sort method" },
	{ "Container.SortDirection",    false,  "Toggle the sort direction" },
	{ "Control.Move",               true,   "Tells the specified control to 'move' to another entry specified by offset" },
	{ "Control.SetFocus",           true,   "Change current focus to a different control id" },
	{ "Control.Message",            true,   "Send a given message to a control within a given window" },
	{ "SendClick",                  true,   "Send a click message from the given control to the given window" },
	{ "LoadProfile",                true,   "Load the specified profile (note; if locks are active it won't work)" },
	{ "SetProperty",                true,   "Sets a window property for the current focused window/dialog (key,value)" },
	{ "ClearProperty",              true,   "Clears a window property for the current focused window/dialog (key,value)" },
	{ "PlayWith",                   true,   "Play the selected item with the specified core" },
	{ "WakeOnLan",                  true,   "Sends the wake-up packet to the broadcast address for the specified MAC address" },
	{ "toggledebug",                false,  "Enables/disables debug mode" },
};

bool CBuiltins::HasCommand(const CStdString& execString)
{
	CStdString function;
	vector<CStdString> parameters;

	CUtil::SplitExecFunction(execString, function, parameters);

	for (unsigned int i = 0; i < sizeof(commands)/sizeof(BUILT_IN); i++)
	{
		if (function.CompareNoCase(commands[i].command) == 0 && (!commands[i].needsParameters || parameters.size()))
			return true;
	}

	return false;
}

void CBuiltins::GetHelp(CStdString &help)
{
	help.Empty();
	for (unsigned int i = 0; i < sizeof(commands)/sizeof(BUILT_IN); i++)
	{
		help += commands[i].command;
		help += "\t";
		help += commands[i].description;
		help += "\n";
	}
}

int CBuiltins::Execute(const CStdString& execString)
{
	// Get the text after the "XBMC."
	CStdString execute;
	vector<CStdString> params;
	CUtil::SplitExecFunction(execString, execute, params);
	execute.ToLower();
	CStdString parameter = params.size() ? params[0] : "";
	CStdString strParameterCaseIntact = parameter;

	if (execute.Equals("reboot") || execute.Equals("restart")) // Will reboot the Xbox, aka cold reboot
	{
		g_application.getApplicationMessenger().Restart();
	}
	else if (execute.Equals("shutdown"))
	{
		g_application.getApplicationMessenger().Shutdown();
	}
	else if (execute.Equals("powerdown"))
	{
		g_application.getApplicationMessenger().Powerdown();
	}
	else if (execute.Equals("restartapp"))
	{
		g_application.getApplicationMessenger().RestartApp();
	}
	else if (execute.Equals("hibernate"))
	{
		g_application.getApplicationMessenger().Hibernate();
	}
	else if (execute.Equals("suspend"))
	{
		g_application.getApplicationMessenger().Suspend();
	}
	else if (execute.Equals("quit"))
	{
		g_application.getApplicationMessenger().Quit();
	}
	else if (execute.Equals("loadprofile") && g_settings.GetMasterProfile().getLockMode() == LOCK_MODE_EVERYONE)
	{
		int index = g_settings.GetProfileIndex(parameter);
		if (index >= 0)
			CGUIWindowLoginScreen::LoadProfile(index);
	}
	else if (execute.Equals("mastermode"))
	{
		if (g_passwordManager.bMasterUser)
		{
			g_passwordManager.bMasterUser = false;
			g_passwordManager.LockSources(true);
			// TODO: KaiToast not ported - xbmc4xbox: g_application.m_guiDialogKaiToast.QueueNotification(CGUIDialogKaiToast::Warning, g_localizeStrings.Get(20052),g_localizeStrings.Get(20053));
		}
		else if (g_passwordManager.IsMasterLockUnlocked(true))
		{
			g_passwordManager.LockSources(false);
			g_passwordManager.bMasterUser = true;
			// TODO: KaiToast not ported - xbmc4xbox: g_application.m_guiDialogKaiToast.QueueNotification(CGUIDialogKaiToast::Warning, g_localizeStrings.Get(20052),g_localizeStrings.Get(20054));
		}

		// TODO: video database directory cache not ported - xbmc4xbox: CUtil::DeleteVideoDatabaseDirectoryCache();
		CGUIMessage msg(GUI_MSG_NOTIFY_ALL, 0, 0, GUI_MSG_UPDATE);
		g_windowManager.SendMessage(msg);
	}
	else if (execute.Equals("reset")) // Will reset the Xbox, aka warm reboot
	{
		g_application.getApplicationMessenger().Reset();
	}
	else if (execute.Equals("alarmclock") && params.size() > 1)
	{
		// Format is alarmclock(name,command[,seconds,true]);
		float seconds = 0;
		
		if (params.size() > 2)
		{
			if (params[2].Find(':') == -1)
				seconds = static_cast<float>(atoi(params[2].c_str()) * 60);
			else
				seconds = (float)CStringUtils::TimeStringToSeconds(params[2]);
		}
		else
		{
			// Check if shutdown is specified in particular, and get the time for it
			CStdString strHeading;
			CStdString command;
			vector<CStdString> commandParams;
			CUtil::SplitExecFunction(params[1], command, commandParams);
			if (command.CompareNoCase("shutdown") == 0)
				strHeading = g_localizeStrings.Get(20145);
			else
				strHeading = g_localizeStrings.Get(13209);
			CStdString strTime;
			if (CGUIDialogNumeric::ShowAndGetNumber(strTime, strHeading))
				seconds = static_cast<float>(atoi(strTime.c_str()) * 60);
			else
				return false;
		}
		
		bool silent = false;
		bool loop = false;
		
		for (unsigned int i = 3; i < params.size(); i++)
		{
			// check "true" for backward comp
			if (params[i].CompareNoCase("true") == 0 || params[i].CompareNoCase("silent") == 0)
				silent = true;
			else if (params[i].CompareNoCase("loop") == 0)
				loop = true;
		}

		if (g_alarmClock.isRunning())
			g_alarmClock.Stop(params[0]);

		g_alarmClock.Start(params[0], seconds, params[1], silent, loop);
	}
	else if (execute.Equals("cancelalarm"))
	{
		g_alarmClock.Stop(parameter);
	}
	else if (execute.Equals("ejecttray"))
	{
		CIoSupport::ToggleTray();
	}
	else if (execute.Equals("dialog.close") && params.size())
	{
		bool bForce = false;

		if (params.size() > 1 && params[1].CompareNoCase("true") == 0)
			bForce = true;

		if (params[0].CompareNoCase("all") == 0)
		{
			g_windowManager.CloseDialogs(bForce);
		}
		else
		{
			int id = CButtonTranslator::TranslateWindow(params[0]);
			CGUIWindow *window = (CGUIWindow *)g_windowManager.GetWindow(id);

			if (window && window->IsDialog())
				((CGUIDialog *)window)->Close(bForce);
		}
	}
	else if (execute.Equals("system.logoff"))
	{
		if (g_windowManager.GetActiveWindow() == WINDOW_LOGIN_SCREEN || !g_settings.UsingLoginScreen())
			return -1;

		g_application.StopPlaying();
		// TODO: Music scan dialog not ported - xbmc4xbox stops the music scan here

		g_application.getNetwork().NetworkMessage(CNetwork::SERVICES_DOWN,1);
		g_application.getNetwork().Deinitialize();
		g_settings.LoadMasterForLogin();
		g_passwordManager.bMasterUser = false;
		g_windowManager.ActivateWindow(WINDOW_LOGIN_SCREEN);
		g_application.getNetwork().SetupNetwork();
	}
	else if (execute.Equals("activatewindow") || execute.Equals("replacewindow"))
	{
		// Get the parameters
		CStdString strWindow;
		CStdString strPath;
		
		if (params.size())
		{
			strWindow = params[0];
			params.erase(params.begin());
		}

		// Confirm the window destination is valid prior to switching
		int iWindow = CButtonTranslator::TranslateWindow(strWindow);
		
		if (iWindow != WINDOW_INVALID)
		{
			// Disable the screensaver
			g_application.ResetScreenSaverWindow();
			g_windowManager.ActivateWindow(iWindow, params, !execute.Equals("activatewindow"));
		}
		else
		{
			CLog::Log(LOGERROR, "Activate/ReplaceWindow called with invalid destination window: %s", strWindow.c_str());
			return false;
		}
	}
	else if (execute.Equals("refreshrss"))
	{
		g_rssManager.Stop();
		g_settings.LoadRSSFeeds();
		g_rssManager.Start();
	}
	else if (execute.Equals("setfocus") || execute.Equals("control.setfocus") && params.size())
	{
		int controlID = atol(params[0].c_str());
		int subItem = (params.size() > 1) ? atol(params[1].c_str())+1 : 0;
		CGUIMessage msg(GUI_MSG_SETFOCUS, g_windowManager.GetActiveWindow(), controlID, subItem);
		g_windowManager.SendMessage(msg);
	}
	else if (execute.Equals("playercontrol"))
	{
		g_application.ResetScreenSaver();
		g_application.ResetScreenSaverWindow();
		
		if (!params.size())
		{
			CLog::Log(LOGERROR, "XBMC.PlayerControl called with empty parameter");
			return -3;
		}
		if (parameter.Equals("play"))
		{
			// play/pause
			// Either resume playing, or pause
			if (g_application.IsPlaying())
			{
				if (g_application.GetPlaySpeed() != 1)
					g_application.SetPlaySpeed(1);
				else
					g_application.m_pPlayer->Pause();
			}
		}
		else if (parameter.Equals("stop"))
		{
			g_application.StopPlaying();
		}
		else if (parameter.Equals("rewind") || parameter.Equals("forward"))
		{
			if (g_application.IsPlaying() && !g_application.m_pPlayer->IsPaused())
			{
				int iPlaySpeed = g_application.GetPlaySpeed();
				if (parameter.Equals("rewind") && iPlaySpeed == 1) // Enables Rewinding
					iPlaySpeed *= -2;
				else if (parameter.Equals("rewind") && iPlaySpeed > 1) // Goes down a notch if you're FFing
					iPlaySpeed /= 2;
				else if (parameter.Equals("forward") && iPlaySpeed < 1) //Goes up a notch if you're RWing
				{
					iPlaySpeed /= 2;
					if (iPlaySpeed == -1) iPlaySpeed = 1;
				}
				else
					iPlaySpeed *= 2;

				if (iPlaySpeed > 32 || iPlaySpeed < -32)
					iPlaySpeed = 1;

				g_application.SetPlaySpeed(iPlaySpeed);
			}
		}
		else if (parameter.Equals("next"))
		{
			g_application.OnAction(CAction(ACTION_NEXT_ITEM));
		}
		else if (parameter.Equals("previous"))
		{
			g_application.OnAction(CAction(ACTION_PREV_ITEM));
		}
		else if (parameter.Equals("bigskipbackward"))
		{
			if (g_application.IsPlaying())
				g_application.m_pPlayer->Seek(false, true);
		}
		else if (parameter.Equals("bigskipforward"))
		{
			if (g_application.IsPlaying())
				g_application.m_pPlayer->Seek(true, true);
		}
		else if (parameter.Equals("smallskipbackward"))
		{
			if (g_application.IsPlaying())
				g_application.m_pPlayer->Seek(false, false);
		}
		else if (parameter.Equals("smallskipforward"))
		{
			if (g_application.IsPlaying())
				g_application.m_pPlayer->Seek(true, false);
		}
		else if (parameter.Equals("showvideomenu"))
		{
			if (g_application.IsPlaying() && g_application.m_pPlayer)
				g_application.m_pPlayer->OnAction(CAction(ACTION_SHOW_VIDEOMENU));
		}
		else if (parameter.Equals("record") ||
						 parameter.Left(9).Equals("partymode") ||
						 parameter.Equals("random")    ||
						 parameter.Equals("randomoff") ||
						 parameter.Equals("randomon")  ||
						 parameter.Left(6).Equals("repeat"))
		{
			// Not ported: requires record support / party mode manager / public
			// playlist shuffle+repeat setters that this port does not expose yet
			CLog::Log(LOGDEBUG, "XBMC.PlayerControl parameter '%s' is not supported yet", parameter.c_str());
		}
	}
	else if (execute.Equals("slideshow") || execute.Equals("recursiveslideshow"))
	{
		if (!params.size())
		{
			CLog::Log(LOGERROR, "XBMC.SlideShow called with empty parameter");
			return -2;
		}
		
		// Leave RecursiveSlideShow command as-is
		unsigned int flags = 0;
		
		if (execute.Equals("recursiveslideshow"))
			flags |= 1;
			
		// SlideShow(dir[,recursive][,[not]random])
		else
		{
			if ((params.size() > 1 && params[1] == "recursive") || (params.size() > 2 && params[2] == "recursive"))
				flags |= 1;
			if ((params.size() > 1 && params[1] == "random") || (params.size() > 2 && params[2] == "random"))
				flags |= 2;
			if ((params.size() > 1 && params[1] == "notrandom") || (params.size() > 2 && params[2] == "notrandom"))
				flags |= 4;
		}

		CGUIMessage msg(GUI_MSG_START_SLIDESHOW, 0, 0, flags);
		msg.SetStringParam(params[0]);
		CGUIWindow *pWindow = g_windowManager.GetWindow(WINDOW_SLIDESHOW);
		if (pWindow) pWindow->OnMessage(msg);
	}
	else if (execute.Equals("playmedia"))
	{
		if (!params.size())
		{
			CLog::Log(LOGERROR, "XBMC.PlayMedia called with empty parameter");
			return -3;
		}

		CFileItem item(params[0], false);
		if (URIUtils::HasSlashAtEnd(params[0]))
			item.m_bIsFolder = true;

		// Restore to previous window if needed
		if (//g_windowManager.GetActiveWindow() == WINDOW_SLIDESHOW || // TODO: WINDOW_SLIDESHOW not ported
			g_windowManager.GetActiveWindow() == WINDOW_FULLSCREEN_VIDEO ||
			g_windowManager.GetActiveWindow() == WINDOW_VISUALISATION)
			g_windowManager.PreviousWindow();

		// Reset screensaver
		g_application.ResetScreenSaver();
		g_application.ResetScreenSaverWindow();

		// Ask if we need to check guisettings to resume
		bool askToResume = true;
		for (unsigned int i = 1; i < params.size(); i++)
		{
			if (params[i].Equals("isdir"))
				item.m_bIsFolder = true;
			else if (params[i].Equals("1")) // Set fullscreen or windowed
				g_settings.m_bStartVideoWindowed = true;
			else if (params[i].Equals("resume"))
			{
				// Force the item to resume (if applicable) (see CApplication::PlayMedia)
				item.m_lStartOffset = STARTOFFSET_RESUME;
				askToResume = false;
			}
			else if (params[i].Equals("noresume"))
			{
				// Force the item to start at the beginning (m_lStartOffset is initialized to 0)
				askToResume = false;
			}
			// else if (params[i].Left(11).Equals("playoffset=")) // TODO: SetProperty not ported on CFileItem
			//	item.SetProperty("playlist_starting_track", atoi(params[i].Mid(11)) - 1);
		}

		// if (!item.m_bIsFolder && item.IsPlugin()) // TODO: Plugins not ported
		//	item.SetProperty("IsPlayable", true);

		if (askToResume == true)
		{
			if (CGUIWindowVideoBase::OnResumeShowMenu(item) == false)
				return false;
		}

		if (item.m_bIsFolder)
		{
			CFileItemList items;
			CDirectory::GetDirectory(item.GetPath(), items); // TODO: add g_settings.m_videoExtensions filter when ported
			g_playlistPlayer.Add(PLAYLIST_VIDEO, items);
			g_playlistPlayer.SetCurrentPlaylist(PLAYLIST_VIDEO);
			g_playlistPlayer.Play();
		}
		else
		{
			// Play media
			// TODO: g_application.PlayMedia(item, item.IsAudio() ? PLAYLIST_MUSIC : PLAYLIST_VIDEO) - PlayMedia not ported
			if (!g_application.PlayFile(item))
			{
				CLog::Log(LOGERROR, "XBMC.PlayMedia could not play media: %s", params[0].c_str());
				return false;
			}
		}
	}
	// WIP - More to be re-added!
	else
		return -1;

	return 0;
}