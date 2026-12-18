#include "AdvancedSettings.h"
#include "guilib\tinyxml\tinyxml.h"
#include "filesystem\File.h"
#include "utils\Log.h"
#include "Settings.h"
#include "guilib\XMLUtils.h"
#include "guilib\tinyxml\tinyxml.h"

using namespace XFILE;

CAdvancedSettings g_advancedSettings;

CAdvancedSettings::CAdvancedSettings()
{
	m_logLevel = LOG_LEVEL_NORMAL;
	m_fullScreenOnMovieStart = true;

	m_videoUseTimeSeeking = true;
	m_videoTimeSeekForwardBig = 600;
	m_videoTimeSeekBackwardBig = -600;
	m_videoTimeSeekForward = 30;
	m_videoTimeSeekBackward = -30;
	m_videoPercentSeekForwardBig = 10;
	m_videoPercentSeekBackwardBig = -10;
	m_videoPercentSeekForward = 2;
	m_videoPercentSeekBackward = -2;
	m_videoPPFFmpegDeint = "linblenddeint";
	m_videoPPFFmpegPostProc = "ha:128:7,va,dr";
	m_iSkipLoopFilter = 0;
	m_videoSmallStepBackSeconds = 7;
	m_videoSubsDelayRange = 10;
	m_videoAudioDelayRange = 10;

	// Music seek defaults from Source xbmc4xbox AdvancedSettings.cpp
	m_musicUseTimeSeeking = true;
	m_musicTimeSeekForward = 10;
	m_musicTimeSeekBackward = -10;
	m_musicTimeSeekForwardBig = 60;
	m_musicTimeSeekBackwardBig = -60;
	m_musicPercentSeekForward = 1;
	m_musicPercentSeekBackward = -1;
	m_musicPercentSeekForwardBig = 10;
	m_musicPercentSeekBackwardBig = -10;

	m_songInfoDuration = 10; // 10 seconds default
	m_busyDialogDelay = 2000;
	m_bNavVKeyboard = false;

	m_videoIgnorePercentAtEnd = 5;
	m_videoIgnoreSecondsAtStart = 180;

	m_audioPlayCountMinimumPercent = 90.0f;
	m_videoPlayCountMinimumPercent = 90.0f;

	m_curlconnecttimeout = 10;
	m_curllowspeedtime = 20;
	m_curlretries = 2;

	m_thumbSize = 192;
	m_fanartHeight = 480;
	m_useddsfanart = false;

	m_slideshowPanAmount = 2.5f;
	m_slideshowZoomAmount = 5.0f;
	m_slideshowBlackBarCompensation = 20.0f;

	m_videoItemSeparator = " / ";
	m_bVideoLibraryMyMoviesCategoriesToGenres = false;

	m_bgInfoLoaderMaxThreads = 5;
}

bool CAdvancedSettings::Load()
{
	// NOTE: This routine should NOT set the default of any of these parameters
	//       it should instead use the versions of GetString/Integer/Float that
	//       don't take defaults in.  Defaults are set in the constructor above
	CStdString advancedSettingsXML;
	advancedSettingsXML = g_settings.GetUserDataItem("advancedsettings.xml");
	
	TiXmlDocument advancedXML;
	if (!CFile::Exists(advancedSettingsXML))
	{
		// Tell the user it doesn't exist
		CLog::Log(LOGNOTICE, "No advancedsettings.xml to load (%s)", advancedSettingsXML.c_str());
		return false;
	}

	if (!advancedXML.LoadFile(advancedSettingsXML))
	{
		CLog::Log(LOGERROR, "Error loading %s, Line %d\n%s", advancedSettingsXML.c_str(), advancedXML.ErrorRow(), advancedXML.ErrorDesc());
		return false;
	}

	TiXmlElement *pRootElement = advancedXML.RootElement();
	if (!pRootElement || strcmpi(pRootElement->Value(),"advancedsettings") != 0)
	{
		CLog::Log(LOGERROR, "Error loading %s, no <advancedsettings> node", advancedSettingsXML.c_str());
		return false;
	}

	// succeeded - tell the user it worked
	CLog::Log(LOGNOTICE, "Loaded advancedsettings.xml from %s", advancedSettingsXML.c_str());

	// Dump contents of AS.xml to debug log
	TiXmlPrinter printer;
	printer.SetLineBreak("\n");
	printer.SetIndent("  ");
	advancedXML.Accept(&printer);
	CLog::Log(LOGNOTICE, "Contents of %s are...\n%s", advancedSettingsXML.c_str(), printer.CStr());

	XMLUtils::GetInt(pRootElement, "busydialogdelay", m_busyDialogDelay, 0, 5000);

	// TODO: The rest of advancedsettings.xml parsing (audio, slideshow,
	// network, cache and the other video elements) is not ported yet

	TiXmlElement *pElement = pRootElement->FirstChildElement("video");
	if (pElement)
	{
		XMLUtils::GetBoolean(pElement, "fullscreenonmoviestart", m_fullScreenOnMovieStart);
	}

	return true;
}

void CAdvancedSettings::Clear()
{
}