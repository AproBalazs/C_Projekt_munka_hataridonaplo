#include <stdio.h>
#include <stdlib.h>
#include "datumkezeles.h"
#include "lista.h"
//Eldönti, hogy egy év szökõév-e
int leap_year(int n)
{
    return((n % 4 == 0 && n % 100 != 0) ||(n % 100 == 0 && n % 400 == 0));
}
//Kiszámolja, hogy az adott dátum melyik hetében van az adott évnek
int months_in_weeks(EventList* event)
{
    int months[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int months_in_days = event->day;
    for(int i = 0; i < (event->month - 1); i++)
    {
        months_in_days += months[i];
    }
    if(leap_year(event->year) && event->month > 2)
    {
        return ((months_in_days+1)/7)+1;
    }
    return ((months_in_days)/7)+1;
}
// Egy dátumot átszámol percekbe
unsigned int in_minutes(EventList* event)
{
    return (event->year-1)*365*24*60 + months_in_weeks(event)*7*24*60+ event->day*24*60 + event->hour*60 + event->minute;
}
