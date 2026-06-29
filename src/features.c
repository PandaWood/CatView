#include "tyac.h"
#include "catview.h"
#include "colortbl.h"
#include "config_w.h"
#include <conio.h>
#include <stdlib.h>

extern char *CatalogMenu_1[];          /* max no. of catalogs*2 (mnemonics for each cat */
extern char *CatalogMenu_2[];
extern int BARS_DONE;


void Update_ProgressBar(long file_length, long file_position)
{
	int total_bars, bars_to_print, x, percentage;
	percentage = ( (float)file_position / file_length) * 100;

	total_bars = percentage / 2;
	bars_to_print = total_bars - BARS_DONE;
	gotoxy(16 + BARS_DONE, 25);
	for (x=0; x<bars_to_print; x++)
    	cprintf("%c", SPACE);

	gotoxy(16,25);
	cprintf("%2d%%", percentage);

	BARS_DONE += bars_to_print;
}


void CleanUp(Catalog **catalog)
{
	int x = 0;
	while (catalog[x])
		free (catalog[x++]);
	x = 0;
	while(CatalogMenu_1[x])
		free (CatalogMenu_1[x++]);
	x = 0;
	while(CatalogMenu_2[x])
		free (CatalogMenu_2[x++]);

    config_Destroy();

   clear_screen(LIGHTGRAY, BLACK);
   _setcursortype(_SOLIDCURSOR);
}


/* function to replace getch ensures extended keys are ignored when pausing */
void getkbhit()
{
	if (!getch())
    	getch();
}


void initialize_colour_table()
{
	ct.bg_fcol = YELLOW;
	ct.bg_bcol = BLUE;

	ct.fld_prmpt_fcol = WHITE;
	ct.fld_prmpt_bcol = BLUE;

	ct.fld_fcol = WHITE;
	ct.fld_bcol = BLUE;

	ct.fld_high_fcol = YELLOW;
	ct.fld_high_bcol = BLUE;

	ct.ttl_fcol = WHITE;
	ct.ttl_bcol = BLUE;

	ct.abar_fcol = YELLOW;
	ct.abar_bcol = GREEN;

	ct.menu_fcol = WHITE;
	ct.menu_bcol = GREEN;

	ct.menu_high_fcol = WHITE;
	ct.menu_high_bcol = LIGHTRED;

	ct.err_fcol = YELLOW;
	ct.err_bcol = RED;

	ct.db_fcol = WHITE;
	ct.db_bcol = BROWN;

	ct.help_fcol = YELLOW;
	ct.help_bcol = GREEN;

	ct.shdw_fcol = BLACK;
}
