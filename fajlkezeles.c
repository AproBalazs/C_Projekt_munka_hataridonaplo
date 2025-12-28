#include<stdio.h>
#include <stdlib.h>
#include "fajlkezeles.h"
#include "lista.h"
#include "listakezeles.h"
//A megadott txt fájlból beolvassa az eseményeket és a lista végére fűzi
EventList* read_from_file(FILE* file_ptr, EventList* events)
{
    if(file_ptr == NULL)
    {
        printf("Nem sikerült megnyitni a fajlt!");
    }
    char name[50];
    int year,month,day;
    int hour,minute;
    char location[50];
    char comment[50];
    while(fscanf(file_ptr,"%s %d.%d.%d %d:%d %s %s", &name,&year,&month,&day,&hour,&minute,&location,&comment) == 8)
    {
        events = convert_into_ListItem(events,name,year,month,day,hour,minute,location,comment);
    }
    return events;
}
//Beleírja az adott txt fájlba a lista tartalmát
void write_to_file(EventList* events, FILE** file_ptr)
{
  EventList* moving = events;
  while (moving != NULL) {
    fprintf(*file_ptr, "\n%s %d.%02d.%02d %02d:%02d %s %s", moving->name, moving->year,
            moving->month, moving->day, moving->hour, moving->minute, moving->location,
            moving->comment);
    moving = moving->next;
  }
}
