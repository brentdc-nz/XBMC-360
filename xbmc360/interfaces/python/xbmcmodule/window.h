#pragma once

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

#include "Python.h"
#include "control.h"
#include "action.h"
#include "GUIPythonWindow.h"
#include "GUIPythonWindowXML.h"
#include "GUIPythonWindowDialog.h"
#include "GUIPythonWindowXMLDialog.h"
#include <string>
#include <vector>

// TODO: xbmc4xbox defines these in guilib\Key.h ("WINDOW_ID's from 13000 to 13099 reserved for
// Python"). The port's Key.h only has the comment, so define them here until it is added there.
#ifndef WINDOW_PYTHON_START
#define WINDOW_PYTHON_START 13000
#define WINDOW_PYTHON_END 13099
#endif

#define Window_Check(op) PyObject_TypeCheck(op, &PYXBMC::Window_Type)
#define Window_CheckExact(op) (Py_TYPE(op) == &PYXBMC::Window_Type)

#define WindowXML_Check(op) PyObject_TypeCheck(op, &PYXBMC::WindowXML_Type)
#define WindowXML_CheckExact(op) (Py_TYPE(op) == &PYXBMC::WindowXML_Type)

#define WindowDialog_Check(op) PyObject_TypeCheck(op, &PYXBMC::WindowDialog_Type)
#define WindowDialog_CheckExact(op) (Py_TYPE(op) == &PYXBMC::WindowDialog_Type)

#define WindowXMLDialog_Check(op) PyObject_TypeCheck(op, &PYXBMC::WindowXMLDialog_Type)
#define WindowXMLDialog_CheckExact(op) (Py_TYPE(op) == &PYXBMC::WindowXMLDialog_Type)

#define PyObject_HEAD_XBMC_WINDOW   \
	PyObject_HEAD \
	int iWindowId; \
	int iOldWindowId; \
	int iCurrentControlId; \
	bool bIsPythonWindow; \
	bool bModal; \
	bool bUsingXML; \
	std::string sXMLFileName; \
	std::string sFallBackPath; \
	CGUIWindow* pWindow; \
	std::vector<Control*> vecControls;

#ifdef __cplusplus
extern "C" {
#endif

namespace PYXBMC
{
	typedef struct {
		PyObject_HEAD_XBMC_WINDOW
	} Window;

	// xbmc4xbox declares WindowDialog in dialog.h; the port keeps the WindowDialog type in window.h
	typedef struct {
		PyObject_HEAD_XBMC_WINDOW
	} WindowDialog;

	extern PyMethodDef Window_methods[];
	extern PyTypeObject Window_Type;
	extern PyTypeObject WindowDialog_Type;

	void initWindow_Type();
	void initWindowDialog_Type();

	bool Window_CreateNewWindow(Window* pWindow, bool bAsDialog);
	void Window_Dealloc(Window* self);
}

#ifdef __cplusplus
}
#endif
