////////////////////////////////////////////////////////////////////////////////////////////
// File: menubox_main.cpp
// Purpose: initiate menubox class and member functions to be called from straight 'C' code
// Author: Peter van der Woude
// Updated: November 16th, 1997
////////////////////////////////////////////////////////////////////////////////////////////
#include "menubox.h"
#include <conio.h>
#include <stdio.h>
#include <string.h>

extern "C" void AppendMenu_Main(const char *, char *);

void AppendMenu_Main(const char *szPath, char *szFilename) {
	MenuBox menu(30, 11, YELLOW, GREEN, WHITE, RED, 21, 4);
	char szFilter[255];
	sprintf(szFilter, "%s\\*.txt", szPath);
	menu.DirectoryFill(szFilter);
	strcpy(szFilename, menu.SetFocus());
}
