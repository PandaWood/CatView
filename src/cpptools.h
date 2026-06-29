#ifndef _CPPTOOLS_H
#define _CPPTOOLS_H

#include <stdio.h>  /* for def of FILE */
#include <cstring.h>

/* DOS and BIOS Interrupts */
#define BIOS_VIDEO       0x10
#define BIOS_KEY         0x16
#define DOS_FUNCTION     0x21

/* BIOS used to set scrolling direction */
#define SCROLL_UP        0x07
#define SCROLL_DOWN      0x06

#define BLANK            ' '
#define NEWLINE          '\n'

#define EOS              0
#define YES              1
#define NO               0

/* ------------------------------ *
 *           KEYS                 *
 * ------------------------------ */

/* Numeric keypad scan codes    */
#define  HOME       71        /*   home key   */
#define  UP_ARROW   72        /*   up arrow    */
#define  PAGE_UP    73        /*   page up     */
#define  LT_ARROW   75        /*   left arrow  */
#define  RT_ARROW   77        /*   right arrow */
#define  END        79        /*   end key     */
#define  DN_ARROW   80        /*   down arrow  */
#define  PAGE_DN    81        /*   page down   */
#define  INSERT     82     	  /*   insert      */
#define  DELETE     83     	  /*   delete      */
#define  SHIFT_TAB  15        /*   shift tab   */
#define  ENTER 13

/* Function key scan codes */
#define  F1         59        /*     F1 KEY   */
#define  F2         60        /*     F2 KEY   */
#define  F3         61        /*     F3 KEY   */
#define  F4         62        /*     F4 KEY   */
#define  F5         63        /*     F5 KEY   */
#define  F6         64        /*     F6 KEY   */
#define  F7         65        /*     F7 KEY   */
#define  F8         66        /*     F8 KEY   */
#define  F9         67        /*     F9 KEY   */
#define  F10        68        /*     F10 KEY  */

/*  Other non scan keys as ASCII  */

#define  BACKSPACE  	8
#define  ESC	    	27
#define  RETURN     	13
#define  TAB    	9
#define  SPACE  	32

// functions prototypes
char GetString (string&, int, int, int);
void ClearScreen(int);
void Beep(void);
void EndMessage(string message, int fg, int bg);


#endif
