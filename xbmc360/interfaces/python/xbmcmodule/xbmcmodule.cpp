/*
 *      Copyright (C) 2005-2013 Team XBMC
 *      http://xbmc.org
 *
 *  This Program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2, or (at your option)
 *  any later version.
 *
 *  This Program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with XBMC; see the file COPYING.  If not, see
 *  <http://www.gnu.org/licenses/>.
 *
 */

// xbmc Python module for XBMC-360
// Provides core scripting functions: log, sleep, translatePath, etc.

#include "Python.h"
#include "utils/log.h"
#include "player.h"
#include "pyutil.h"
#include "keyboard.h"
#include "pyplaylist.h"
#include "infotagmusic.h"
#include "infotagvideo.h"
#include "language.h"
#include "PythonSettings.h"
#include "PlayListPlayer.h"
#include "cores/PlayerCoreFactory.h"
#include "interfaces\python\XBPython.h"
#include "Application.h"
#include "ApplicationMessenger.h"
#include "GUISettings.h"
#include "LangInfo.h"
#include "utils\Util.h"
#include "utils\URIUtils.h"
#include "filesystem\File.h"
#include "filesystem\SpecialProtocol.h"
#include "guilib\GUIWindowManager.h"
#include "guilib\GUIInfoManager.h"
#include "guilib\GUIAudioManager.h"
#include "guilib\LocalizeStrings.h"

#ifdef __cplusplus
extern "C" {
#endif

namespace PYXBMC
{

// =========================================================================
// xbmc.log(msg, level=LOGNOTICE)
// =========================================================================
static PyObject* XBMC_Log(PyObject* self, PyObject* args, PyObject* kwds)
{
	static const char* keywords[] = { "msg", "level", NULL };
	char* s_line = NULL;
	int iLevel = LOGNOTICE;

	if (!PyArg_ParseTupleAndKeywords(args, kwds, "s|i",
		const_cast<char**>(keywords), &s_line, &iLevel))
		return NULL;

	if (iLevel < LOGDEBUG || iLevel > LOGNONE)
		iLevel = LOGNOTICE;

	CLog::Log(iLevel, "%s", s_line);

	Py_RETURN_NONE;
}

// =========================================================================
// xbmc.sleep(time) - sleep for 'time' milliseconds
// =========================================================================
static PyObject* XBMC_Sleep(PyObject* self, PyObject* args)
{
	int iTime = 0;
	if (!PyArg_ParseTuple(args, "i", &iTime))
		return NULL;

	// Release GIL during sleep so other threads can run
	Py_BEGIN_ALLOW_THREADS
	Sleep(iTime);
	Py_END_ALLOW_THREADS

	// Python 3 only runs Py_AddPendingCall() callbacks on the interpreter's
	// main (app) thread, so scripts' callbacks (onAction, onPlayBack*, ...) are
	// run from here on the script thread - most scripts loop on sleep()
	g_pythonParser.MakePendingCalls();

	Py_RETURN_NONE;
}

// =========================================================================
// xbmc.executescript(script) - execute a python script
// =========================================================================
static PyObject* XBMC_ExecuteScript(PyObject* self, PyObject* args)
{
	char* cLine = NULL;
	if (!PyArg_ParseTuple(args, "s", &cLine))
		return NULL;

	ThreadMessage tMsg = {TMSG_EXECUTE_SCRIPT};
	tMsg.strParam = cLine;
	g_application.getApplicationMessenger().SendMessage(tMsg);
	Py_RETURN_NONE;
}

// =========================================================================
// xbmc.executebuiltin(function) - execute a built-in function
// =========================================================================
static PyObject* XBMC_ExecuteBuiltIn(PyObject* self, PyObject* args)
{
	char* cLine = NULL;
	if (!PyArg_ParseTuple(args, "s", &cLine))
		return NULL;

	g_application.getApplicationMessenger().ExecBuiltIn(cLine);
	Py_RETURN_NONE;
}

// =========================================================================
// xbmc.getLocalizedString(id) - get localized string
// =========================================================================
static PyObject* XBMC_GetLocalizedString(PyObject* self, PyObject* args)
{
	int iId = 0;
	if (!PyArg_ParseTuple(args, "i", &iId))
		return NULL;

	CStdString unicodeLabel;
	if (iId >= 30000 && iId <= 30999)
		unicodeLabel = g_localizeStringsTemp.Get(iId);
	else if (iId >= 32000 && iId <= 32999)
		unicodeLabel = g_localizeStringsTemp.Get(iId);
	else
		unicodeLabel = g_localizeStrings.Get(iId);
	return Py_BuildValue((char*)"s", unicodeLabel.c_str());
}

// =========================================================================
// xbmc.getSkinDir() - return current skin directory name
// =========================================================================
static PyObject* XBMC_GetSkinDir(PyObject* self, PyObject* args)
{
	return PyUnicode_FromString(g_guiSettings.GetString("lookandfeel.skin").c_str());
}

// =========================================================================
// xbmc.getLanguage() - return current language
// =========================================================================
static PyObject* XBMC_GetLanguage(PyObject* self, PyObject* args)
{
	return PyUnicode_FromString(g_guiSettings.GetString("locale.language").c_str());
}

// =========================================================================
// xbmc.getIPAddress() - return IP address
// =========================================================================
static PyObject* XBMC_GetIPAddress(PyObject* self, PyObject* args)
{
	return PyUnicode_FromString(g_application.getNetwork().m_networkinfo.ip);
}

// =========================================================================
// xbmc.getFreeMem() - return free memory in MB
// =========================================================================
static PyObject* XBMC_GetFreeMem(PyObject* self, PyObject* args)
{
	MEMORYSTATUS stat;
	GlobalMemoryStatus(&stat);
	return PyLong_FromLong(stat.dwAvailPhys / (1024 * 1024));
}

// =========================================================================
// xbmc.getInfoLabel(infotag) - return info label value
// =========================================================================
static PyObject* XBMC_GetInfoLabel(PyObject* self, PyObject* args)
{
	char* cLine = NULL;
	if (!PyArg_ParseTuple(args, "s", &cLine))
		return NULL;

	int ret = g_infoManager.TranslateString(cLine);
	return Py_BuildValue((char*)"s", g_infoManager.GetLabel(ret).c_str());
}

// =========================================================================
// xbmc.getInfoImage(infotag) - return info image path
// =========================================================================
static PyObject* XBMC_GetInfoImage(PyObject* self, PyObject* args)
{
	char* cLine = NULL;
	if (!PyArg_ParseTuple(args, "s", &cLine))
		return NULL;

	int ret = g_infoManager.TranslateString(cLine);
	return Py_BuildValue((char*)"s", g_infoManager.GetImage(ret, WINDOW_INVALID).c_str());
}

// =========================================================================
// xbmc.getCondVisibility(condition) - evaluate visibility condition
// =========================================================================
static PyObject* XBMC_GetCondVisibility(PyObject* self, PyObject* args)
{
	char* cLine = NULL;
	if (!PyArg_ParseTuple(args, "s", &cLine))
		return NULL;

	PyXBMCGUILock();
	int id = g_windowManager.GetTopMostModalDialogID();
	if (id == WINDOW_INVALID) id = g_windowManager.GetActiveWindow();
	PyXBMCGUIUnlock();
	int ret = g_infoManager.TranslateString(cLine);
	return Py_BuildValue((char*)"b", (char)g_infoManager.GetBool(ret, id));
}

// =========================================================================
// xbmc.translatePath(path) - translate special:// paths
// =========================================================================
static PyObject* XBMC_TranslatePath(PyObject* self, PyObject* args)
{
	PyObject* pObjectText;
	if (!PyArg_ParseTuple(args, "O", &pObjectText))
		return NULL;

	CStdString strText;
	if (!PyXBMCGetUnicodeString(strText, pObjectText, 1))
		return NULL;

	CStdString strPath;
	if (URIUtils::IsDOSPath(strText))
		strText = CSpecialProtocol::ReplaceOldPath(strText, 0);
	if (URIUtils::IsPlugin(strText))
		strText.Replace("plugin://", "special://home/plugins/");
	strPath = CSpecialProtocol::TranslatePath(strText);
	return Py_BuildValue((char*)"s", strPath.c_str());
}

// =========================================================================
// xbmc.validatePath(path) - validate/normalize path
// =========================================================================
static PyObject* XBMC_ValidatePath(PyObject* self, PyObject* args)
{
	PyObject* pObjectText;
	if (!PyArg_ParseTuple(args, "O", &pObjectText))
		return NULL;

	CStdString strText;
	if (!PyXBMCGetUnicodeString(strText, pObjectText, 1))
		return NULL;

	return Py_BuildValue((char*)"s", CUtil::ValidatePath(strText, true).c_str());
}

// =========================================================================
// xbmc.getGlobalIdleTime() - return idle time in seconds
// =========================================================================
static PyObject* XBMC_GetGlobalIdleTime(PyObject* self, PyObject* args)
{
	return PyLong_FromLong(g_application.GlobalIdleTime());
}

// =========================================================================
// xbmc.playSFX(filename) - play sound effect
// =========================================================================
static PyObject* XBMC_PlaySFX(PyObject* self, PyObject* args)
{
	char* cFile = NULL;
	if (!PyArg_ParseTuple(args, "s", &cFile))
		return NULL;

	if (XFILE::CFile::Exists(cFile))
		g_audioManager.PlayPythonSound(cFile);
	Py_RETURN_NONE;
}

// =========================================================================
// xbmc.enableNavSounds(enable) - enable/disable nav sounds
// =========================================================================
static PyObject* XBMC_EnableNavSounds(PyObject* self, PyObject* args)
{
	int iEnable = 0;
	if (!PyArg_ParseTuple(args, "i", &iEnable))
		return NULL;

	g_audioManager.Enable(iEnable == 1);
	Py_RETURN_NONE;
}

// =========================================================================
// xbmc.getRegion(id) - return region info
// =========================================================================
static PyObject* XBMC_GetRegion(PyObject* self, PyObject* args, PyObject* kwds)
{
	static const char* keywords[] = { "id", NULL };
	char* cId = NULL;
	if (!PyArg_ParseTupleAndKeywords(args, kwds, "s",
		const_cast<char**>(keywords), &cId))
		return NULL;

	CStdString result;
	if (strcmpi(cId, "datelong") == 0 || strcmpi(cId, "dateshort") == 0)
	{
		result = g_langInfo.GetDateFormat(strcmpi(cId, "datelong") == 0 ? true : false);
		result.Replace("DDDD", "%A");
		result.Replace("MMMM", "%B");
		result.Replace("MM", "%m");
		result.Replace("M", "%m");
		result.Replace("DD", "%d");
		result.Replace("D", "%d");
		result.Replace("YYYY", "%Y");
		result.Replace("YY", "%y");
	}
	else if (strcmpi(cId, "tempunit") == 0)
		result = g_langInfo.GetTempUnitString();
	else if (strcmpi(cId, "speedunit") == 0)
		result = g_langInfo.GetSpeedUnitString();
	else if (strcmpi(cId, "time") == 0)
	{
		result = g_langInfo.GetTimeFormat();
		if (result.Find("HH") >= 0)
			result.Replace("HH", "%H");
		else
			result.Replace("H", "%H");
		result.Replace("h", "%I");
		result.Replace("mm", "%M");
		result.Replace("ss", "%S");
		result.Replace("xx", "%p");
	}
	else if (strcmpi(cId, "meridiem") == 0)
		result.Format("%s/%s", g_langInfo.GetMeridiemSymbol(CLangInfo::MERIDIEM_SYMBOL_AM).c_str(), g_langInfo.GetMeridiemSymbol(CLangInfo::MERIDIEM_SYMBOL_PM).c_str());
	else if (strcmpi(cId, "locale") == 0)
		result = g_langInfo.GetDVDAudioLanguage();
	return Py_BuildValue((char*)"s", result.c_str());
}

// =========================================================================
// xbmc.shutdown() - shutdown console
// =========================================================================
static PyObject* XBMC_Shutdown(PyObject* self, PyObject* args)
{
	ThreadMessage tMsg = {TMSG_SHUTDOWN};
	g_application.getApplicationMessenger().SendMessage(tMsg);
	Py_RETURN_NONE;
}

// =========================================================================
// xbmc.restart() - restart console
// =========================================================================
static PyObject* XBMC_Restart(PyObject* self, PyObject* args)
{
	ThreadMessage tMsg = {TMSG_RESTART};
	g_application.getApplicationMessenger().SendMessage(tMsg);
	Py_RETURN_NONE;
}

// =========================================================================
// Method table
// =========================================================================
static PyMethodDef xbmcMethods[] = {
	{"log",               (PyCFunction)XBMC_Log,               METH_VARARGS|METH_KEYWORDS, "log(msg, level) - Write to XBMC log."},
	{"sleep",             (PyCFunction)XBMC_Sleep,             METH_VARARGS, "sleep(time) - Sleep for time milliseconds."},
	{"executescript",     (PyCFunction)XBMC_ExecuteScript,     METH_VARARGS, "executescript(script) - Execute a Python script."},
	{"executebuiltin",    (PyCFunction)XBMC_ExecuteBuiltIn,    METH_VARARGS, "executebuiltin(function) - Execute a built-in function."},
	{"getLocalizedString",(PyCFunction)XBMC_GetLocalizedString,METH_VARARGS, "getLocalizedString(id) - Get localized string."},
	{"getSkinDir",        (PyCFunction)XBMC_GetSkinDir,        METH_VARARGS, "getSkinDir() - Get current skin directory."},
	{"getLanguage",       (PyCFunction)XBMC_GetLanguage,       METH_VARARGS, "getLanguage() - Get current language."},
	{"getIPAddress",      (PyCFunction)XBMC_GetIPAddress,      METH_VARARGS, "getIPAddress() - Get IP address."},
	{"getFreeMem",        (PyCFunction)XBMC_GetFreeMem,        METH_VARARGS, "getFreeMem() - Get free memory in MB."},
	{"getInfoLabel",      (PyCFunction)XBMC_GetInfoLabel,      METH_VARARGS, "getInfoLabel(infotag) - Get info label value."},
	{"getInfoImage",      (PyCFunction)XBMC_GetInfoImage,      METH_VARARGS, "getInfoImage(infotag) - Get info image path."},
	{"getCondVisibility", (PyCFunction)XBMC_GetCondVisibility, METH_VARARGS, "getCondVisibility(condition) - Evaluate visibility condition."},
	{"translatePath",     (PyCFunction)XBMC_TranslatePath,     METH_VARARGS, "translatePath(path) - Translate special:// paths."},
	{"validatePath",      (PyCFunction)XBMC_ValidatePath,      METH_VARARGS, "validatePath(path) - Validate/normalize path."},
	{"getGlobalIdleTime", (PyCFunction)XBMC_GetGlobalIdleTime, METH_VARARGS, "getGlobalIdleTime() - Get idle time in seconds."},
	{"playSFX",           (PyCFunction)XBMC_PlaySFX,           METH_VARARGS, "playSFX(filename) - Play sound effect."},
	{"enableNavSounds",   (PyCFunction)XBMC_EnableNavSounds,   METH_VARARGS, "enableNavSounds(enable) - Enable/disable nav sounds."},
	{"getRegion",         (PyCFunction)XBMC_GetRegion,         METH_VARARGS|METH_KEYWORDS, "getRegion(id) - Get region info."},
	{"shutdown",          (PyCFunction)XBMC_Shutdown,          METH_VARARGS, "shutdown() - Shutdown console."},
	{"restart",           (PyCFunction)XBMC_Restart,           METH_VARARGS, "restart() - Restart console."},
	{NULL, NULL, 0, NULL}
};

// =========================================================================
// Module definition (Python 3 style)
// =========================================================================
static struct PyModuleDef xbmcModuleDef = {
	PyModuleDef_HEAD_INIT,
	"xbmc",           // module name
	"XBMC core scripting module for Xbox 360",  // docstring
	-1,               // module state size (-1 = global state)
	xbmcMethods,
	NULL, NULL, NULL, NULL
};

} // namespace PYXBMC

// =========================================================================
// Module init function - called by Python when "import xbmc" is used
// =========================================================================
PyMODINIT_FUNC PyInit_xbmc(void)
{
	using namespace PYXBMC;

	PyObject* pModule = PyModule_Create(&xbmcModuleDef);
	if (!pModule)
		return NULL;

	// Log level constants
	PyModule_AddIntConstant(pModule, "LOGDEBUG",   LOGDEBUG);
	PyModule_AddIntConstant(pModule, "LOGINFO",    LOGINFO);
	PyModule_AddIntConstant(pModule, "LOGNOTICE",  LOGNOTICE);
	PyModule_AddIntConstant(pModule, "LOGWARNING", LOGWARNING);
	PyModule_AddIntConstant(pModule, "LOGERROR",   LOGERROR);
	PyModule_AddIntConstant(pModule, "LOGSEVERE",  LOGSEVERE);
	PyModule_AddIntConstant(pModule, "LOGFATAL",   LOGFATAL);
	PyModule_AddIntConstant(pModule, "LOGNONE",    LOGNONE);

	// Playlist constants
	PyModule_AddIntConstant(pModule, "PLAYLIST_MUSIC", PLAYLIST_MUSIC);
	PyModule_AddIntConstant(pModule, "PLAYLIST_VIDEO", PLAYLIST_VIDEO);

	// Player type
	initPlayer_Type();
	if (PyType_Ready(&Player_Type) < 0)
	{
		Py_DECREF(pModule);
		return NULL;
	}
	Py_INCREF(&Player_Type);
	PyModule_AddObject(pModule, "Player", (PyObject*)&Player_Type);

	// Keyboard type
	initKeyboard_Type();
	if (PyType_Ready(&Keyboard_Type) < 0)
	{
		Py_DECREF(pModule);
		return NULL;
	}
	Py_INCREF(&Keyboard_Type);
	PyModule_AddObject(pModule, "Keyboard", (PyObject*)&Keyboard_Type);

	// PlayList types
	initPlayList_Type();
	initPlayListItem_Type();
	if (PyType_Ready(&PlayList_Type) < 0 || PyType_Ready(&PlayListItem_Type) < 0)
	{
		Py_DECREF(pModule);
		return NULL;
	}
	Py_INCREF(&PlayList_Type);
	PyModule_AddObject(pModule, "PlayList", (PyObject*)&PlayList_Type);
	Py_INCREF(&PlayListItem_Type);
	PyModule_AddObject(pModule, "PlayListItem", (PyObject*)&PlayListItem_Type);

	// InfoTag types
	initInfoTagMusic_Type();
	initInfoTagVideo_Type();
	if (PyType_Ready(&InfoTagMusic_Type) < 0 || PyType_Ready(&InfoTagVideo_Type) < 0)
	{
		Py_DECREF(pModule);
		return NULL;
	}
	Py_INCREF(&InfoTagMusic_Type);
	PyModule_AddObject(pModule, "InfoTagMusic", (PyObject*)&InfoTagMusic_Type);
	Py_INCREF(&InfoTagVideo_Type);
	PyModule_AddObject(pModule, "InfoTagVideo", (PyObject*)&InfoTagVideo_Type);

	// Language type
	initLanguage_Type();
	if (PyType_Ready(&Language_Type) < 0)
	{
		Py_DECREF(pModule);
		return NULL;
	}
	Py_INCREF(&Language_Type);
	PyModule_AddObject(pModule, "Language", (PyObject*)&Language_Type);

	// Settings type
	initSettings_Type();
	if (PyType_Ready(&Settings_Type) < 0)
	{
		Py_DECREF(pModule);
		return NULL;
	}
	Py_INCREF(&Settings_Type);
	PyModule_AddObject(pModule, "Settings", (PyObject*)&Settings_Type);

	return pModule;
}

#ifdef __cplusplus
}
#endif
