#include "calendar.h"
#include <stdio.h>

float Calc_Julian(int day, int month, int year) {
	float a, b, c, d;
	float JulianDate;

	if (month <= 2) /* value changes only local */
	{
		year--;
		month += 12;
	}

	if (year > 1582 || (year == 1582 && month >= 11)) /* can assume day = 1 */
	{
		a = (int)(year / 100.0);
		b = 2 - a + (int)(a / 4);
	} else
		b = 0;

	if (year < 0)
		c = (long)((365.25 * year) - 0.75); /* resulting number too large for int cast */
	else
		c = (long)(365.25 * year);

	d = (int)(30.6001 * (month + 1));
	JulianDate = b + c + d + day + 1720994.5;

#ifdef DEBUG
	printf("\na=%f b=%f c=%f d=%f", a, b, c, d);
#endif

	return (JulianDate);
}

int Calc_DayNumber(float JulianDate) {
	int DayNum;
	float x, fracpart;
	x = (JulianDate + 1.5) / 7;
	fracpart = x - (long)x;
	x = fracpart * 7;

	fracpart = x - (int)x; /* round result to nearest whole number */
	if (fracpart >= 0.5)
		DayNum = (int)x + 1; /* round up */
	else
		DayNum = (int)x; /* round down */
	return (DayNum);
}
