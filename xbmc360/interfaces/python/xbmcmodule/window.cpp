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

#include "window.h"
#include "winxml.h"
#include "pyutil.h"
#include "action.h"
#include "guilib\GUIButtonControl.h"
#include "guilib\GUICheckMarkControl.h"
#include "guilib\GUIRadioButtonControl.h"
#include "guilib\GUIWindowManager.h"
#include "guilib\GraphicContext.h"
#include "Application.h"
#include "interfaces\python\XBPython.h"

using namespace std;

#define ACTIVE_WINDOW g_windowManager.GetActiveWindow()

#ifdef __cplusplus
extern "C" {
#endif

namespace PYXBMC
{
	extern PyObject* ControlSpin_New(void);

	// used by Dialog to to create a new dialogWindow
	bool Window_CreateNewWindow(Window* pWindow, bool bAsDialog)
	{
		if (pWindow->iWindowId != -1)
		{
			// user specified window id, use this one if it exists
			// It is not possible to capture key presses or button presses
			PyXBMCGUILock();
			pWindow->pWindow = g_windowManager.GetWindow(pWindow->iWindowId);
			PyXBMCGUIUnlock();
			if (!pWindow->pWindow)
			{
				PyErr_SetString(PyExc_ValueError, "Window id does not exist");
				return false;
			}
			pWindow->iOldWindowId = 0;
			pWindow->bModal = false;
			pWindow->iCurrentControlId = 3000;
			pWindow->bIsPythonWindow = false;
		}
		else
		{
			// window id's 13000 - 13100 are reserved for python
			// get first window id that is not in use
			int id = WINDOW_PYTHON_START;
			// if window 13099 is in use it means python can't create more windows
			PyXBMCGUILock();
			if (g_windowManager.GetWindow(WINDOW_PYTHON_END))
			{
				PyXBMCGUIUnlock();
				PyErr_SetString(PyExc_Exception, "maximum number of windows reached");
				return false;
			}
			while (id < WINDOW_PYTHON_END && g_windowManager.GetWindow(id) != NULL) id++;
			PyXBMCGUIUnlock();

			pWindow->iWindowId = id;
			pWindow->iOldWindowId = 0;
			pWindow->bModal = false;
			pWindow->bIsPythonWindow = true;

			if (pWindow->bUsingXML)
			{
				if (bAsDialog)
					pWindow->pWindow = new CGUIPythonWindowXMLDialog(id,pWindow->sXMLFileName,pWindow->sFallBackPath);
				else
					pWindow->pWindow = new CGUIPythonWindowXML(id,pWindow->sXMLFileName,pWindow->sFallBackPath);
				((CGUIPythonWindowXML*)pWindow->pWindow)->SetCallbackWindow((PyObject*)pWindow);
			}
			else
			{
				if (bAsDialog)
					pWindow->pWindow = new CGUIPythonWindowDialog(id);
				else
					pWindow->pWindow = new CGUIPythonWindow(id);
				((CGUIPythonWindow*)pWindow->pWindow)->SetCallbackWindow((PyObject*)pWindow);
			}

			PyXBMCGUILock();
			g_windowManager.Add(pWindow->pWindow);
			PyXBMCGUIUnlock();
		}
		return true;
	}

	/* Searches for a control in Window->vecControls
	 * If we can't find any but the window has the controlId (in case of a not python window)
	 * we create a new control with basic functionality
	 */
	Control* Window_GetControlById(Window* self, int iControlId)
	{
		Control* pControl = NULL;
		CGUIWindow* pWindow = NULL;

		// lock xbmc GUI before accessing data from it
		PyXBMCGUILock();

		pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (!pWindow)
		{
			PyXBMCGUIUnlock();
			return NULL;
		}

		// check if control exists
		CGUIControl* pGUIControl = (CGUIControl*)pWindow->GetControl(iControlId);
		PyXBMCGUIUnlock();
		if (!pGUIControl)
		{
			// control does not exist.
			CStdString error;
			error.Format("Non-Existent Control %d",iControlId);
			PyErr_SetString(PyExc_TypeError, error.c_str());
			return NULL;
		}

		// find in window vector first!!!
		// this saves us from creating a complete new control
		vector<Control*>::iterator it = self->vecControls.begin();
		while (it != self->vecControls.end())
		{
			Control* control = *it;
			if (control->iControlId == iControlId)
			{
				Py_INCREF(control);
				return control;
			}
			else ++it;
		}

		// allocate a new control with a new reference
		CLabelInfo li;
		switch(pGUIControl->GetControlType())
		{
		case CGUIControl::GUICONTROL_BUTTON:
			pControl = (Control*)ControlButton_Type.tp_alloc(&ControlButton_Type, 0);
			new(&((ControlButton*)pControl)->strFont) string();
			new(&((ControlButton*)pControl)->strText) string();
			new(&((ControlButton*)pControl)->strText2) string();
			new(&((ControlButton*)pControl)->strTextureFocus) string();
			new(&((ControlButton*)pControl)->strTextureNoFocus) string();

			li = ((CGUIButtonControl *)pGUIControl)->GetLabelInfo();

			// note: conversion from infocolors -> plain colors here
			((ControlButton*)pControl)->disabledColor = li.disabledColor;
			((ControlButton*)pControl)->focusedColor  = li.focusedColor;
			((ControlButton*)pControl)->textColor  = li.textColor;
			((ControlButton*)pControl)->shadowColor   = li.shadowColor;
			if (li.font) ((ControlButton*)pControl)->strFont = li.font->GetFontName();
			((ControlButton*)pControl)->align = li.align;
			break;
		case CGUIControl::GUICONTROL_CHECKMARK:
			pControl = (Control*)ControlCheckMark_Type.tp_alloc(&ControlCheckMark_Type, 0);
			new(&((ControlCheckMark*)pControl)->strFont) string();
			new(&((ControlCheckMark*)pControl)->strText) string();
			new(&((ControlCheckMark*)pControl)->strTextureFocus) string();
			new(&((ControlCheckMark*)pControl)->strTextureNoFocus) string();

			li = ((CGUICheckMarkControl *)pGUIControl)->GetLabelInfo();

			// note: conversion to plain colors from infocolors.
			((ControlCheckMark*)pControl)->disabledColor = li.disabledColor;
			//((ControlCheckMark*)pControl)->shadowColor = li.shadowColor;
			((ControlCheckMark*)pControl)->textColor  = li.textColor;
			if (li.font) ((ControlCheckMark*)pControl)->strFont = li.font->GetFontName();
			((ControlCheckMark*)pControl)->align = li.align;
			break;
		case CGUIControl::GUICONTROL_LABEL:
			pControl = (Control*)ControlLabel_Type.tp_alloc(&ControlLabel_Type, 0);
			new(&((ControlLabel*)pControl)->strText) string();
			new(&((ControlLabel*)pControl)->strFont) string();
			break;
		case CGUIControl::GUICONTROL_SPIN:
			pControl = (Control*)ControlSpin_Type.tp_alloc(&ControlSpin_Type, 0);
			new(&((ControlSpin*)pControl)->strTextureUp) string();
			new(&((ControlSpin*)pControl)->strTextureDown) string();
			new(&((ControlSpin*)pControl)->strTextureUpFocus) string();
			new(&((ControlSpin*)pControl)->strTextureDownFocus) string();
			break;
		case CGUIControl::GUICONTROL_FADELABEL:
			pControl = (Control*)ControlFadeLabel_Type.tp_alloc(&ControlFadeLabel_Type, 0);
			new(&((ControlFadeLabel*)pControl)->strFont) string();
			new(&((ControlFadeLabel*)pControl)->vecLabels) std::vector<string>();
			break;
		case CGUIControl::GUICONTROL_TEXTBOX:
			pControl = (Control*)ControlTextBox_Type.tp_alloc(&ControlTextBox_Type, 0);
			new(&((ControlTextBox*)pControl)->strFont) string();
			// XBMC-360: ControlTextBox has an extra std::string (strText) compared to xbmc4xbox
			new(&((ControlTextBox*)pControl)->strText) string();
			break;
		case CGUIControl::GUICONTROL_IMAGE:
			pControl = (Control*)ControlImage_Type.tp_alloc(&ControlImage_Type, 0);
			new(&((ControlImage*)pControl)->strFileName) string();
			break;
		case CGUIControl::GUICONTROL_LIST:
			pControl = (Control*)ControlList_Type.tp_alloc(&ControlList_Type, 0);
			new(&((ControlList*)pControl)->strFont) string();
			new(&((ControlList*)pControl)->strTextureButton) string();
			new(&((ControlList*)pControl)->strTextureButtonFocus) string();
			new(&((ControlList*)pControl)->vecItems) std::vector<PYXBMC::ListItem*>();
			// create a python spin control
			((ControlList*)pControl)->pControlSpin = (ControlSpin*)ControlSpin_New();
			break;
		case CGUIControl::GUICONTROL_PROGRESS:
			pControl = (Control*)ControlProgress_Type.tp_alloc(&ControlProgress_Type, 0);
			new(&((ControlProgress*)pControl)->strTextureLeft) string();
			new(&((ControlProgress*)pControl)->strTextureMid) string();
			new(&((ControlProgress*)pControl)->strTextureRight) string();
			new(&((ControlProgress*)pControl)->strTextureBg) string();
			new(&((ControlProgress*)pControl)->strTextureOverlay) string();
			break;
		case CGUIControl::GUICONTAINER_LIST:
		case CGUIControl::GUICONTAINER_WRAPLIST:
		case CGUIControl::GUICONTAINER_FIXEDLIST:
		case CGUIControl::GUICONTAINER_PANEL:
			pControl = (Control*)ControlList_Type.tp_alloc(&ControlList_Type, 0);
			new(&((ControlList*)pControl)->strFont) string();
			new(&((ControlList*)pControl)->strTextureButton) string();
			new(&((ControlList*)pControl)->strTextureButtonFocus) string();
			new(&((ControlList*)pControl)->vecItems) std::vector<PYXBMC::ListItem*>();
			// create a python spin control
			((ControlList*)pControl)->pControlSpin = (ControlSpin*)ControlSpin_New();
			break;
		case CGUIControl::GUICONTROL_GROUP:
			pControl = (Control*)ControlGroup_Type.tp_alloc(&ControlGroup_Type, 0);
			break;
		case CGUIControl::GUICONTROL_RADIO:
			pControl = (Control*)ControlRadioButton_Type.tp_alloc(&ControlRadioButton_Type, 0);
			new(&((ControlRadioButton*)pControl)->strFont) string();
			new(&((ControlRadioButton*)pControl)->strText) string();
			new(&((ControlRadioButton*)pControl)->strTextureFocus) string();
			new(&((ControlRadioButton*)pControl)->strTextureNoFocus) string();
			new(&((ControlRadioButton*)pControl)->strTextureRadioFocus) string();
			new(&((ControlRadioButton*)pControl)->strTextureRadioNoFocus) string();

			li = ((CGUIRadioButtonControl *)pGUIControl)->GetLabelInfo();

			// note: conversion from infocolors -> plain colors here
			((ControlRadioButton*)pControl)->disabledColor = li.disabledColor;
			((ControlRadioButton*)pControl)->focusedColor  = li.focusedColor;
			((ControlRadioButton*)pControl)->textColor  = li.textColor;
			((ControlRadioButton*)pControl)->shadowColor   = li.shadowColor;
			if (li.font) ((ControlRadioButton*)pControl)->strFont = li.font->GetFontName();
			((ControlRadioButton*)pControl)->align = li.align;
			break;
		default:
			break;
		}

		if (!pControl)
		{
			// throw an exeption
			PyErr_SetString(PyExc_Exception, "Unknown control type for python");
			return NULL;
		}

		PyXBMCGUILock();
		Py_INCREF(pControl);
		// we have a valid control here, fill in all the 'Control' data
		pControl->pGUIControl = pGUIControl;
		pControl->iControlId = pGUIControl->GetID();
		pControl->iParentId = self->iWindowId;
		pControl->dwHeight = (int)pGUIControl->GetHeight();
		pControl->dwWidth = (int)pGUIControl->GetWidth();
		pControl->dwPosX = (int)pGUIControl->GetXPosition();
		pControl->dwPosY = (int)pGUIControl->GetYPosition();
		pControl->iControlUp = pGUIControl->GetControlIdUp();
		pControl->iControlDown = pGUIControl->GetControlIdDown();
		pControl->iControlLeft = pGUIControl->GetControlIdLeft();
		pControl->iControlRight = pGUIControl->GetControlIdRight();

		// It got this far so means the control isn't actually in the vector of controls
		// so lets add it to save doing all that next time
		self->vecControls.push_back(pControl);

		PyXBMCGUIUnlock();

		// return the control with increased reference (+1)
		return pControl;
	}

	PyObject* Window_New(PyTypeObject *type, PyObject *args, PyObject *kwds)
	{
		Window *self;

		self = (Window*)type->tp_alloc(type, 0);
		if (!self) return NULL;
		new(&self->sXMLFileName) string();
		new(&self->sFallBackPath) string();
		new(&self->vecControls) std::vector<Control*>();

		self->iWindowId = -1;

		if (!PyArg_ParseTuple(args, (char*)"|i", &self->iWindowId)) return NULL;

		// create new GUIWindow
		if (!Window_CreateNewWindow(self, false))
		{
			// error is already set by Window_CreateNewWindow, just release the memory
			self->vecControls.clear();
			self->vecControls.~vector();
			self->sFallBackPath.~string();
			self->sXMLFileName.~string();
			Py_TYPE(self)->tp_free((PyObject*)self);
			return NULL;
		}

		return (PyObject*)self;
	}

	void Window_Dealloc(Window* self)
	{
		PyXBMCGUILock();
		if (self->bIsPythonWindow)
		{
			// first change to an existing window
			if (ACTIVE_WINDOW == self->iWindowId && !g_application.IsStopping())
			{
				if (g_windowManager.GetWindow(self->iOldWindowId))
				{
					g_windowManager.ActivateWindow(self->iOldWindowId);
				}
				// old window does not exist anymore, switch to home
				else g_windowManager.ActivateWindow(WINDOW_HOME);
			}
			// Free any window properties
			self->pWindow->ClearProperties();
			// free the window's resources and unload it (free all guicontrols)
			self->pWindow->FreeResources(true);
		}
		else
		{
			// BUG:
			// This is an existing window, so no resources are free'd.  Note that
			// THIS WILL FAIL for any controls newly created by python - they will
			// remain after the script ends.  Ideally this would be remedied by
			// a flag in Control that specifies that it was python created - any python
			// created controls could then be removed + free'd from the window.
			// how this works with controlgroups though could be a bit tricky.
		}

		// and free our list of controls
		std::vector<Control*>::iterator it = self->vecControls.begin();
		while (it != self->vecControls.end())
		{
			Control* pControl = *it;
			// initialize control to zero
			pControl->pGUIControl = NULL;
			pControl->iControlId = 0;
			pControl->iParentId = 0;
			Py_DECREF(pControl);
			++it;
		}

		if (self->bIsPythonWindow)
		{
			g_windowManager.Remove(self->pWindow->GetID());
			// XBMC-360: a dialog that is still shown is also in the window manager's
			// dialog list, take it out before the object is deleted
			if (self->pWindow->IsDialog())
				g_windowManager.RemoveDialog(self->pWindow->GetID());
			delete self->pWindow;
		}
		PyXBMCGUIUnlock();
		self->vecControls.clear();
		self->vecControls.~vector();
		self->sFallBackPath.~string();
		self->sXMLFileName.~string();
		Py_TYPE(self)->tp_free((PyObject*)self);
	}

	PyDoc_STRVAR(show__doc__,
		"show() -- Show this window.\n"
		"\n"
		"Shows this window by activating it, calling close() after it wil activate the\n"
		"current window again.\n");

	PyObject* Window_Show(Window *self, PyObject *args)
	{
		if (self->iOldWindowId != self->iWindowId &&
			self->iWindowId != ACTIVE_WINDOW)
			self->iOldWindowId = ACTIVE_WINDOW;

		PyXBMCGUILock();
		// if it's a dialog, we have to activate it a bit different
		if (WindowDialog_Check(self))
			((CGUIPythonWindowDialog*)self->pWindow)->Show();
		else if (WindowXMLDialog_Check(self))
			((CGUIPythonWindowXMLDialog*)self->pWindow)->Show();
		else
			g_windowManager.ActivateWindow(self->iWindowId);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(close__doc__,
		"close() -- Closes this window.\n"
		"\n"
		"Closes this window by activating the old window.\n");

	PyObject* Window_Close(Window *self, PyObject *args)
	{
		self->bModal = false;
		if (self->bIsPythonWindow)
		{
			if (WindowXML_Check(self))
				((CGUIPythonWindowXML*)self->pWindow)->PulseActionEvent();
			else if (WindowXMLDialog_Check(self))
				((CGUIPythonWindowXMLDialog*)self->pWindow)->PulseActionEvent();
			else
				((CGUIPythonWindow*)self->pWindow)->PulseActionEvent();
		}
		PyXBMCGUILock();

		// if it's a dialog, we have to close it a bit different
		if (WindowDialog_Check(self))
			((CGUIPythonWindowDialog*)self->pWindow)->Show(false);
		else if (WindowXMLDialog_Check(self))
			((CGUIPythonWindowXMLDialog*)self->pWindow)->Show(false);
		else
			g_windowManager.ActivateWindow(self->iOldWindowId);
		self->iOldWindowId = 0;

		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(onAction__doc__,
		"onAction(self, Action) -- onAction method.\n"
		"\n"
		"This method will receive all actions that the main program will send\n"
		"to this window.\n"
		"By default, only the PREVIOUS_MENU and NAV_BACK actions are handled.\n"
		"Overwrite this method to let your script handle all actions.\n"
		"Don't forget to capture ACTION_PREVIOUS_MENU or ACTION_NAV_BACK, else the user can't close this window.\n");

	PyObject* Window_OnAction(Window *self, PyObject *args)
	{
		Action* action;
		if (!PyArg_ParseTuple(args, (char*)"O", &action)) return NULL;

		if (action->id == ACTION_PREVIOUS_MENU || action->id == ACTION_NAV_BACK)
		{
			Window_Close(self, args);
		}
		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(doModal__doc__,
		"doModal() -- Display this window until close() is called.\n");

	PyObject* Window_DoModal(Window *self, PyObject *args)
	{
		if (self->bIsPythonWindow)
		{
			self->bModal = true;

			if (self->iWindowId != ACTIVE_WINDOW) Window_Show(self, NULL);

			while (self->bModal && !g_application.IsStopping())
			{
				g_pythonParser.MakePendingCalls();

				Py_BEGIN_ALLOW_THREADS
				if (WindowXML_Check(self))
					((CGUIPythonWindowXML*)self->pWindow)->WaitForActionEvent(INFINITE);
				else if (WindowXMLDialog_Check(self))
					((CGUIPythonWindowXMLDialog*)self->pWindow)->WaitForActionEvent(INFINITE);
				else
					((CGUIPythonWindow*)self->pWindow)->WaitForActionEvent(INFINITE);
				Py_END_ALLOW_THREADS
			}
		}
		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(addControl__doc__,
		"addControl(Control) -- Add a Control to this window.\n");

	PyObject* Window_AddControl(Window *self, PyObject *args)
	{
		CGUIWindow* pWindow = NULL;
		Control* pControl;

		if (!PyArg_ParseTuple(args, (char*)"O", &pControl)) return NULL;
		// type checking, object should be of type Control
		if (!Control_Check(pControl))
		{
			PyErr_SetString(PyExc_TypeError, "Object should be of type Control");
			return NULL;
		}

		if (pControl->iControlId != 0)
		{
			PyErr_SetString(PyExc_ReferenceError, "Control is already used");
			return NULL;
		}

		// lock xbmc GUI before accessing data from it
		PyXBMCGUILock();

		pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (!pWindow)
		{
			PyXBMCGUIUnlock();
			return NULL;
		}

		pControl->iParentId = self->iWindowId;
		// assign control id, if id is already in use, try next id
		do pControl->iControlId = ++self->iCurrentControlId;
		while (pWindow->GetControl(pControl->iControlId));

		PyXBMCGUIUnlock();

		// Control Label
		if (ControlLabel_Check(pControl))
			ControlLabel_Create((ControlLabel*)pControl);

		// Control Fade Label
		else if (ControlFadeLabel_Check(pControl))
			ControlFadeLabel_Create((ControlFadeLabel*)pControl);

		// Control TextBox
		else if (ControlTextBox_Check(pControl))
			ControlTextBox_Create((ControlTextBox*)pControl);

		// Control Button
		else if (ControlButton_Check(pControl))
			ControlButton_Create((ControlButton*)pControl);

		// Control CheckMark
		else if (ControlCheckMark_Check(pControl))
			ControlCheckMark_Create((ControlCheckMark*)pControl);

		// Image
		else if (ControlImage_Check(pControl))
			ControlImage_Create((ControlImage*)pControl);

		// Control List
		else if (ControlList_Check(pControl))
			ControlList_Create((ControlList*)pControl);

		// Control Progress
		else if (ControlProgress_Check(pControl))
			ControlProgress_Create((ControlProgress*)pControl);

		// Control Group
		else if (ControlGroup_Check(pControl))
			ControlGroup_Create((ControlGroup*)pControl);

		// ControlRadioButton
		else if (ControlRadioButton_Check(pControl))
			ControlRadioButton_Create((ControlRadioButton*)pControl);

		//unknown control type to add, should not happen
		else
		{
			PyErr_SetString(PyExc_RuntimeError, "Object is a Control, but can't be added to a window");
			return NULL;
		}

		Py_INCREF(pControl);

		// set default navigation for control
		pControl->iControlUp = pControl->iControlId;
		pControl->iControlDown = pControl->iControlId;
		pControl->iControlLeft = pControl->iControlId;
		pControl->iControlRight = pControl->iControlId;

		pControl->pGUIControl->SetNavigation(pControl->iControlUp,
			pControl->iControlDown, pControl->iControlLeft, pControl->iControlRight);

		PyXBMCGUILock();

		// add control to list and allocate recources for the control
		self->vecControls.push_back(pControl);
		pControl->pGUIControl->AllocResources();
		pWindow->AddControl(pControl->pGUIControl);

		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(getControl__doc__,
		"getControl(controlId) -- Gets the control from this window.\n");

	PyObject* Window_GetControl(Window *self, PyObject *args)
	{
		int iControlId;
		if (!PyArg_ParseTuple(args, (char*)"i", &iControlId)) return NULL;

		return (PyObject*)Window_GetControlById(self, iControlId);
	}

	PyDoc_STRVAR(setFocus__doc__,
		"setFocus(Control) -- Give the supplied control focus.\n");

	PyObject* Window_SetFocus(Window *self, PyObject *args)
	{
		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		Control* pControl;
		if (!PyArg_ParseTuple(args, (char*)"O", &pControl)) return NULL;
		// type checking, object should be of type Control
		if (!Control_Check(pControl))
		{
			PyErr_SetString(PyExc_TypeError, "Object should be of type Control");
			return NULL;
		}

		if (!pWindow->GetControl(pControl->iControlId))
		{
			PyErr_SetString(PyExc_RuntimeError, "Control does not exist in window");
			return NULL;
		}

		PyXBMCGUILock();
		CGUIMessage msg = CGUIMessage(GUI_MSG_SETFOCUS,pControl->iParentId, pControl->iControlId);
		pWindow->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(setFocusId__doc__,
		"setFocusId(ControlId) -- Sets focus to a control based on it's id.\n");

	PyObject* Window_SetFocusId(Window *self, PyObject *args)
	{
		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		int iControlId;
		if (!PyArg_ParseTuple(args, (char*)"i", &iControlId)) return NULL;

		if (!pWindow->GetControl(iControlId))
		{
			PyErr_SetString(PyExc_RuntimeError, "Control does not exist in window");
			return NULL;
		}

		PyXBMCGUILock();
		CGUIMessage msg = CGUIMessage(GUI_MSG_SETFOCUS,self->iWindowId,iControlId);
		pWindow->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(getFocus__doc__,
		"getFocus() -- Returns the control which is focused.\n");

	PyObject* Window_GetFocus(Window *self, PyObject *args)
	{
		int iControlId = -1;
		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		PyXBMCGUILock();
		iControlId = pWindow->GetFocusedControlID();
		PyXBMCGUIUnlock();

		if (iControlId == -1)
		{
			PyErr_SetString(PyExc_RuntimeError, "No control in this window has focus");
			return NULL;
		}

		return (PyObject*)Window_GetControlById(self, iControlId);
	}

	PyDoc_STRVAR(getFocusId__doc__,
		"getFocusId() -- Returns the id of the control which is focused.\n");

	PyObject* Window_GetFocusId(Window *self, PyObject *args)
	{
		int iControlId = -1;
		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		PyXBMCGUILock();
		iControlId = pWindow->GetFocusedControlID();
		PyXBMCGUIUnlock();

		if (iControlId == -1)
		{
			PyErr_SetString(PyExc_RuntimeError, "No control in this window has focus");
			return NULL;
		}

		return PyLong_FromLong((long)iControlId);
	}

	PyDoc_STRVAR(removeControl__doc__,
		"removeControl(Control) -- Removes the control from this window.\n");

	PyObject* Window_RemoveControl(Window *self, PyObject *args)
	{
		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		Control* pControl;
		if (!PyArg_ParseTuple(args, (char*)"O", &pControl)) return NULL;
		// type checking, object should be of type Control
		if (!Control_Check(pControl))
		{
			PyErr_SetString(PyExc_TypeError, "Object should be of type Control");
			return NULL;
		}

		if (!pWindow->GetControl(pControl->iControlId))
		{
			PyErr_SetString(PyExc_RuntimeError, "Control does not exist in window");
			return NULL;
		}

		// delete control from vecControls in window object
		vector<Control*>::iterator it = self->vecControls.begin();
		while (it != self->vecControls.end())
		{
			Control* control = *it;
			if (control->iControlId == pControl->iControlId)
			{
				it = self->vecControls.erase(it);
			}
			else ++it;
		}

		PyXBMCGUILock();

		pWindow->RemoveControl(pControl->pGUIControl);
		pControl->pGUIControl->FreeResources();
		delete pControl->pGUIControl;

		PyXBMCGUIUnlock();

		// initialize control to zero
		pControl->pGUIControl = NULL;
		pControl->iControlId = 0;
		pControl->iParentId = 0;
		Py_DECREF(pControl);

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(getHeight__doc__,
		"getHeight(self) -- Returns the height of this screen.");

	PyObject* Window_GetHeight(Window *self, PyObject *args)
	{
		return PyLong_FromLong(g_graphicsContext.GetHeight());
	}

	PyDoc_STRVAR(getWidth__doc__,
		"getWidth(self) -- Returns the width of this screen.");

	PyObject* Window_GetWidth(Window *self, PyObject *args)
	{
		return PyLong_FromLong(g_graphicsContext.GetWidth());
	}

	PyDoc_STRVAR(getResolution__doc__,
		"getResolution(self) -- Returns the resolution of the screen."
		" The returned value is one of the following:\n"
		"   0 - 1080i      (1920x1080)\n"
		"   1 - 720p       (1280x720)\n"
		"   2 - 480p 4:3   (720x480)\n"
		"   3 - 480p 16:9  (720x480)\n"
		"   4 - NTSC 4:3   (720x480)\n"
		"   5 - NTSC 16:9  (720x480)\n"
		"   6 - PAL 4:3    (720x576)\n"
		"   7 - PAL 16:9   (720x576)\n"
		"   8 - PAL60 4:3  (720x480)\n"
		"   9 - PAL60 16:9 (720x480)\n");

	PyObject* Window_GetResolution(Window *self, PyObject *args)
	{
		return PyLong_FromLong((long)g_graphicsContext.GetVideoResolution());
	}

	PyDoc_STRVAR(setCoordinateResolution__doc__,
		"setCoordinateResolution(self, int resolution) -- Sets the resolution\n"
		"that the coordinates of all controls are defined in.  Allows XBMC\n"
		"to scale control positions and width/heights to whatever resolution\n"
		"XBMC is currently using.\n"
		" resolution is one of the following:\n"
		"   0 - 1080i      (1920x1080)\n"
		"   1 - 720p       (1280x720)\n"
		"   2 - 480p 4:3   (720x480)\n"
		"   3 - 480p 16:9  (720x480)\n"
		"   4 - NTSC 4:3   (720x480)\n"
		"   5 - NTSC 16:9  (720x480)\n"
		"   6 - PAL 4:3    (720x576)\n"
		"   7 - PAL 16:9   (720x576)\n"
		"   8 - PAL60 4:3  (720x480)\n"
		"   9 - PAL60 16:9 (720x480)\n");

	PyObject* Window_SetCoordinateResolution(Window *self, PyObject *args)
	{
		long res;
		if (!PyArg_ParseTuple(args, (char*)"l", &res)) return NULL;

		// the port's RESOLUTION enum names the top mode HDTV_1080p (xbmc4xbox: HDTV_1080i)
		if (res < HDTV_1080p || res > AUTORES)
		{
			PyErr_SetString(PyExc_RuntimeError, "Invalid resolution.");
			return NULL;
		}

		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		pWindow->SetCoordsRes((RESOLUTION)res);

		Py_INCREF(Py_None);
		return Py_None;
	}

	// setProperty() method
	PyDoc_STRVAR(setProperty_win__doc__,
		"setProperty(key, value) -- Sets a window property, similar to an infolabel.\n");

	PyObject* Window_SetProperty(Window *self, PyObject *args, PyObject *kwds)
	{
		static const char *keywords[] = { "key", "value", NULL };
		char *key = NULL;
		PyObject *value = NULL;

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"sO",
			(char**)keywords,
			&key,
			&value))
		{
			return NULL;
		}
		if (!key || !value) return NULL;

		CStdString uText;
		if (!PyXBMCGetUnicodeString(uText, value, 1))
			return NULL;

		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		CStdString lowerKey = key;

		PyXBMCGUILock();
		pWindow->SetProperty(lowerKey.ToLower(), uText);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(getProperty_win__doc__,
		"getProperty(key) -- Returns a window property as a string, similar to an infolabel.\n");

	PyObject* Window_GetProperty(Window *self, PyObject *args, PyObject *kwds)
	{
		static const char *keywords[] = { "key", NULL };
		char *key = NULL;

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"s",
			(char**)keywords,
			&key))
		{
			return NULL;
		}
		if (!key) return NULL;

		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		PyXBMCGUILock();
		CStdString lowerKey = key;
		string value = pWindow->GetProperty(lowerKey.ToLower());
		PyXBMCGUIUnlock();

		return Py_BuildValue((char*)"s", value.c_str());
	}

	PyDoc_STRVAR(clearProperty__doc__,
		"clearProperty(key) -- Clears the specific window property.\n"
		"\n"
		"key            : string - property name.\n"
		"\n"
		"*Note, key is NOT case sensitive. Equivalent to setProperty(key,'')\n"
		"       You can use the above as keywords for arguments and skip certain optional arguments.\n"
		"       Once you use a keyword, all following arguments require the keyword.\n"
		"\n"
		"example:\n"
		"  - win = xbmcgui.Window(xbmcgui.getCurrentWindowId())\n"
		"  - win.clearProperty('Category')\n");

	PyObject* Window_ClearProperty(Window *self, PyObject *args, PyObject *kwds)
	{
		static const char *keywords[] = { "key", NULL };
		char *key = NULL;

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"s",
			(char**)keywords,
			&key))
		{
			return NULL;
		}
		if (!key) return NULL;

		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		PyXBMCGUILock();
		CStdString lowerKey = key;
		pWindow->SetProperty(lowerKey.ToLower(), "");
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(clearProperties__doc__,
		"clearProperties() -- Clears all window properties.\n");

	PyObject* Window_ClearProperties(Window *self, PyObject *args)
	{
		CGUIWindow* pWindow = (CGUIWindow*)g_windowManager.GetWindow(self->iWindowId);
		if (PyXBMCWindowIsNull(pWindow)) return NULL;

		PyXBMCGUILock();
		pWindow->ClearProperties();
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	// onClick callback default (port-only: xbmc4xbox's Window has no onClick, WindowXML scripts override it)
	PyDoc_STRVAR(onClick__doc__,
		"onClick(self, controlId) -- onClick method.\n");
	PyObject* Window_OnClick(Window *self, PyObject *args)
	{
		Py_RETURN_NONE;
	}

	// onFocus callback default (port-only)
	PyDoc_STRVAR(onFocus__doc__,
		"onFocus(self, controlId) -- onFocus method.\n");
	PyObject* Window_OnFocus(Window *self, PyObject *args)
	{
		Py_RETURN_NONE;
	}

	// onInit callback default (port-only)
	PyDoc_STRVAR(onInit__doc__,
		"onInit(self) -- onInit method.\n");
	PyObject* Window_OnInit(Window *self, PyObject *args)
	{
		Py_RETURN_NONE;
	}

	PyMethodDef Window_methods[] = {
		{(char*)"onAction", (PyCFunction)Window_OnAction, METH_VARARGS, onAction__doc__},
		{(char*)"doModal", (PyCFunction)Window_DoModal, METH_VARARGS, doModal__doc__},
		{(char*)"show", (PyCFunction)Window_Show, METH_VARARGS, show__doc__},
		{(char*)"close", (PyCFunction)Window_Close, METH_VARARGS, close__doc__},
		{(char*)"addControl", (PyCFunction)Window_AddControl, METH_VARARGS, addControl__doc__},
		{(char*)"getControl", (PyCFunction)Window_GetControl, METH_VARARGS, getControl__doc__},
		{(char*)"removeControl", (PyCFunction)Window_RemoveControl, METH_VARARGS, removeControl__doc__},
		{(char*)"setFocus", (PyCFunction)Window_SetFocus, METH_VARARGS, setFocus__doc__},
		{(char*)"setFocusId", (PyCFunction)Window_SetFocusId, METH_VARARGS, setFocusId__doc__},
		{(char*)"getFocus", (PyCFunction)Window_GetFocus, METH_VARARGS, getFocus__doc__},
		{(char*)"getFocusId", (PyCFunction)Window_GetFocusId, METH_VARARGS, getFocusId__doc__},
		{(char*)"getHeight", (PyCFunction)Window_GetHeight, METH_VARARGS, getHeight__doc__},
		{(char*)"getWidth", (PyCFunction)Window_GetWidth, METH_VARARGS, getWidth__doc__},
		{(char*)"getResolution", (PyCFunction)Window_GetResolution, METH_VARARGS, getResolution__doc__},
		{(char*)"setCoordinateResolution", (PyCFunction)Window_SetCoordinateResolution, METH_VARARGS, setCoordinateResolution__doc__},
		{(char*)"setProperty", (PyCFunction)Window_SetProperty, METH_VARARGS|METH_KEYWORDS, setProperty_win__doc__},
		{(char*)"getProperty", (PyCFunction)Window_GetProperty, METH_VARARGS|METH_KEYWORDS, getProperty_win__doc__},
		{(char*)"clearProperty", (PyCFunction)Window_ClearProperty, METH_VARARGS|METH_KEYWORDS, clearProperty__doc__},
		{(char*)"clearProperties", (PyCFunction)Window_ClearProperties, METH_VARARGS, clearProperties__doc__},
		{(char*)"onClick", (PyCFunction)Window_OnClick, METH_VARARGS, onClick__doc__},
		{(char*)"onFocus", (PyCFunction)Window_OnFocus, METH_VARARGS, onFocus__doc__},
		{(char*)"onInit", (PyCFunction)Window_OnInit, METH_VARARGS, onInit__doc__},
		{NULL, NULL, 0, NULL}
	};

	PyDoc_STRVAR(window__doc__,
		"Window class.\n"
		"\n"
		"Window([existingWindowId]) -- Create a new Window to draw on.\n"
		"                              Specify an id to use an existing window.\n");

	PyTypeObject Window_Type;

	void initWindow_Type()
	{
		PyXBMCInitializeTypeObject(&Window_Type);

		Window_Type.tp_name = (char*)"xbmcgui.Window";
		Window_Type.tp_basicsize = sizeof(Window);
		Window_Type.tp_dealloc = (destructor)Window_Dealloc;
		Window_Type.tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE;
		Window_Type.tp_doc = window__doc__;
		Window_Type.tp_methods = Window_methods;
		Window_Type.tp_base = 0;
		Window_Type.tp_new = Window_New;
	}

	// xbmc4xbox keeps WindowDialog in dialog.h / dialog.cpp
	PyObject* WindowDialog_New(PyTypeObject *type, PyObject *args, PyObject *kwds)
	{
		WindowDialog *self;

		self = (WindowDialog*)type->tp_alloc(type, 0);
		if (!self) return NULL;

		self->iWindowId = -1;

		if (!PyArg_ParseTuple(args, (char*)"|i", &self->iWindowId)) return NULL;

		// create new GUIWindow
		if (!Window_CreateNewWindow((Window*)self, true))
		{
			// error is already set by Window_CreateNewWindow, just release the memory
			Py_TYPE(self)->tp_free((PyObject*)self);
			return NULL;
		}

		return (PyObject*)self;
	}

	PyDoc_STRVAR(windowDialog__doc__,
		"WindowDialog class.\n"
		"\n"
		"WindowDialog() -- Create a new WindowDialog.\n"
		"                  A WindowDialog is rendered on top of the current window.\n");

	PyTypeObject WindowDialog_Type;

	void initWindowDialog_Type()
	{
		PyXBMCInitializeTypeObject(&WindowDialog_Type);

		WindowDialog_Type.tp_name = (char*)"xbmcgui.WindowDialog";
		WindowDialog_Type.tp_basicsize = sizeof(WindowDialog);
		WindowDialog_Type.tp_dealloc = (destructor)Window_Dealloc;
		WindowDialog_Type.tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE;
		WindowDialog_Type.tp_doc = windowDialog__doc__;
		WindowDialog_Type.tp_methods = Window_methods;
		WindowDialog_Type.tp_base = &Window_Type;
		WindowDialog_Type.tp_new = WindowDialog_New;
	}
}

#ifdef __cplusplus
}
#endif
