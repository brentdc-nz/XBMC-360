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

#include "control.h"
#include "pyutil.h"
#include "guilib\GUITextBox.h"
#include "guilib\GUIFontManager.h"

using namespace std;

#ifdef __cplusplus
extern "C" {
#endif

namespace PYXBMC
{
	extern PyObject* ControlSpin_New(void);

	PyObject* ControlTextBox_New(PyTypeObject *type, PyObject *args, PyObject *kwds)
	{
		static const char *keywords[] = { "x", "y", "width", "height", "font", "textColor", NULL };
		ControlTextBox *self;
		char *cFont = NULL;
		char *cTextColor = NULL;

		self = (ControlTextBox*)type->tp_alloc(type, 0);
		if (!self) return NULL;

		new(&self->strFont) string();
		new(&self->strText) string();

		// parse arguments to constructor
		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"llll|ss",
			(char**)keywords,
			&self->dwPosX,
			&self->dwPosY,
			&self->dwWidth,
			&self->dwHeight,
			&cFont,
			&cTextColor))
		{
			Py_DECREF( self );
			return NULL;
		}

		// set default values if needed
		self->strFont = cFont ? cFont : "font13";

		if (cTextColor) sscanf(cTextColor, "%x", &self->textColor);
		else self->textColor = 0xffffffff;

		return (PyObject*)self;
	}

	void ControlTextBox_Dealloc(ControlTextBox* self)
	{
		//Py_DECREF(self->pControlSpin);
		self->strText.~string();
		self->strFont.~string();
		Py_TYPE(self)->tp_free((PyObject*)self);
	}

	CGUIControl* ControlTextBox_Create(ControlTextBox* pControl)
	{
		// create textbox
		CLabelInfo label;
		label.font = g_fontManager.GetFont(pControl->strFont);
		label.textColor = label.focusedColor = pControl->textColor;

		pControl->pGUIControl = new CGUITextBox(pControl->iParentId, pControl->iControlId,
			(float)pControl->dwPosX, (float)pControl->dwPosY, (float)pControl->dwWidth, (float)pControl->dwHeight,
			label);

		// reset textbox
		CGUIMessage msg(GUI_MSG_LABEL_RESET, pControl->iParentId, pControl->iControlId);
		pControl->pGUIControl->OnMessage(msg);

		return pControl->pGUIControl;
	}

	// SetText() Method
	PyDoc_STRVAR(setText__doc__,
		"setText(text) -- Set's the text for this textbox.\n");

	PyObject* ControlTextBox_SetText(ControlTextBox *self, PyObject *args)
	{
		PyObject *pObjectText;
		string strText;
		if (!PyArg_ParseTuple(args, (char*)"O", &pObjectText))  return NULL;
		if (!PyXBMCGetUnicodeString(strText, pObjectText, 1)) return NULL;

		// create message
		ControlTextBox *pControl = (ControlTextBox*)self;
		CGUIMessage msg(GUI_MSG_LABEL_SET, pControl->iParentId, pControl->iControlId);
		msg.SetLabel(strText);

		// send message
		PyXBMCGUILock();
		if (pControl->pGUIControl) pControl->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();
		self->strText = strText;

		Py_INCREF(Py_None);
		return Py_None;
	}

	// reset() Method
	PyDoc_STRVAR(reset_textbox__doc__,
		"reset() -- Clear's this textbox.\n");

	PyObject* ControlTextBox_Reset(ControlTextBox *self, PyObject *args)
	{
		// create message
		ControlTextBox *pControl = (ControlTextBox*)self;
		CGUIMessage msg(GUI_MSG_LABEL_RESET, pControl->iParentId, pControl->iControlId);

		// send message
		PyXBMCGUILock();
		if (pControl->pGUIControl) pControl->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();
		self->strText.clear();

		Py_INCREF(Py_None);
		return Py_None;
	}

	// scroll() Method
	PyDoc_STRVAR(scroll_textbox__doc__,
		"scroll(position) -- Scrolls to the given position.\n");

	PyObject* ControlTextBox_Scroll(ControlTextBox *self, PyObject *args)
	{
		int position = 0;
		if (!PyArg_ParseTuple(args, (char*)"l", &position))
			return NULL;

		ControlTextBox *pControl = (ControlTextBox*)self;
		if (pControl->pGUIControl)
			static_cast<CGUITextBox*>(pControl->pGUIControl)->Scroll(position);

		Py_INCREF(Py_None);
		return Py_None;
	}

	// getText() Method
	PyDoc_STRVAR(getText__doc__,
		"getText() -- Returns the text value for this textbox.\n");

	PyObject* ControlTextBox_GetText(ControlTextBox *self)
	{
		// XBMC-360: the port's CGUITextBox has no accessor for its text, so the
		// last text given to setText() is kept on the python object for getText()
		return Py_BuildValue((char*)"s", self->strText.c_str());
	}

	PyMethodDef ControlTextBox_methods[] = {
		{(char*)"setText", (PyCFunction)ControlTextBox_SetText, METH_VARARGS, setText__doc__},
		{(char*)"reset", (PyCFunction)ControlTextBox_Reset, METH_VARARGS, reset_textbox__doc__},
		{(char*)"scroll", (PyCFunction)ControlTextBox_Scroll, METH_VARARGS, scroll_textbox__doc__},
		{(char*)"getText", (PyCFunction)ControlTextBox_GetText, METH_NOARGS, getText__doc__},
		{NULL, NULL, 0, NULL}
	};

	PyDoc_STRVAR(controlTextBox__doc__,
		"ControlTextBox class.\n"
		"\n"
		"ControlTextBox(x, y, width, height[, font, textColor])\n");

	PyTypeObject ControlTextBox_Type;

	void initControlTextBox_Type()
	{
		PyXBMCInitializeTypeObject(&ControlTextBox_Type);

		ControlTextBox_Type.tp_name = (char*)"xbmcgui.ControlTextBox";
		ControlTextBox_Type.tp_basicsize = sizeof(ControlTextBox);
		ControlTextBox_Type.tp_dealloc = (destructor)ControlTextBox_Dealloc;
		ControlTextBox_Type.tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE;
		ControlTextBox_Type.tp_doc = controlTextBox__doc__;
		ControlTextBox_Type.tp_methods = ControlTextBox_methods;
		ControlTextBox_Type.tp_base = &Control_Type;
		ControlTextBox_Type.tp_new = ControlTextBox_New;
	}
}

#ifdef __cplusplus
}
#endif
