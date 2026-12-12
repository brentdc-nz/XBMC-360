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

#include "PythonPlayer.h"
#include "interfaces/python/XBPython.h"

CPythonPlayer::CPythonPlayer()
{
	pCallback = NULL;
}

CPythonPlayer::~CPythonPlayer(void)
{
	g_pythonParser.UnregisterPythonPlayerCallBack(this);
}

void CPythonPlayer::OnPlayBackStarted()
{
	Py_INCREF(pCallback);
	g_pythonParser.AddPendingCall(Py_XBMC_Event_OnPlayBackStarted, pCallback);
	g_pythonParser.PulseGlobalEvent();
}

void CPythonPlayer::OnPlayBackEnded()
{
	Py_INCREF(pCallback);
	g_pythonParser.AddPendingCall(Py_XBMC_Event_OnPlayBackEnded, pCallback);
	g_pythonParser.PulseGlobalEvent();
}

void CPythonPlayer::OnPlayBackStopped()
{
	Py_INCREF(pCallback);
	g_pythonParser.AddPendingCall(Py_XBMC_Event_OnPlayBackStopped, pCallback);
	g_pythonParser.PulseGlobalEvent();
}

void CPythonPlayer::OnPlayBackPaused()
{
	Py_INCREF(pCallback);
	g_pythonParser.AddPendingCall(Py_XBMC_Event_OnPlayBackPaused, pCallback);
	g_pythonParser.PulseGlobalEvent();
}

void CPythonPlayer::OnPlayBackResumed()
{
	Py_INCREF(pCallback);
	g_pythonParser.AddPendingCall(Py_XBMC_Event_OnPlayBackResumed, pCallback);
	g_pythonParser.PulseGlobalEvent();
}

void CPythonPlayer::SetCallback(PyObject *object)
{
	pCallback = object;
	g_pythonParser.RegisterPythonPlayerCallBack(this);
}

/*
 * called from python library!
 */
int Py_XBMC_Event_OnPlayBackStarted(void* playerObject)
{
	if (playerObject != NULL)
		PyObject_CallMethod((PyObject*)playerObject, (char*)"onPlayBackStarted", NULL);
	Py_DECREF((PyObject*)playerObject);
	return 0;
}

int Py_XBMC_Event_OnPlayBackEnded(void* playerObject)
{
	if (playerObject != NULL)
		PyObject_CallMethod((PyObject*)playerObject, (char*)"onPlayBackEnded", NULL);
	Py_DECREF((PyObject*)playerObject);
	return 0;
}

int Py_XBMC_Event_OnPlayBackStopped(void* playerObject)
{
	if (playerObject != NULL)
		PyObject_CallMethod((PyObject*)playerObject, (char*)"onPlayBackStopped", NULL);
	Py_DECREF((PyObject*)playerObject);
	return 0;
}

int Py_XBMC_Event_OnPlayBackPaused(void* playerObject)
{
	if (playerObject != NULL)
		PyObject_CallMethod((PyObject*)playerObject, (char*)"onPlayBackPaused", NULL);
	Py_DECREF((PyObject*)playerObject);
	return 0;
}

int Py_XBMC_Event_OnPlayBackResumed(void* playerObject)
{
	if (playerObject != NULL)
		PyObject_CallMethod((PyObject*)playerObject, (char*)"onPlayBackResumed", NULL);
	Py_DECREF((PyObject*)playerObject);
	return 0;
}
