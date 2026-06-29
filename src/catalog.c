/******************************************************************************
 * Filename: catalog.c
 * Author  : Peter van der Woude
 * Program : CatView
 * Purpose : Catalog file related routines
 ******************************************************************************/
void initialize_colour_table(void);

#include "catview.h"
#include "colortbl.h"
#include "config_w.h"
#include "tyac.h"
#include <conio.h>
#include <dir.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// #define EXTRA_CONFIRM

extern char *CatalogMenu_1[];
extern char *CatalogMenu_2[];
extern int BARS_DONE;
extern int TOTAL_CATALOGS;
extern int CATS_TO_SEARCH;

/* referenced in menu.c */
int MenuHighlight = TRUE;

int Choose_Catalog() {
	int MenuExitKey = RT_ARROW, menu_sel = 0, flag = 1;
	int ItemsMenu_1 = 0, ItemsMenu_2 = 0;
	char menu_exit_keys[] = {ENTER_KEY, ESC_KEY, LT_ARROW, RT_ARROW};

	Draw_MenuScreen();

	if (TOTAL_CATALOGS <= 20)
		ItemsMenu_1 = TOTAL_CATALOGS;
	else {
		ItemsMenu_1 = 20;
		ItemsMenu_2 = TOTAL_CATALOGS - 20;
	}

	if (TOTAL_CATALOGS < 1) {
		message_NoCatalogs();
		getkbhit();
		return (USER_EXIT);
	}

	/* loop between menus if needed */
	while (MenuExitKey != ESC_KEY && MenuExitKey != ENTER_KEY) {
		/* draw menu 1*/
		MenuExitKey = DisplayMenuEx(4, 12, DOUBLE_BOX, CatalogMenu_1, ItemsMenu_1 * 2,
		                            menu_exit_keys, &menu_sel, NO_LR_ARROW, SHADOW);
		flag = 1;
		if (MenuExitKey == ESC_KEY || MenuExitKey == ENTER_KEY)
			break;

		/* draw menu 2 if needed */
		else if ((MenuExitKey == RT_ARROW && TOTAL_CATALOGS >= 20) || (MenuExitKey == LT_ARROW && TOTAL_CATALOGS >= 20)) {
			MenuHighlight = TRUE;
			MenuExitKey = DisplayMenuEx(4, 25, DOUBLE_BOX, CatalogMenu_2, ItemsMenu_2 * 2,
			                            menu_exit_keys, &menu_sel, NO_LR_ARROW, SHADOW);
			flag = 2;
			MenuHighlight = TRUE;
		}
	}

	/* the need to press multiple Esc keys can cause an unintended quit -
	/* this confirmation prompt was requested by Zephyr Music */
	if (MenuExitKey == ESC_KEY) {
		if (config_getConfirmQuit()) {
			if (Confirm_Quit())
				return (USER_EXIT);
			else
				return (USER_SELECT_CATALOG);
		} else {
			return (USER_EXIT);
		}
	}

	/* adjust menu selection for menu 2 */
	if (ItemsMenu_2 && flag == 2)
		menu_sel += 20;

	/* return catalog selected */
	return (menu_sel - 1);
}

/* catalogue selection screen */
void Draw_MenuScreen() {
	int Draw;
	char szCatalogDir[CONFIG_MAX_LEN];
	char CatPicture[][40] = {
	    "   (\"`-'-\")___..--''\"`-._",
	    "	`6_ 6  )   `-.  (     ).`-.__.`)",
	    "	(_Y_.)'  ._   )  `._ `. ``-..-'",
	    " _.. `--'_..-_/  /--'_.' ,'",
	    "(il),-''  (li),'  ((!.-'"};
	initialize_colour_table();

	clear_screen(BLUE, BLUE);
	gotoxy(1, 1);
	repeat_char(32, 80, GREEN, GREEN);
	/* Draw left justified margin */
	grid(0, 24, 0, 5, BLUE, BLACK, 3);

	gotoxy(1, 1);
	textcolor(LIGHTGREEN);
	textbackground(GREEN);
	cprintf("CatView %.*f", VERSION_PRECISION, VERSION);
	write_string("by Peter van der Woude", LIGHTBLUE, BLUE, 21, 39);
	write_string("Copyright (c) 1996-99", LIGHTBLUE, BLUE, 22, 39);
	write_string("<ESC = Quit>", LIGHTGREEN, BLUE, 23, 68);
	write_string("C a t V i e w", LIGHTGREEN, BLUE, 8, 42);
	write_string("<Catalogues>", YELLOW, GREEN, 2, 10);

	if (TOTAL_CATALOGS > 20)
		write_string("(Press right-arrow for catalogs numbered 21-40)", LIGHTGRAY, BLUE, 1, 31);

	/* Draw cat picture */
	for (Draw = 0; Draw < 5; Draw++) {
		write_string(CatPicture[Draw], LIGHTGREEN, BLUE, 15 + Draw, 33);
	}

	// write catalog directory details
	config_getCatalogDir(szCatalogDir);

	// don't bother printing if it's just ".\" or similar
	if (strlen(szCatalogDir) > 2) {
		write_string("Directory: ", LIGHTGRAY, BLUE, 24, 6);
		write_string(strupr(szCatalogDir), LIGHTGRAY, BLUE, 24, 17);
	}
}

void Sort_Catalogs(Catalog **catalog, int count) {
	int a, b;
	Catalog *temp_ptr;

	for (a = 1; a < count; ++a)
		for (b = count - 1; b >= a; --b)
			if (strcmp(catalog[b - 1]->szName, catalog[b]->szName) > 0) {
				temp_ptr = catalog[b - 1];
				catalog[b - 1] = catalog[b];
				catalog[b] = temp_ptr;
			}
}

void Get_FileInfo(Catalog **catalog) {
	char CatText[MAX_REC_LENGTH];
	int Width, LongestRecord, x, z;
	int nCatDirLength = 0;
	FILE *stream;

	char szCatalogPath[CONFIG_MAX_LEN];
	config_getCatalogDir(szCatalogPath);

	strcat(szCatalogPath, "\\");
	nCatDirLength = strlen(szCatalogPath);

	printf("\nC a t V i e w\nRetrieving catalogue file information...\n");
	for (x = 0; catalog[x] && x < TOTAL_CATALOGS; x++) {
		Width = LongestRecord = 0;

		gotoxy(1, x + 4);
		/* print name and status to screen */
		printf("\n%-12s...", catalog[x]->szName);

		szCatalogPath[nCatDirLength] = '\0';
		strncat(szCatalogPath, catalog[x]->szName, CONFIG_MAX_LEN - nCatDirLength);

		if ((stream = fopen(szCatalogPath, "r")) == NULL)
			continue;

		/* fill file-date structure */
		getftime(fileno(stream), &catalog[x]->Date);

		/* ensure file is a catalogue file and determine number of lines it requires */
		/* Check length of first 200 records. omit \n */
		for (z = 0; z <= 200 && !feof(stream); z++) {
			fgets(CatText, MAX_REC_LENGTH, stream); /* i.e length <= MAX_REC_LENGTH-20 characters per '\n' */
			Width = strlen(CatText) - 1;
			if (Width > LongestRecord)
				LongestRecord = Width;
		}
		fclose(stream);

		/* adjust number of lines allocated to each record for viewing */
		if (LongestRecord > MAX_REC_LENGTH - 10 ||
		    LongestRecord <= 0) { /* < 0 caters for possibility of integer wrap-around */
			catalog[x]->bIncompatible = TRUE;
			printf("Catalogue incompatible");
			continue;
		} else if (LongestRecord >= 290)
			catalog[x]->nLines = 5 + 1;

		else if (LongestRecord >= 210)
			catalog[x]->nLines = 4 + 1;

		else if (LongestRecord >= 130)
			catalog[x]->nLines = 3 + 1;

		else if (LongestRecord >= 70)
			catalog[x]->nLines = 2 + 1;
		else
			catalog[x]->nLines = 1 + 1;

		printf("OK");
		/* check if file has been scanned for injudicious musical abbreviations ie. "CatFiRed" */
		/* if not (and if not underscored for ommission) then call CatFiRe code (previously spawned) */
		if (config_getDoFindReplace() && catalog[x]->bInSuper) {
			if (Detect_CatFiRed(szCatalogPath) == NOT_CATFIRED) {
				CatFiRe_Catalog(szCatalogPath, catalog[x]->szName);
				clear_screen(LIGHTGRAY, BLACK);
			}
		}
	} /* end of for loop */
}

int Detect_CatFiRed(char *CatalogName) {
	char first7Chars[8];
	char last7Chars[8];
	FILE *stream;

	if ((stream = fopen(CatalogName, "r")) == NULL) {
		file_not_found(CatalogName);
		fprintf(stderr, "CatView cannot open a file that was previously opened: '%s'", CatalogName);
		getch();
		return (IS_CATFIRED);
	} /* file already opened successfully to get here - very unlikely/unusual */

	/* check first and last 7 letters of file */
	fread(first7Chars, 7, sizeof(char), stream);
	fseek(stream, -7, SEEK_END);
	fread(last7Chars, 7, sizeof(char), stream);
	/* this is a fix to read a file as "not to be catfired" if last letters = "CatView" */

	fclose(stream);
	first7Chars[7] = last7Chars[7] = '\0';

	if (!strcmp(first7Chars, "CatView") || !strcmp(last7Chars, "CatView"))
		return (IS_CATFIRED);
	else
		return (NOT_CATFIRED);
}

void Rename_csvFiles() {
	char RenameTo[13];
	int nDone;
	struct ffblk catDir;
	char szCatalogDir[CONFIG_MAX_LEN];

	config_getCatalogDir(szCatalogDir);
	strcat(szCatalogDir, "\\*.csv");

	/* automate process of renaming .csv files (current directory) which are  */
	/* ASCII format anyway; War/Chap and PMA supply catalogs in this format */

	nDone = findfirst(szCatalogDir, &catDir, 0);
	while (!nDone) {
		strcpy(RenameTo, catDir.ff_name);
		strcpy(RenameTo + strlen(RenameTo) - 3, "txt");
		rename(catDir.ff_name, RenameTo);
		nDone = findnext(&catDir);
	}
}

void Detect_CatalogFiles(Catalog **catalog) {
	int x, done;
	struct ffblk ffCatalog;
	char szCatalogDir[CONFIG_MAX_LEN];

	config_getCatalogDir(szCatalogDir);
	strcat(szCatalogDir, "\\*.txt");

	/* copy catalog names (extension 'txt') into array of Catalog structures */

	done = findfirst(szCatalogDir, &ffCatalog, 0);
	for (x = 0; !done && x < CAT_MAX; x++) {
		if ((catalog[x] = (Catalog *)calloc(1, sizeof(Catalog))) == NULL)
			OutOfMemory();

		/* transfer information to catalog structures */
		strcpy(catalog[x]->szName, ffCatalog.ff_name);
		strncpy(catalog[x]->szNameOnly, ffCatalog.ff_name, strlen(ffCatalog.ff_name) - 4);
		catalog[x]->szNameOnly[8] = '\0';
		catalog[x]->lSize = ffCatalog.ff_fsize;

		if (catalog[x]->szName[0] != '_') {
			catalog[x]->bInSuper = TRUE;
			CATS_TO_SEARCH++;
		} else
			catalog[x]->nLines = SUPER_LINES;

		done = findnext(&ffCatalog); /* checks in current directory */
	}

	TOTAL_CATALOGS = (CATS_TO_SEARCH > 1) ? x + 1 : x;

	/* add super-search option if more than 1 catalog */
	if (CATS_TO_SEARCH > 1 && TOTAL_CATALOGS < CAT_MAX) {
		if ((catalog[TOTAL_CATALOGS - 1] = (Catalog *)calloc(1, sizeof(Catalog))) == NULL)
			OutOfMemory();
		else {
			strcpy(catalog[TOTAL_CATALOGS - 1]->szName, "__ALL__.txt");
			strcpy(catalog[TOTAL_CATALOGS - 1]->szNameOnly, "__ALL__");
			catalog[TOTAL_CATALOGS - 1]->bInSuper = FALSE;
			catalog[TOTAL_CATALOGS - 1]->bSuperSearch = TRUE;
			catalog[TOTAL_CATALOGS - 1]->nLines = SUPER_LINES;
		}
	}

	while (++x < CAT_MAX) /* ensure remainder of pointers are nulled */
		catalog[x] = NULL;
}

void Prepare_Menu_1(Catalog **catalog) {
	/* copy catalogs into menu arrays */
	/* necessary for the setup requirements of the display_menu function */
	int y, z;

	/* copy items for first menu */
	for (y = 0, z = 0; y < 20 && catalog[y]; y++) { /* record */
		if ((CatalogMenu_1[z] = (char *)malloc(strlen(catalog[y]->szName) + 1)) == NULL)
			OutOfMemory();
		else
			strcpy(CatalogMenu_1[z], catalog[y]->szName);

		CatalogMenu_1[z++][strlen(catalog[y]->szName) - 4] = '\0'; /* remove ".txt" */

		/* mnemonic - (every 2nd array element) not used but required for display_menu() */
		if ((CatalogMenu_1[z] = (char *)malloc(2)) == NULL)
			OutOfMemory();
		else
			strcpy(CatalogMenu_1[z++], "x");
	}
}

void Prepare_Menu_2(Catalog **catalog) {
	int y, z;

	/* copy items for catalog for 2nd menu (only used if more than 20 catalogs) */
	for (y = 0, z = 0; y <= TOTAL_CATALOGS - 1 - 20 && catalog[y + 20]; y++) { /* record */
		if ((CatalogMenu_2[z] = (char *)malloc(strlen(catalog[y + 20]->szName) + 1)) == NULL)
			OutOfMemory();
		else
			strcpy(CatalogMenu_2[z], catalog[y + 20]->szName);

		CatalogMenu_2[z++][strlen(catalog[y + 20]->szName) - 4] = '\0'; /* remove ".txt" */

		/* mnemonic - not used in CatView*/
		if ((CatalogMenu_2[z] = (char *)malloc(2)) == NULL)
			OutOfMemory();
		else
			strcpy(CatalogMenu_2[z++], "x");
	}
}
