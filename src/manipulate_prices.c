#include "catview.h"
#include "colortbl.h"
#include "tyac.h"
#include <conio.h>
#include <ctype.h> /* isdigit() */
#include <math.h>  /* itof() */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int Manipulate_Prices() {
	char szTempPrice[15], *ptr;
	int nLength, nNewPrice, nNewPriceLength;
	BOOL bPricesChanged = 0;
	float fCost = 0.0;
	float fExchangeRate = 1.0, fDiscount = 0.6, fMarkup = 0.46;
	Record *llRecord;

	Display_PriceChangeBox();
	if (Get_PriceData(&fExchangeRate, &fDiscount, &fMarkup) == MP_CHANGE_QUIT)
		return (MP_CHANGE_QUIT);

	/* search for a valid price code in each record/match */
	for (llRecord = Find_Record(1); llRecord != NULL; llRecord = llRecord->next) {
		ptr = llRecord->szRecord;
		/* method: check for decimal followed by a digit */

		while (*ptr++) {
			nLength = 0;
			if (*ptr == '.') {
				/* rewind pointer to price */
				while (isdigit(*(ptr - (nLength + 1))))
					nLength++;

				/* do price change */
				if (nLength > 0 && nLength < 5) {
					bPricesChanged++;
					memset(szTempPrice, '\0', 15);

					/* copy price to szTempPrice */
					strncpy(szTempPrice, ptr - nLength, nLength);
					strcat(szTempPrice, '\0');

					/* calculate new price */
					fCost = (atoi(szTempPrice) + 1) * fDiscount;
					nNewPrice = (fCost / fMarkup) / fExchangeRate;

					/* copy new price back into Record */
					itoa(nNewPrice, szTempPrice, 10);
					nNewPriceLength = strlen(szTempPrice);

					strncpy(ptr - nNewPriceLength, szTempPrice, nNewPriceLength);
				}
			} /* end of if *ptr */
		} /* end of while */
	}
	return (bPricesChanged);
}

void Display_PriceChangeBox() {
	/* draw entry box over print options box */
	int x;
	box(10, 13, 30, 48, BLANK_BOX, FILL_BOX, LIGHTBLUE, CYAN);

	write_string("Discount %", BLACK, CYAN, 10, 31);
	write_string("Mark-up  %", BLACK, CYAN, 11, 31);
	write_string("Exchange rate:", BLACK, CYAN, 12, 31);

	/* clear entry boxes */
	for (x = 0; x < 3; x++) {
		gotoxy(46, 11 + x);
		repeat_char(SPACE, 2, BLACK, BLACK);
	}
}

int Get_PriceData(float *fExchangeRate, float *fDiscount, float *fMarkup) {
	char cExitValue, szTemp[5];
	int x, nPosition = 1;
	BOOL bDigitsEntered = FALSE;

	for (;;) {
		memset(szTemp, '\0', 5);
		_setcursortype(_SOLIDCURSOR);

		switch (nPosition) {
		case 1:
			cExitValue = getline(GET_ALPHA, 0, 10, 45, 0, 2, szTemp);
			*fDiscount = (100 - atof(szTemp)) / 100;
			if (*fDiscount <= 0)
				*fDiscount = 1;
			break;

		case 2:
			cExitValue = getline(GET_ALPHA, 0, 11, 45, 0, 2, szTemp);
			*fMarkup = 1 - (atof(szTemp) / 100);
			if (*fMarkup <= 0)
				*fMarkup = 1;
			break;

		case 3:
			cExitValue = getline(GET_ALPHA, 0, 12, 45, 0, 4, szTemp);
			*fExchangeRate = atof(szTemp);
			if (*fExchangeRate <= 0.0)
				*fExchangeRate = 1.0;
			break;
		default:
			nPosition = 1;
		}
		_setcursortype(_NOCURSOR);
		/* ensure valid numbers entered */
		/* check each digit of szTemp for invalid character */
		for (x = 0; x < 5; x++)
			if ((isdigit(szTemp[x]) || szTemp[x] == '.' || szTemp[x] == '\0') && szTemp[0] != '\0')
				bDigitsEntered = VALID;
			else {
				if (cExitValue == ESC_KEY)
					return (MP_CHANGE_QUIT);
				nPosition = 1;
				StatusBar("Invalid number entered. Try again or press 'Esc' to quit", YELLOW, LIGHTRED);
				bDigitsEntered = INVALID;
				break;
			}

		/* check return value */
		if (bDigitsEntered == VALID) {
			StatusBar(" ", GREEN, GREEN);
			switch (cExitValue) {
			case DN_ARROW:
			case ENTER_KEY:
			case TAB:
				if (nPosition < 3)
					nPosition++;
				else
					return MP_CHANGE_DONE;
				break;

			case UP_ARROW:
			case SHIFT_TAB:
				if (nPosition > 1)
					nPosition--;
				break;

			default:
				return (MP_CHANGE_QUIT);
			}
		}
	}
}
