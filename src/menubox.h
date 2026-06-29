#ifndef _MENUBOX_H
#define _MENUBOX_H


////////////////////////////////////////////////////////////////////////////////////////////////////
// File: menubox.h
// Purpose: imitate functionality of a windows list/menu box for DOS text-mode
// Author: Peter van der Woude
// Updated: October 10th, 1997
// Usage:
// Call SetFocus() to initiate and draw menubox - SetFocus returns a pointer to the menu item chosen
// DirectoryFill() accepts a filter (eg. "*.txt") - name and extension must be supplied
// Use Add() to add string or string literals to list
// Best usage of SetFocus() is to copy return value into string eg. strcpy(choice, menuobj.SetFocus());
// The SetFocus() function returns a pointer to a const string so pointing directly to it is not
// recommended and behaviour would be undefined. COPY it.
////////////////////////////////////////////////////////////////////////////////////////////////////

#include <constrea.h>
#include <cstring.h>
#include <classlib\arrays.h>

#define DEBUG 1

class MenuBox {
public:
		MenuBox(int, int, int, int, int= YELLOW, int= GREEN, int= 12, int= 23);

		void Add(char *);

		int DirectoryFill(char *extension);

		char *SetFocus();

private:
		TArray <string> MenuItem;
		int Col, Row;
		int Fg, Bg, highFg, highBg;
		int Width, Height;
		int CurrentItem;

		constream menubox;

		void DrawBox();
};

#endif
