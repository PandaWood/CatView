#include "calendar.h"
#include <dos.h>

void Get_Input(int *day, int *month, int *year) {
	struct date today;

	getdate(&today);

	*day = today.da_day;
	*month = today.da_mon;
	*year = today.da_year;
}

int Is_LeapYear(int year) /* check if a given year is a leap year */
{
	if (!(year % 4)) /* check year is divisible by 4 */
	{
		if (!(year % 100) && (year % 400)) /* check year divisible by 100 is also / by 400 */
			return (FALSE);
		else
			return (TRUE); /* is a leap year */
	} else
		return (FALSE);
}
