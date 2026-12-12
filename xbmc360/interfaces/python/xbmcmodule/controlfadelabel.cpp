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
#include "guilib\GUIFadeLabelControl.h"
#include "guilib\GUIFontManager.h"

using namespace std;

#ifdef __cplusplus
extern "C" {
#endif

namespace PYXBMC
{
	PyObject* ControlFadeLabel_New(PyTypeObject *type,
		PyObject *args,
		PyObject *kwds )
	{
		static const char *keywords[] = {
			"x", "y", "width", "height", "font", "textColor", "alignment", NULL };

		ControlFadeLabel *self;
		char *cFont = NULL;
		char *cTextColor = NULL;

		self = (ControlFadeLabel*)type->tp_alloc(type, 0);
		if (!self) return NULL;
		new(&self->strFont) string();
		new(&self->vecLabels) std::vector<string>();

		// set up default values in case they are not supplied
		self->strFont = "font13";
		self->textColor = 0xffffffff;
		self->align = XBFONT_LEFT;

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"llll|ssl",
			(char**)keywords,
			&self->dwPosX,
			&self->dwPosY,
			&self->dwWidth,
			&self->dwHeight,
			&cFont,
			&cTextColor,
			&self->align ))
		{
			Py_DECREF( self );
			return NULL;
		}

		if (cFont) self->strFont = cFont;
		if (cTextColor) sscanf(cTextColor, "%x", &self->textColor);

		self->pGUIControl = NULL;

		return (PyObject*)self;
	}

	void ControlFadeLabel_Dealloc(Control* self)
	{
		ControlFadeLabel *pControl = (ControlFadeLabel*)self;
		pControl->vecLabels.clear();
		pControl->vecLabels.~vector();
		pControl->strFont.~string();
		Py_TYPE(self)->tp_free((PyObject*)self);
	}

	CGUIControl* ControlFadeLabel_Create(ControlFadeLabel* pControl)
	{
		CLabelInfo label;
		label.font = g_fontManager.GetFont(pControl->strFont);
		label.textColor = label.focusedColor = pControl->textColor;
		label.align = pControl->align;
		pControl->pGUIControl = new CGUIFadeLabelControl(
			pControl->iParentId,
			pControl->iControlId,
			(float)pControl->dwPosX,
			(float)pControl->dwPosY,
			(float)pControl->dwWidth,
			(float)pControl->dwHeight,
			label,
			true,
			0,
			true);

		CGUIMessage msg(GUI_MSG_LABEL_RESET, pControl->iParentId, pControl->iControlId);
		pControl->pGUIControl->OnMessage(msg);

		return pControl->pGUIControl;
	}

	// addLabel() Method
	PyDoc_STRVAR(addLabel__doc__,
		"addLabel(label) -- Add a label to this control for scrolling.\n");

	PyObject* ControlFadeLabel_AddLabel(ControlFadeLabel *self, PyObject *args)
	{
		PyObject *pObjectText;
		string strText;

		if (!PyArg_ParseTuple(args, (char*)"O", &pObjectText))   return NULL;
		if (!PyXBMCGetUnicodeString(strText, pObjectText, 1)) return NULL;

		ControlFadeLabel *pControl = (ControlFadeLabel*)self;
		CGUIMessage msg(GUI_MSG_LABEL_ADD, pControl->iParentId, pControl->iControlId);
		msg.SetLabel(strText);

		PyXBMCGUILock();
		if (pControl->pGUIControl) pControl->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	// reset() Method
	PyDoc_STRVAR(reset_fadelabel__doc__,
		"reset() -- Clear this fade label.\n");

	PyObject* ControlFadeLabel_Reset(ControlFadeLabel *self, PyObject *args)
	{
		ControlFadeLabel *pControl = (ControlFadeLabel*)self;
		CGUIMessage msg(GUI_MSG_LABEL_RESET, pControl->iParentId, pControl->iControlId);

		pControl->vecLabels.clear();
		PyXBMCGUILock();
		if (pControl->pGUIControl) pControl->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyMethodDef ControlFadeLabel_methods[] = {
		{(char*)"addLabel", (PyCFunction)ControlFadeLabel_AddLabel, METH_VARARGS, addLabel__doc__},
		{(char*)"reset", (PyCFunction)ControlFadeLabel_Reset, METH_VARARGS, reset_fadelabel__doc__},
		{NULL, NULL, 0, NULL}
	};

	PyDoc_STRVAR(controlFadeLabel__doc__,
		"ControlFadeLabel class.\n"
		"\n"
		"ControlFadeLabel(x, y, width, height[, font, textColor, alignment])\n");

	PyTypeObject ControlFadeLabel_Type;

	void initControlFadeLabel_Type()
	{
		PyXBMCInitializeTypeObject(&ControlFadeLabel_Type);

		ControlFadeLabel_Type.tp_name = (char*)"xbmcgui.ControlFadeLabel";
		ControlFadeLabel_Type.tp_basicsize = sizeof(ControlFadeLabel);
		ControlFadeLabel_Type.tp_dealloc = (destructor)ControlFadeLabel_Dealloc;
		ControlFadeLabel_Type.tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE;
		ControlFadeLabel_Type.tp_doc = controlFadeLabel__doc__;
		ControlFadeLabel_Type.tp_methods = ControlFadeLabel_methods;
		ControlFadeLabel_Type.tp_base = &Control_Type;
		ControlFadeLabel_Type.tp_new = ControlFadeLabel_New;
	}
}

#ifdef __cplusplus
}
#endif
