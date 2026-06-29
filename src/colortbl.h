/*==========================================================
 * Filename: COLORTBL.H
 *
 * Author:   Bradley L. Jones & Gregory L. Guntle
 *
 * Purpose:  Header file for color table definition
 *=========================================================*/
#ifndef __COLORTBL
#define __COLORTBL

/*---------------------*
 * color table         *
 *---------------------*/

typedef int WORD;

struct color_table {
	WORD bg_fcol; /* background */
	WORD bg_bcol;

	WORD fld_prmpt_fcol; /* field prompt */
	WORD fld_prmpt_bcol;

	WORD fld_fcol; /* input field */
	WORD fld_bcol;

	WORD fld_high_fcol; /* highlight character */
	WORD fld_high_bcol;

	WORD ttl_fcol; /* screen title */
	WORD ttl_bcol;

	WORD abar_fcol; /* action bar & bottom */
	WORD abar_bcol;

	WORD menu_fcol; /* menu text */
	WORD menu_bcol;

	WORD menu_high_fcol; /* Highlighted menu line */
	WORD menu_high_bcol;

	WORD err_fcol; /* error */
	WORD err_bcol;

	WORD db_fcol; /* dialog box & msg box */
	WORD db_bcol;

	WORD help_fcol; /* help box colors */
	WORD help_bcol;

	WORD shdw_fcol; /* shadow color */
};

/*------------------------------------------*
 * extern declarations for global variables *
 *------------------------------------------*/

extern struct color_table ct;

#endif
/*=======================================================*
 *                    end of header                      *
 *=======================================================*/
