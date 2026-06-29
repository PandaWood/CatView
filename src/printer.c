/******************************************************************************
 * Filename: printer.c
 * Author  : Peter van der Woude
 * Program : CatView
 * Purpose : printer related routines
 ******************************************************************************/
#include "catview.h"
#include "config_w.h"
#include "tyac.h"
#include <bios.h>
#include <conio.h>
#include <stdio.h>
#include <string.h>

void Results_to_Printer() {
	int Lines = 0, Page = 0, x = 0;
	Record *record;

	StatusBar("Printing...", WHITE, BROWN);
	Print_PageHeader(&Page);

	for (record = Find_Record(1); record != NULL; record = record->next, x++) {
		/* note: 1 * '\n' already in record */
		fprintf(stdprn, "%2d) %s\n", x + 1, record->szRecord);

		/* calculate number of lines used - assuming condensed printing prints approx. 120 across */
		/* this is necessary as records are highly variable (multiple lines) in length */
		/* double spacing */
		Lines += 2 + (int)(strlen(record->szRecord) / 120);

		if (Lines / 2 >= 30) {
			Print_PageHeader(&Page);
			Lines = 0;
		}
	}
	/* eject and restore printer settings */
	fprintf(stdprn, "%c\f", PRN_condensed_off);

	StatusBar("Printing Complete", WHITE, LIGHTMAGENTA);
	kbwait();
}

void Print_PageHeader(int *page) {
	char szUserName[CONFIG_MAX_LEN];

	config_getUserName(szUserName);

	if ((*page)++) {
		fprintf(stdprn, "\f");
	}

	fprintf(stdprn, "%c", PRN_condensed_off);
	fprintf(stdprn, "\rPage %d  %s - %c%cSelective Listing%c%c\n\n",
	        *page, szUserName, PRN_italic_on, PRN_italic_off);
	fprintf(stdprn, "%c", PRN_condensed_on);
}

int Printer_Ready() {
	unsigned PortNum = 0x0;
	unsigned status, abyte = 0;
	status = _bios_printer(_PRINTER_STATUS, PortNum, abyte);

	if (status & 0x08)
		return (FALSE); /* I/O error */
	else if (status & 0x20)
		return (FALSE); /* out of paper */
	else
		return (TRUE); /* printer ready */
}
