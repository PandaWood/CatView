/******************************************************************************
 * Filename: search_catalog.c
 * Author  : Peter van der Woude
 * Program : CatView
 * Purpose : Search ASCII (catalogue) files line-by-line and list lines (records)
 *			which contain user-entered keywords - maximum of 3.
 ******************************************************************************/
#include "catview.h"
#include "colortbl.h"
#include "config_w.h"
#include "tyac.h"
#include <conio.h>
#include <ctype.h>
#include <dir.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int BARS_DONE;
extern int CATS_TO_SEARCH;
extern int TOTAL_CATALOGS;
extern struct User keyword[];
extern BOOL Out_Of_Memory;

int Search_Catalog(Catalog **catalog, int chosen) {
	char RecordBuffer[MAX_REC_LENGTH];
	char lookup[3 + 2][256];
	const char *cat_ptr; /* pointer to catalogue file */
	int x = 0, k = 0, CatCount = 0, flag = CS_CONTINUE, Abort = NO, catToSearch = 0;
	int RecsPerPage = 22 / catalog[chosen]->nLines;
	long CurrentPosition;
	FILE *catalog_fp;
	char szCatalogFullPath[CONFIG_MAX_LEN];
	int nCatDirLength = 0;

	Out_Of_Memory = FALSE;

	Initialise_Search(catalog[chosen], lookup);
	Draw_SearchScreen();

	if (catalog[chosen]->bSuperSearch)
		catToSearch = TOTAL_CATALOGS;
	else
		catToSearch = -1;

	// retrieve catalog directory to formulate full path
	config_getCatalogDir(szCatalogFullPath);
	strcat(szCatalogFullPath, "\\");
	nCatDirLength = strlen(szCatalogFullPath);

	/***********************  catalogue search loop ***************************/
	/* cycle through catalogs - only one loop if not supersearch */
	while (catToSearch--) {
		/* clear progress bar area */
		gotoxy(16, 25);
		repeat_char(176, 49, LIGHTRED, BROWN);

		if (catalog[chosen]->bSuperSearch) {
			/* do not supersearch '_' preceded files */
			if (catalog[catToSearch]->bInSuper == FALSE)
				continue;
			else
				Draw_SuperScreen(catalog[catToSearch]->szNameOnly, ++CatCount);
		} else
			catToSearch = chosen;

		// put null terminator at 1 after path name to ensure strcat will concat to that pos
		szCatalogFullPath[nCatDirLength] = '\0';
		strncat(szCatalogFullPath, catalog[catToSearch]->szName, CONFIG_MAX_LEN - nCatDirLength);

		if ((catalog_fp = fopen(szCatalogFullPath, "r")) == NULL) {
			file_not_found(szCatalogFullPath);
			return (0);
		}

		/* BRUTE FORCE SEARCH ALGORITHM */
		/* ********************************************************************************* */
		while (!feof(catalog_fp)) {
			if (!fgets(RecordBuffer, MAX_REC_LENGTH, catalog_fp))
				break;
			cat_ptr = RecordBuffer;

			for (k = 1; flag == CS_CONTINUE; cat_ptr++)
				switch (lookup[k][*cat_ptr]) {
				case 0:
					break;
				case 1:
					if (!strncmpi(keyword[k].text + 1, cat_ptr + 1, keyword[k].length - 1)) {
						if (keyword[++k].length == 0) {
							/* found a match and finished checking keywords */
							if (Add_ToLList(RecordBuffer, catalog[catToSearch])) {
								flag = CS_NEXT_RECORD;
								catalog[chosen]->lMatches++;
							} else {
								catalog[chosen]->lMatches--;
								flag = CS_END_SEARCH;
							}

							if (catalog[chosen]->lMatches <= RecsPerPage)
								PrePrint_Record(catalog[catToSearch], catalog[chosen], CatCount);
						} else
							cat_ptr = RecordBuffer - 1;
					}
					break;

				case ENDLINE:
					flag = CS_NEXT_RECORD;
					break;
				default:
					break;
				}

			/* check position and Abort-status every 1500 records */
			if (++catalog[chosen]->lRecords % 1500 == 0) {
				CurrentPosition = ftell(catalog_fp);
				Update_ProgressBar(catalog[catToSearch]->lSize, CurrentPosition);
				if (kbhit()) {
					box(10, 14, 28, 48, BLANK_BOX, FILL_BOX, RED, RED);
					write_string("SEARCH ABORTED", YELLOW + BLINK, RED, 12, 31);
					Abort = YES;
					Out_Of_Memory = TRUE; /* although not true, has no side effect and prevents draw screen */
					kbwait();             /* from printing 'Total Records' when search was actually incomplete */
					break;
				}
			}

			if (flag == CS_END_SEARCH)
				break;
			else
				flag = CS_CONTINUE;
		} // END of WHILE loop
		/* ********************************************************************************* */
		/* NOTE: use brute-force search as catalogs are not consistent in structure */
		/* NOTE: use fgets() as catalogue records (lines) are of indeterminate length */

		fclose(catalog_fp);
		/* reset progress bar counter */
		BARS_DONE = 0;
		if (Abort == YES || flag == CS_END_SEARCH || catalog[chosen]->bSuperSearch == FALSE)
			break;
	} /* end of file open&search loop */

	if (Out_Of_Memory)
		write_string("                                ", LIGHTGREEN, GREEN, 1, 48);

	/* if search wasn't Aborted, show results */
	if (Abort == NO)
		while (Browse_Results(catalog[chosen]) == P_PRINT_RESULTS && !Out_Of_Memory)
			Get_PrintOption(catalog[chosen]);

	/* free memory used by search results */
	Delete_LList();

	/* clear keywords for next search */
	for (x = 1; x < 4; x++) {
		strcpy(keyword[x].text, NULL);
		keyword[x].length = 0;
	}

	_setcursortype(_SOLIDCURSOR);
	return (CS_CONTINUE);
}

void Initialise_Search(Catalog *catalog, char lookup[][256]) {
	int x;
	/* initialise look-up table */
	for (x = 0; x < 5; x++)
		memset(lookup[x], 0, 256);

	/* set lookup[ASCII char] for 1st letter of each keyword */
	for (x = 1; x < 4; x++) {
		lookup[x][(toupper(keyword[x].text[0]))] = 1;
		lookup[x][(tolower(keyword[x].text[0]))] = 1;
		lookup[x]['\n'] = ENDLINE;
	}

	catalog->lRecords = 0;
	catalog->lMatches = 0;
}

void Draw_SearchScreen() {
	_setcursortype(_NOCURSOR);

	/* draw "searching..." box ***********************************************/
	textbackground(LIGHTGRAY);
	box(7, 9, 28, 48, DOUBLE_BOX, FILL_BOX, BLACK, LIGHTGRAY);
	write_string("Searching...", BLACK, LIGHTGRAY, 8, 33);
	/*************************************************************************/

	gotoxy(1, 25);
	/* completely clear bottom row */
	repeat_char(SPACE, 80, LIGHTGRAY, LIGHTGRAY);

	textcolor(WHITE);
	gotoxy(66, 25);
	cprintf("Matches=");
	/* reset colours for progress bar */
	textcolor(WHITE);
	textbackground(BLACK);
}

void Draw_SuperScreen(char *CatalogName, int CatCount) {
	write_string("                       ", WHITE, LIGHTGRAY, 0, 0); /* clear space */
	gotoxy(1, 1);
	textcolor(BLACK);
	textbackground(LIGHTGRAY);
	cprintf("Searching %d of %d", CatCount, CATS_TO_SEARCH);
	write_string("               ", WHITE, LIGHTGRAY, 24, 0);
	gotoxy(1, 25);
	cprintf("%s", CatalogName);
	textcolor(WHITE);
	textbackground(BLACK);
}
