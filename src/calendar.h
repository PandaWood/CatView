#ifndef _CALENDAR_H
#define _CALENDAR_H

#define TRUE 1
#define FALSE 0

void Main_DisplayCalendar(void);
void Get_Input(int *, int *, int *);
float Calc_Julian(int, int, int);
int Calc_DayNumber(float);
int Is_LeapYear(int);
void Calc_Calendar(int [][7], int *, int, int, int);
void Display_Calendar(int [][7], char *[12], int, int, int);

#endif
