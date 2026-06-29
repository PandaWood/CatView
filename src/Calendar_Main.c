#include "calendar.h"
#include "tyac.h"
#include <conio.h>
#include <stdio.h>

void Main_DisplayCalendar() {
	char *MonthList[12] =
	    {
	        "January", "February", "March", "April", "May", "June",
	        "July", "August", "September", "October", "November", "December"};
	int Calendar[6][7];
	int StartDay, Day, Month = 0, Year = 0, DaysInMonth;
	int actualMonth = -1, actualYear = -1;
	float JulianDate;
	int ch = -1;

	do {
		StartDay = 1;
		gotoxy(1, 1);
		if (Month == actualMonth && Year == actualYear || ch == -1) {
			Get_Input(&Day, &Month, &Year);
			actualMonth = Month;
			actualYear = Year;
		} else
			Day = -1;

		JulianDate = Calc_Julian(StartDay, Month, Year);
		StartDay = Calc_DayNumber(JulianDate);
		Calc_Calendar(Calendar, &DaysInMonth, StartDay, Month, Year);
		Display_Calendar(Calendar, MonthList, Day, Month, Year);

		ch = getch();
		if (!ch)
			ch = getch();
		else
			break;

		if (ch == PAGE_DN) {
			if (++Month > 12) {
				Month = 1;
				Year++;
			}
		} else if (ch == PAGE_UP) {
			if (--Month < 1) {
				Month = 12;
				Year--;
			}
		}

		if (Year > 9999 || Year < -4712)
			Year = 1;
	} while (ch == PAGE_DN || ch == PAGE_UP);

#ifdef DEBUG
	printf("\nDay = %d \nMonth = %d \nYear = %d \nDaysInMonth = %d \nJulianDate = %f",
	       StartDay, Month, Year, DaysInMonth, JulianDate);
#endif
}
