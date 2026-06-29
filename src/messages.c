#include "calendar.h"
#include "catview.h"
#include "colortbl.h"
#include "config_w.h"
#include "tyac.h"
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <string.h>

int CatFiRe_Main(char *, char *);

extern struct User keyword[];

void display_message(char *message, int colour) {
	int Centre;
	char szUserName[CONFIG_MAX_LEN];

	config_getUserName(szUserName);

	clear_screen(BLUE, BLUE);
	Centre = 40 - (strlen(message) / 2);
	_setcursortype(_NOCURSOR);
	textcolor(LIGHTCYAN);
	textbackground(MAGENTA);

	if (!strcmp(message, "about")) {
		box(10, 21, 9, 70, DOUBLE_BOX, FILL_BOX, BLACK, MAGENTA);
		gotoxy(31, 12);
		textcolor(LIGHTCYAN);
		textbackground(MAGENTA);
		cprintf("CatView version %.*f", VERSION_PRECISION, VERSION);
		write_string("by Peter van der Woude", LIGHTMAGENTA, MAGENTA, 13, 29);
		write_string("   CatView Systems    ", LIGHTCYAN, MAGENTA, 15, 29);
		write_string(" Copyright (c) 1996-99", LIGHTMAGENTA, MAGENTA, 17, 29);
		write_string("This product is licensed to:", BLACK, MAGENTA, 18, 26);
		write_string(szUserName, WHITE, MAGENTA, 20, 40 - (strlen(szUserName) / 2));

		Main_DisplayCalendar();
	} else {
		write_string(message, colour, RED, 11, Centre);
		getkbhit();
	}
	_setcursortype(_SOLIDCURSOR);
}

void file_not_found(char *filename) {
	clear_screen(WHITE, BLUE);
	grid(13, 15, 21, 56, BLACK, BLUE, 2);
	box(12, 14, 23, 58, SINGLE_BOX, FILL_BOX, YELLOW, RED);
	textcolor(WHITE);
	textbackground(RED);
	gotoxy(12, 29);
	cprintf("Cannot open '%s'", filename);
	getkbhit();
}

void Catalog_Incompatible(char *CatalogName) {
	char message[80];

	_setcursortype(_NOCURSOR);
	clear_screen(BLUE, BLUE);

	sprintf(message, "The catalogue file '%s' is not ASCII or not a valid catalogue file", CatalogName);
	write_string(message, YELLOW, RED, 2, 0);
	write_string("To facilitate searching by CatView, a catalogue requires:", WHITE, BLUE, 5, 0);
	write_string("1.	ASCII format compatibility", WHITE, BLUE, 7, 0);
	write_string("2.	Maximum of 400 characters per record", WHITE, BLUE, 8, 0);

	write_string("Possible remedies:", YELLOW, BLUE, 10, 0);
	write_string("Check the file using a standard text word-processor such as Notepad, as some", LIGHTGRAY, BLUE, 12, 0);
	write_string("catalogs contain explanatory/introductory text which should be erased.", LIGHTGRAY, BLUE, 13, 0);
	write_string("If this file had an extension of .doc when received, try loading into a word", LIGHTGRAY, BLUE, 15, 0);
	write_string("processor such as 'WordPad' and select 'save as text' on the file menu.", LIGHTGRAY, BLUE, 16, 0);

	write_string("This catalogue will still be searched when selecting __ALL__. Please remove", WHITE, BLUE, 19, 0);
	write_string("file if not in ASCII format ie. strange characters appear when opened in", WHITE, BLUE, 20, 0);
	write_string("'Notepad'.", WHITE, BLUE, 21, 0);
	write_string("Press any key to continue...", GREEN, BLUE, 24, 27);

	getkbhit();
	_setcursortype(_SOLIDCURSOR);
}

void CatFiRe_Catalog(char *szCatalogPath, char *szCatalogName) {
	char ch;
	int i, j;
	FILE *stream;

	clear_screen(BLUE, BLUE);
	textcolor(LIGHTCYAN);
	textbackground(BLUE);
	for (i = 8; i < 20; i += 11) {
		gotoxy(6, i);
		/* draw top and bottom borders */
		for (j = 0; j < 70; j++)
			putch(196);
	}

	textcolor(LIGHTCYAN);
	textbackground(BLUE);
	gotoxy(6, 7);
	cprintf("CatView has detected a new catalog file: ");
	textcolor(YELLOW);
	cprintf("%s", szCatalogName);
	textcolor(WHITE);
	gotoxy(9, 10);
	cprintf("CatView will now prepare this catalogue by replacing words as");
	gotoxy(9, 11);
	cprintf("specified in the Find&Replace dictionary file (.frd).");
	gotoxy(9, 12);
	cprintf("See the section 'CatFiRe' in 'readme.wri' for more information");
	gotoxy(13, 15);
	textcolor(LIGHTGREEN);
	cprintf("Press ENTER to proceed");
	gotoxy(45, 15);
	textcolor(RED);
	cprintf("ESC to make no changes");
	textcolor(LIGHTGRAY);
	textbackground(BLACK);

	ch = getch();
	if (ch == ENTER_KEY) {
		textbackground(BLACK);
		for (i = 0; i < 4; i++) {
			/* draw black screen area */
			gotoxy(8, 14 + i);
			for (j = 0; j < 66; j++)
				putch(' ');
		}
		gotoxy(1, 13);

		CatFiRe_Main(szCatalogPath, szCatalogName);

		gotoxy(32, 20);
		textcolor(BLUE);
		textbackground(CYAN);
		cprintf("Press any key...");
		getkbhit();
	} else {
		if ((stream = fopen(szCatalogPath, "a")) == NULL) {
			gotoxy(32, 20);
			textcolor(YELLOW);
			textbackground(RED);
			cprintf("Cannot open file %s. Press any key...", szCatalogName);
			getkbhit();
			return;
		}

		fprintf(stream, "\nThis file is not to be 'CatFired' by CatView");
		fclose(stream);
	}
}

void OutOfMemory() {
	display_message("DOS memory limit exceeded during basic operations "
	                "- CatView will now exit",
	                YELLOW + BLINK);
	getch();
	exit(1);
}

void InputError() {
	int x;
	write_string("Invalid input - all keywords must be sequential "
	             "(in order)",
	             YELLOW, LIGHTRED, 12, 10);
	_setcursortype(_NOCURSOR);
	sound(100);
	delay(300);
	nosound();
	if (!getch())
		getch();
	_setcursortype(_SOLIDCURSOR);

	/* re-initialise keywords */
	for (x = 0; x < 5; x++) {
		strcpy(keyword[x].text, NULL);
		keyword[x].length = 0;
	}
}

void StatusBar(char *message, int fcolour, int bcolour) {
	gotoxy(1, 25);
	repeat_char(SPACE, 80, bcolour, bcolour);
	/* centre text */
	write_string(message, fcolour, bcolour, 24, 40 - (strlen(message) / 2));
}

BOOL Confirm_Quit() {
	char choice;
	clear_screen(WHITE, BLUE);
	grid(14, 18, 16, 62, BLACK, BLUE, 2);
	box(13, 17, 18, 63, SINGLE_BOX, FILL_BOX, YELLOW, GREEN);
	write_string("Confirm quit", WHITE, GREEN, 13, 34);
	write_string("Press 'Esc' to quit, any other key to return", BLACK, GREEN, 15, 19);
	if (!(choice = getch()))
		choice = getch();
	return (choice == ESC_KEY) ? TRUE : FALSE;
}

void message_NoCatalogs() {
	char szCatalogDir[CONFIG_MAX_LEN];

	config_getCatalogDir(szCatalogDir);

	write_string("No catalogs in ", YELLOW + BLINK, RED, 24, 6);
	write_string(strupr(szCatalogDir), YELLOW + BLINK, RED, 24, 21);

	write_string("Ensure catalog directory is valid DOS path (folders 8 character MAX)",
	             LIGHTGRAY, BLUE, 4, 6);

	write_string("If a directory is longer than 8 characters, DOS-truncate it ->",
	             LIGHTGRAY, BLUE, 5, 6);
	write_string("eg. d:\\morecatalogs = d:\\moreca~1",
	             LIGHTGRAY, BLUE, 6, 6);
	write_string("To specify a different directory to use for catalogue files, edit the ",
	             LIGHTGRAY, BLUE, 8, 6);
	write_string("configuration file 'catview.cfg' located in your CatView directory.",
	             LIGHTGRAY, BLUE, 9, 6);
}
