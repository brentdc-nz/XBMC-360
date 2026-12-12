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
#include "guilib\GUIListContainer.h"
#include "guilib\GUIFontManager.h"
#include "guilib\GUILabel.h"

using namespace std;

#ifdef __cplusplus
extern "C" {
#endif

namespace PYXBMC
{
	extern PyObject* ControlSpin_New(void);

	PyObject* ControlList_New(PyTypeObject *type, PyObject *args, PyObject *kwds)
	{
		static const char *keywords[] = {
			"x", "y", "width", "height", "font",
			"textColor", "buttonTexture", "buttonFocusTexture",
			// maintain order of above items for backward compatibility
			"selectedColor",
			"imageWidth", "imageHeight",
			"itemTextXOffset", "itemTextYOffset",
			"itemHeight", "space", "alignmentY", NULL };//"shadowColor", NULL };
		ControlList *self;
		char *cFont = NULL;
		char *cTextColor = NULL;
		char *cSelectedColor = NULL;
		char *cTextureButton = NULL;
		char *cTextureButtonFocus = NULL;
		//char* cShadowColor = NULL;
		self = (ControlList*)type->tp_alloc(type, 0);
		if (!self) return NULL;
		new(&self->strFont) string();
		new(&self->strTextureButton) string();
		new(&self->strTextureButtonFocus) string();
		new(&self->vecItems) std::vector<PYXBMC::ListItem*>();

		// create a python spin control
		self->pControlSpin = (ControlSpin*)ControlSpin_New();
		if (!self->pControlSpin)
		{
			Py_DECREF( self );
			return NULL;
		}

		// initialize default values
		self->strFont = "font13";
		self->textColor = 0xe0f0f0f0;
		self->selectedColor = 0xffffffff;
		self->imageHeight = 10;
		self->imageWidth = 10;
		self->itemHeight = 27;
		self->space = 2;
		self->itemTextOffsetX = CONTROL_TEXT_OFFSET_X;
		self->itemTextOffsetY = CONTROL_TEXT_OFFSET_Y;
		self->alignmentY = XBFONT_CENTER_Y;
		//self->shadowColor = NULL;

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"llll|ssssslllllll",//s",
			(char**)keywords,
			&self->dwPosX,
			&self->dwPosY,
			&self->dwWidth,
			&self->dwHeight,
			&cFont,
			&cTextColor,
			&cTextureButton,
			&cTextureButtonFocus,
			&cSelectedColor,
			&self->imageWidth,
			&self->imageHeight,
			&self->itemTextOffsetX,
			&self->itemTextOffsetY,
			&self->itemHeight,
			&self->space,
			&self->alignmentY//,
			))//&cShadowColor))
		{
			Py_DECREF( self );
			return NULL;
		}

		// set specified values
		if (cFont) self->strFont = cFont;
		if (cTextColor)
		{
			sscanf( cTextColor, "%x", &self->textColor );
		}
		if (cSelectedColor)
		{
			sscanf( cSelectedColor, "%x", &self->selectedColor );
		}
		//if (cShadowColor) sscanf( cShadowColor, "%x", &self->shadowColor );

		self->strTextureButton = cTextureButton ? cTextureButton :
			PyXBMCGetDefaultImage((char*)"listcontrol", (char*)"texturenofocus", (char*)"list-nofocus.png");
		self->strTextureButtonFocus = cTextureButtonFocus ? cTextureButtonFocus :
			PyXBMCGetDefaultImage((char*)"listcontrol", (char*)"texturefocus", (char*)"list-focus.png");

		// default values for spin control
		self->pControlSpin->dwPosX = self->dwWidth - 35;
		self->pControlSpin->dwPosY = self->dwHeight - 15;

		return (PyObject*)self;
	}

	void ControlList_Dealloc(ControlList* self)
	{
		// conditionally delete spincontrol
		Py_XDECREF(self->pControlSpin);

		// delete all ListItem from vector
		vector<ListItem*>::iterator it = self->vecItems.begin();
		while (it != self->vecItems.end())
		{
			ListItem* pListItem = *it;
			Py_DECREF(pListItem);
			++it;
		}
		self->vecItems.clear();
		self->vecItems.~vector();

		self->strFont.~string();
		self->strTextureButton.~string();
		self->strTextureButtonFocus.~string();

		Py_TYPE(self)->tp_free((PyObject*)self);
	}

	CGUIControl* ControlList_Create(ControlList* pControl)
	{
		CLabelInfo label;
		label.align = pControl->alignmentY;
		label.font = g_fontManager.GetFont(pControl->strFont);
		label.textColor = label.focusedColor = pControl->textColor;
		//label.shadowColor = pControl->shadowColor;
		label.selectedColor = pControl->selectedColor;
		label.offsetX = (float)pControl->itemTextOffsetX;
		label.offsetY = (float)pControl->itemTextOffsetY;
		// Second label should have the same font, alignment, and colours as the first, but
		// the offsets should be 0.
		CLabelInfo label2 = label;
		label2.offsetX = label2.offsetY = 0;
		label2.align |= XBFONT_RIGHT;

		pControl->pGUIControl = new CGUIListContainer(
			pControl->iParentId,
			pControl->iControlId,
			(float)pControl->dwPosX,
			(float)pControl->dwPosY,
			(float)pControl->dwWidth,
			(float)pControl->dwHeight - pControl->pControlSpin->dwHeight - 5,
			label, label2,
			(CStdString)pControl->strTextureButton,
			(CStdString)pControl->strTextureButtonFocus,
			(float)pControl->itemHeight,
			(float)pControl->imageWidth, (float)pControl->imageHeight,
			(float)pControl->space);

		return pControl->pGUIControl;
	}

	/*
	 * ControlList_AddItem
	 * (string label) / (ListItem)
	 * ListItem is added to vector
	 * For a string we create a new ListItem and add it to the vector
	 */
	PyDoc_STRVAR(addItem__doc__,
		"addItem(item) -- Add a new item to this list control.\n"
		"\n"
		"item               : string, unicode or ListItem - item to add.\n");

	PyObject* ControlList_AddItem(ControlList *self, PyObject *args)
	{
		PyObject *pObject;
		if (!PyArg_ParseTuple(args, (char*)"O", &pObject))  return NULL;

		ListItem* pListItem = NULL;
		if (ListItem_CheckExact(pObject))
		{
			// object is a listitem
			pListItem = (ListItem*)pObject;
			Py_INCREF(pListItem);
		}
		else
		{
			string strText;
			// object is probably a text item
			if (!PyXBMCGetUnicodeString(strText, pObject, 1)) return NULL;
			// object is a unicode string now, create a new ListItem
			pListItem = ListItem_FromString(strText);
		}

		// add item to objects vector
		self->vecItems.push_back(pListItem);

		// construct a CFileItemList to pass 'em on to the list
		CFileItemList items;
		for (unsigned int i = 0; i < self->vecItems.size(); i++)
			items.Add(self->vecItems[i]->item);

		CGUIMessage msg(GUI_MSG_LABEL_BIND, self->iParentId, self->iControlId, 0, 0, &items);

		// send message
		PyXBMCGUILock();
		if (self->pGUIControl) self->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyDoc_STRVAR(addItems__doc__,
		"addItems(items) -- Adds a list of listitems or strings to this list control.\n");

	PyObject* ControlList_AddItems(ControlList *self, PyObject *args, PyObject *kwds)
	{
		PyObject *pList = NULL;
		static const char *keywords[] = { "items", NULL };

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"O",
			(char**)keywords,
			&pList) || pList == NULL || !PyObject_TypeCheck(pList, &PyList_Type))
		{
			PyErr_SetString(PyExc_TypeError, "Object should be of type List");
			return NULL;
		}

		CFileItemList items;
		for (int item = 0; item < PyList_Size(pList); item++)
		{
			PyObject *pItem = PyList_GetItem(pList, item);

			ListItem* pListItem = NULL;
			if (ListItem_CheckExact(pItem))
			{
				// object is a listitem
				pListItem = (ListItem*)pItem;
				Py_INCREF(pListItem);
			}
			else
			{
				string strText;
				// object is probably a text item
				if (!PyXBMCGetUnicodeString(strText, pItem, 1)) return NULL;
				// object is a unicode string now, create a new ListItem
				pListItem = ListItem_FromString(strText);
			}

			// add item to objects vector
			self->vecItems.push_back(pListItem);
			items.Add(pListItem->item);
		}

		// create message
		CGUIMessage msg(GUI_MSG_LABEL_BIND, self->iParentId, self->iControlId, 0, 0, &items);

		// send message
		PyXBMCGUILock();
		if (self->pGUIControl) self->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();


		Py_INCREF(Py_None);
		return Py_None;
	}

	/*
	* ControlList_SelectItem(int item)
	* Select an item by index
	*/
	PyDoc_STRVAR(selectItem__doc__,
		"selectItem(item) -- Select an item by index number.\n");

	PyObject* ControlList_SelectItem(ControlList *self, PyObject *args)
	{
		long itemIndex;

		if (!PyArg_ParseTuple(args, (char*)"l", &itemIndex)) return NULL;

		// create message
		CGUIMessage msg(GUI_MSG_ITEM_SELECT, self->iParentId, self->iControlId, itemIndex);

		// send message
		PyXBMCGUILock();
		if (self->pGUIControl) self->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_INCREF(Py_None);
		return Py_None;
	}

	// removeItem() method
	PyDoc_STRVAR(removeItem__doc__,
		"removeItem(index) -- Remove an item by index number.\n");

	PyObject* ControlList_RemoveItem(ControlList *self, PyObject *args)
	{
		int iIndex;
		if (!PyArg_ParseTuple(args, (char*)"i", &iIndex)) return NULL;

		if (iIndex < 0 || iIndex >= (int)self->vecItems.size())
		{
			PyErr_SetString(PyExc_IndexError, "index out of range");
			return NULL;
		}

		Py_XDECREF(self->vecItems[iIndex]);
		self->vecItems.erase(self->vecItems.begin() + iIndex);

		// construct a CFileItemList of the remaining items to pass 'em on to the list
		CFileItemList items;
		for (unsigned int i = 0; i < self->vecItems.size(); i++)
			items.Add(self->vecItems[i]->item);

		CGUIMessage msg(GUI_MSG_LABEL_BIND, self->iParentId, self->iControlId, 0, 0, &items);

		// send message
		PyXBMCGUILock();
		if (self->pGUIControl) self->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();

		Py_RETURN_NONE;
	}

	// reset() method
	PyDoc_STRVAR(reset_list__doc__,
		"reset() -- Clear all ListItems in this control list.\n");

	PyObject* ControlList_Reset(ControlList *self, PyObject *args)
	{
		// create message
		ControlList *pControl = (ControlList*)self;
		CGUIMessage msg(GUI_MSG_LABEL_RESET, pControl->iParentId, pControl->iControlId);

		// send message
		PyXBMCGUILock();
		if (pControl->pGUIControl) pControl->pGUIControl->OnMessage(msg);
		PyXBMCGUIUnlock();

		// delete all items from vector
		// delete all ListItem from vector
		vector<ListItem*>::iterator it = self->vecItems.begin();
		while (it != self->vecItems.end())
		{
			ListItem* pListItem = *it;
			Py_DECREF(pListItem);
			++it;
		}
		self->vecItems.clear();

		Py_INCREF(Py_None);
		return Py_None;
	}

	// getSpinControl() method
	PyDoc_STRVAR(getSpinControl__doc__,
		"getSpinControl() -- Returns the associated ControlSpin object.\n");

	PyObject* ControlList_GetSpinControl(ControlList *self, PyObject *args)
	{
		Py_INCREF(self->pControlSpin);
		return (PyObject*)self->pControlSpin;
	}

	// setImageDimensions() method
	PyDoc_STRVAR(setImageDimensions__doc__,
		"setImageDimensions(imageWidth, imageHeight) -- Sets the width/height of items icon or thumbnail.\n"
		"\n"
		"imageWidth         : [opt] integer - width of items icon or thumbnail.\n"
		"imageHeight        : [opt] integer - height of items icon or thumbnail.\n"
		"\n"
		"example:\n"
		"  - cList.setImageDimensions(18, 18)\n");

	PyObject* ControlList_SetImageDimensions(ControlList *self, PyObject *args)
	{
		if (!PyArg_ParseTuple(args, (char*)"ll", &self->imageWidth, &self->imageHeight))
		{
			return NULL;
		}

		/*
		PyXBMCGUILock();
		if (self->pGUIControl)
		{
			CGUIListControl* pListControl = (CGUIListControl*) self->pGUIControl;
			pListControl->SetImageDimensions((float)self->dwImageWidth, (float)self->dwImageHeight );
		}
		PyXBMCGUIUnlock();
		*/
		Py_INCREF(Py_None);
		return Py_None;
	}

	// setItemHeight() method
	PyDoc_STRVAR(setItemHeight__doc__,
		"setItemHeight(itemHeight) -- Sets the height of items.\n"
		"\n"
		"itemHeight         : integer - height of items.\n"
		"\n"
		"example:\n"
		"  - cList.setItemHeight(25)\n");

	PyObject* ControlList_SetItemHeight(ControlList *self, PyObject *args)
	{
		if (!PyArg_ParseTuple(args, (char*)"l", &self->itemHeight)) return NULL;

		/*
		PyXBMCGUILock();
		if (self->pGUIControl)
		{
			CGUIListControl* pListControl = (CGUIListControl*) self->pGUIControl;
			pListControl->SetItemHeight((float)self->dwItemHeight);
		}
		PyXBMCGUIUnlock();
		*/
		Py_INCREF(Py_None);
		return Py_None;
	}


	// setPageControlVisible() method
	PyDoc_STRVAR(setPageControlVisible__doc__,
		"setPageControlVisible(visible) -- Sets the spin control's visible/hidden state.\n"
		"\n"
		"visible            : boolean - True=visible / False=hidden.\n"
		"\n"
		"example:\n"
		"  - cList.setPageControlVisible(True)\n");

	PyObject* ControlList_SetPageControlVisible(ControlList *self, PyObject *args)
	{
		char isOn = true;

		if (!PyArg_ParseTuple(args, (char*)"b", &isOn)) return NULL;

		/*
		PyXBMCGUILock();
		if (self->pGUIControl)
		{
			((CGUIListControl*)self->pGUIControl)->SetPageControlVisible((bool)isOn );
		}
		PyXBMCGUIUnlock();
		*/

		Py_INCREF(Py_None);
		return Py_None;
	}

	// setSpace() method
	PyDoc_STRVAR(setSpace__doc__,
		"setSpace(space) -- Set's the space between items.\n"
		"\n"
		"space              : [opt] integer - space between items.\n"
		"\n"
		"example:\n"
		"  - cList.setSpace(5)\n");

	PyObject* ControlList_SetSpace(ControlList *self, PyObject *args)
	{
		if (!PyArg_ParseTuple(args, (char*)"l", &self->space)) return NULL;

		/*
		PyXBMCGUILock();
		if (self->pGUIControl)
		{
			CGUIListControl* pListControl = (CGUIListControl*) self->pGUIControl;
			pListControl->SetSpaceBetweenItems((float)self->dwSpace);
		}
		PyXBMCGUIUnlock();
		*/

		Py_INCREF(Py_None);
		return Py_None;
	}

	// getSelectedPosition() method
	PyDoc_STRVAR(getSelectedPosition__doc__,
		"getSelectedPosition() -- Returns the position of the selected item as an integer.\n");

	PyObject* ControlList_GetSelectedPosition(ControlList *self, PyObject *args)
	{
		// create message
		ControlList *pControl = (ControlList*)self;
		CGUIMessage msg(GUI_MSG_ITEM_SELECTED, pControl->iParentId, pControl->iControlId);
		long pos = -1;

		// send message
		PyXBMCGUILock();
		if ((self->vecItems.size() > 0) && pControl->pGUIControl)
		{
			pControl->pGUIControl->OnMessage(msg);
			pos = msg.GetParam1();
		}
		PyXBMCGUIUnlock();

		return Py_BuildValue((char*)"l", pos);
	}

	// getSelectedItem() method
	PyDoc_STRVAR(getSelectedItem__doc__,
		"getSelectedItem() -- Returns the selected item as a ListItem object.\n");

	PyObject* ControlList_GetSelectedItem(ControlList *self, PyObject *args)
	{
		// create message
		ControlList *pControl = (ControlList*)self;
		CGUIMessage msg(GUI_MSG_ITEM_SELECTED, pControl->iParentId, pControl->iControlId);
		PyObject* pListItem = Py_None;

		// send message
		PyXBMCGUILock();
		if ((self->vecItems.size() > 0) && pControl->pGUIControl)
		{
			pControl->pGUIControl->OnMessage(msg);
			pListItem = (PyObject*)self->vecItems[msg.GetParam1()];
		}
		PyXBMCGUIUnlock();

		Py_INCREF(pListItem);
		return pListItem;
	}

	// size() method
	PyDoc_STRVAR(size_list__doc__,
		"size() -- Returns the total number of items in this list control as an integer.\n");

	PyObject* ControlList_Size(ControlList *self, PyObject *args)
	{
		return Py_BuildValue((char*)"l", self->vecItems.size());
	}

	// getItemHeight() Method
	PyDoc_STRVAR(getItemHeight__doc__,
		"getItemHeight() -- Returns the control's current item height as an integer.\n");

	PyObject* ControlList_GetItemHeight(ControlList *self, PyObject *args)
	{
		return Py_BuildValue((char*)"l", self->itemHeight);
	}

	// getSpace() Method
	PyDoc_STRVAR(getSpace__doc__,
		"getSpace() -- Returns the control's space between items as an integer.\n");

	PyObject* ControlList_GetSpace(ControlList *self, PyObject *args)
	{
		return Py_BuildValue((char*)"l", self->space);
	}

	// getListItem() method
	PyDoc_STRVAR(getListItem__doc__,
		"getListItem(index) -- Returns a given ListItem in this List.\n");

	PyObject* ControlList_GetListItem(ControlList *self, PyObject *args)
	{
		int iPos = -1;
		if (!PyArg_ParseTuple(args, (char*)"i", &iPos)) return NULL;

		if (iPos < 0 || iPos >= (int)self->vecItems.size())
		{
			PyErr_SetString(PyExc_ValueError, "Index out of range");
			return NULL;
		}

		PyObject* pListItem = (PyObject*)self->vecItems[iPos];

		Py_INCREF(pListItem);
		return pListItem;
	}

	PyDoc_STRVAR(setStaticContent__doc__,
		"setStaticContent(items) -- Fills a static list with a list of listitems.\n"
		"\n"
		"items                : List - list of listitems to add.\n"
		"\n"
		"*Note, You can use the above as keywords for arguments.\n"
		"\n"
		"example:\n"
		"  - cList.setStaticContent(items=listitems)\n");

	PyObject* ControlList_SetStaticContent(ControlList *self, PyObject *args, PyObject *kwds)
	{
		PyObject *pList = NULL;
		static const char *keywords[] = { "items", NULL };

		if (!PyArg_ParseTupleAndKeywords(
			args,
			kwds,
			(char*)"O",
			(char**)keywords,
			&pList) || pList == NULL || !PyObject_TypeCheck(pList, &PyList_Type))
		{
			PyErr_SetString(PyExc_TypeError, "Object should be of type List");
			return NULL;
		}

		vector<CGUIListItemPtr> items;

		for (int item = 0; item < PyList_Size(pList); item++)
		{
			PyObject *pItem = PyList_GetItem(pList, item);
			if (!ListItem_CheckExact(pItem))
			{
				PyErr_SetString(PyExc_TypeError, "Only ListItems can be passed");
				return NULL;
			}
			// object is a listitem, and we set m_idpeth to 0 as this
			// is used as the visibility condition for the item in the list
			ListItem *listItem = (ListItem*)pItem;
			listItem->item->m_idepth = 0;

			items.push_back((CFileItemPtr &)listItem->item);
		}
		// set static list
		if (self->pGUIControl)
			((CGUIBaseContainer *)self->pGUIControl)->SetStaticContent(items);

		Py_INCREF(Py_None);
		return Py_None;
	}

	PyMethodDef ControlList_methods[] = {
		{(char*)"addItem", (PyCFunction)ControlList_AddItem, METH_VARARGS, addItem__doc__},
		{(char*)"addItems", (PyCFunction)ControlList_AddItems, METH_VARARGS|METH_KEYWORDS, addItems__doc__},
		{(char*)"selectItem", (PyCFunction)ControlList_SelectItem, METH_VARARGS,  selectItem__doc__},
		{(char*)"removeItem", (PyCFunction)ControlList_RemoveItem, METH_VARARGS, removeItem__doc__},
		{(char*)"reset", (PyCFunction)ControlList_Reset, METH_VARARGS, reset_list__doc__},
		{(char*)"getSpinControl", (PyCFunction)ControlList_GetSpinControl, METH_VARARGS, getSpinControl__doc__},
		{(char*)"getSelectedPosition", (PyCFunction)ControlList_GetSelectedPosition, METH_VARARGS, getSelectedPosition__doc__},
		{(char*)"getSelectedItem", (PyCFunction)ControlList_GetSelectedItem, METH_VARARGS, getSelectedItem__doc__},
		{(char*)"setImageDimensions", (PyCFunction)ControlList_SetImageDimensions, METH_VARARGS, setImageDimensions__doc__},
		{(char*)"setItemHeight", (PyCFunction)ControlList_SetItemHeight, METH_VARARGS, setItemHeight__doc__},
		{(char*)"setSpace", (PyCFunction)ControlList_SetSpace, METH_VARARGS, setSpace__doc__},
		{(char*)"setPageControlVisible", (PyCFunction)ControlList_SetPageControlVisible, METH_VARARGS, setPageControlVisible__doc__},
		{(char*)"size", (PyCFunction)ControlList_Size, METH_VARARGS, size_list__doc__},
		{(char*)"getItemHeight", (PyCFunction)ControlList_GetItemHeight, METH_VARARGS, getItemHeight__doc__},
		{(char*)"getSpace", (PyCFunction)ControlList_GetSpace, METH_VARARGS, getSpace__doc__},
		{(char*)"getListItem", (PyCFunction)ControlList_GetListItem, METH_VARARGS, getListItem__doc__},
		{(char*)"setStaticContent", (PyCFunction)ControlList_SetStaticContent, METH_VARARGS|METH_KEYWORDS, setStaticContent__doc__},
		{NULL, NULL, 0, NULL}
	};

	PyDoc_STRVAR(controlList__doc__,
		"ControlList class.\n"
		"\n"
		"ControlList(x, y, width, height[, font, textColor, buttonTexture, buttonFocusTexture,\n"
		"            selectedColor, imageWidth, imageHeight, itemTextXOffset, itemTextYOffset,\n"
		"            itemHeight, space, alignmentY])\n");

	PyTypeObject ControlList_Type;

	void initControlList_Type()
	{
		PyXBMCInitializeTypeObject(&ControlList_Type);

		ControlList_Type.tp_name = (char*)"xbmcgui.ControlList";
		ControlList_Type.tp_basicsize = sizeof(ControlList);
		ControlList_Type.tp_dealloc = (destructor)ControlList_Dealloc;
		ControlList_Type.tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE;
		ControlList_Type.tp_doc = controlList__doc__;
		ControlList_Type.tp_methods = ControlList_methods;
		ControlList_Type.tp_base = &Control_Type;
		ControlList_Type.tp_new = ControlList_New;
	}
}

#ifdef __cplusplus
}
#endif
