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
#include "guilib\GUILabelControl.h"
#include "guilib\GUIFontManager.h"

using namespace std;

#ifdef __cplusplus
extern "C" {
#endif

namespace PYXBMC
{
	PyObject* ControlLabel_New(PyTypeObject *type, PyObject *args, PyObject *kwds)
	{
		static const char *keywords[] = {
			"x", "y", "width", "height", "label", "font", "textColor",
			"disabledColor", "alignment", "hasPath", "angle", NULL };

		ControlLabel *self;
		char *cFont = NULL;
		char *cTextColor = NULL;
		char *cDisabledColor = NULL;
		PyObject* pObjectText;
		char bHasPath = false;

		self = (ControlLabel*)type->tp_alloc(type, 0);
		if (!self) return NULL;
		new(&self->strText) string();
		new(&self->strFont) string();

		// set up default values in case they are not supplied
		self->strFont = "font13";
		self->textColor = 0xffffffff;
		self->disabledColor = 0x60ffffff;
		self->align = XBFONT_LEFT;
		self->iAngle = 0;

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"llllO|ssslbl",
			(char**)keywords,
			&self->dwPosX,
			&self->dwPosY,
			&self->dwWidth,
			&self->dwHeight,
			&pObjectText,
			&cFont,
			&cTextColor,
			&cDisabledColor,
			&self->align,
			&bHasPath,
			&self->iAngle))
		{
			Py_DECREF( self );
			return NULL;
		}
		self->bHasPath = (0 != bHasPath);
		if (!PyXBMCGetUnicodeString(self->strText, pObjectText, 5))
		{
			Py_DECREF( self );
			return NULL;
		}

		if (cFont) self->strFont = cFont;
		if (cTextColor) sscanf(cTextColor, "%x", &self->textColor);
		if (cDisabledColor)
		{
			sscanf( cDisabledColor, "%x", &self->disabledColor );
		}

		return (PyObject*)self;
	}

	void ControlLabel_Dealloc(ControlLabel* self)
	{
		self->strText.~string();
		self->strFont.~string();
		Py_TYPE(self)->tp_free((PyObject*)self);
	}

	CGUIControl* ControlLabel_Create(ControlLabel* pControl)
	{
		CLabelInfo label;
		label.font = g_fontManager.GetFont(pControl->strFont);
		label.textColor = label.focusedColor = pControl->textColor;
		label.disabledColor = pControl->disabledColor;
		label.align = pControl->align;
		label.angle = (float)-pControl->iAngle;
		pControl->pGUIControl = new CGUILabelControl(
			pControl->iParentId,
			pControl->iControlId,
			(float)pControl->dwPosX,
			(float)pControl->dwPosY,
			(float)pControl->dwWidth,
			(float)pControl->dwHeight,
			label,
			false,
			pControl->bHasPath);
		((CGUILabelControl *)pControl->pGUIControl)->SetLabel(pControl->strText);
		return pControl->pGUIControl;
	}

	// setLabel() Method
	PyDoc_STRVAR(setLabel_label__doc__,
		"setLabel(label[, font, textColor, disabledColor]) -- Set's text for this label.\n");

	PyObject* ControlLabel_SetLabel(ControlLabel *self, PyObject *args)
	{
		PyObject *pObjectText;

		if (!PyArg_ParseTuple(args, (char*)"O", &pObjectText))  return NULL;
		if (!PyXBMCGetUnicodeString(self->strText, pObjectText, 1)) return NULL;

		ControlLabel *pControl = (ControlLabel*)self;
		CGUIMessage msg(GUI_MSG_LABEL_SET, pControl->iParentId, pControl->iControlId);
		msg.SetLabel(self->strText);

		PyXBMCGUILock();
		if (pControl->pGUIControl) pControl->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	// getLabel() Method
	PyDoc_STRVAR(getLabel_label__doc__,
		"getLabel() -- Returns the text value for this label.\n");

	PyObject* ControlLabel_GetLabel(ControlLabel *self, PyObject *args)
	{
		if (!self->pGUIControl) return NULL;

		PyXBMCGUILock();
		const char *cLabel = self->strText.c_str();
		PyXBMCGUIUnlock();

		return Py_BuildValue((char*)"s", cLabel);
	}

	PyMethodDef ControlLabel_methods[] = {
		{(char*)"getLabel", (PyCFunction)ControlLabel_GetLabel, METH_VARARGS, getLabel_label__doc__},
		{(char*)"setLabel", (PyCFunction)ControlLabel_SetLabel, METH_VARARGS, setLabel_label__doc__},
		{NULL, NULL, 0, NULL}
	};

	PyDoc_STRVAR(controlLabel__doc__,
		"ControlLabel class.\n"
		"\n"
		"ControlLabel(x, y, width, height, label[, font, textColor, disabledColor, alignment, hasPath, angle])\n");

	PyTypeObject ControlLabel_Type;

	void initControlLabel_Type()
	{
		PyXBMCInitializeTypeObject(&ControlLabel_Type);

		ControlLabel_Type.tp_name = (char*)"xbmcgui.ControlLabel";
		ControlLabel_Type.tp_basicsize = sizeof(ControlLabel);
		ControlLabel_Type.tp_dealloc = (destructor)ControlLabel_Dealloc;
		ControlLabel_Type.tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE;
		ControlLabel_Type.tp_doc = controlLabel__doc__;
		ControlLabel_Type.tp_methods = ControlLabel_methods;
		ControlLabel_Type.tp_base = &Control_Type;
		ControlLabel_Type.tp_new = ControlLabel_New;
	}
}

#ifdef __cplusplus
}
#endif
