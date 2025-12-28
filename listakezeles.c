#include <stdio.h>
#include <stdlib.h>
#include "lista.h"
#include "listakezeles.h"
#include "debugmalloc.h"
//Beolvassa egy esemény adatait a billentyűzetről és beleteszi egy láncolt lista típusú változóba
EventList* read_from_stdin(EventList* events)
{
    char name[50];
    int year,month,day;
    int hour,minute;
    char location[50];
    char comment[50];
    if(scanf("%s %d.%d.%d %d:%d %s %s", &name,&year,&month,&day,&hour,&minute,&location,&comment) == 8)
    {
        EventList* temp = (EventList*)malloc(sizeof(EventList));
        strcpy(temp->name, name);
        temp->year = year;
        temp->month = month;
        temp->day = day;
        temp->hour = hour;
        temp->minute = minute;
        strcpy(temp->location,location);
        strcpy(temp->comment,comment);
        temp->next = NULL;
        return temp;
    }
    return NULL;
}
//A beolvasott esemény adatokat láncolt lista tipsúvá változóba beleteszi és a lista végére fűzi az event_expander segítségével
EventList* convert_into_ListItem(EventList* events, char* name, int year, int month,int day,int hour, int minute,char* location,char* comment)
{
    EventList* temp = (EventList*) malloc(sizeof(EventList));
    if(temp == NULL)
    {
        printf("Nem sikerült memoriat foglalni!");
    }
    strcpy(temp->name, name);
    temp->year = year;
    temp->month = month;
    temp->day = day;
    temp->hour = hour;
    temp->minute = minute;
    strcpy(temp->location,location);
    strcpy(temp->comment,comment);
    temp->next = NULL;
    events = event_expander(events, temp);
    return events;
}
//Egyik lista tipusú változóból átmásolja az adatokat a másikba
void event_copier(EventList* paste_place, EventList* copyable)
{
    if (paste_place == NULL || copyable == NULL)
    {
        printf("Nem sikerült másolni!");
        return;
    }
    strcpy(paste_place->name, copyable->name);
    paste_place->year = copyable->year;
    paste_place->month = copyable->month;
    paste_place->day = copyable->day;
    paste_place->hour = copyable->hour;
    paste_place->minute = copyable->minute;
    strcpy(paste_place->location, copyable->location);
    strcpy(paste_place->comment, copyable->comment);
}
//Fog egy lista tipusú változót és a events lista végére fűzi
EventList* event_expander(EventList* events, EventList* new_event)
{
    EventList* moving = events;
    if(events == NULL)
    {
        events = new_event;
        events->next = NULL;
    }
    else
    {
        for(moving = events; moving->next != NULL; moving = moving->next);
            moving->next = new_event;
            new_event->next = NULL;
    }

    return events;
}
//Töröl egy eseményt az eseménylistából név alapján
EventList* event_remover(EventList** events, char* removable)
{
    EventList* temp = (*events)->next;
    EventList* prev = *events;

    if (strcmp(removable,(*events)->name)== 0)
    {
        *events = (*events)->next;
        free(prev);
    }
    else
    {
        while (temp != NULL)
        {
            if (strcmp(temp->name,removable)== 0)
            {
                prev->next = temp->next;
                free(temp);
                break;
            }
            prev = temp;
            temp = temp->next;
        }
    }
    return *events;
}
//Dátum szerint növekvő sorrendbe rendezi a esemény lista elemeit
void event_sort(EventList** events)
{
  EventList* moving = *events , *index = NULL;
  EventList* temp = (EventList*)malloc(sizeof(EventList));
  if (events == NULL)
    {
        return;
    }
  else
    {
    while (moving != NULL)
        {
      index = moving->next;
  	while (index != NULL)
        {
        if (in_minutes(moving) > in_minutes(index))
            {
                event_copier(temp,moving);
                event_copier(moving, index);
                event_copier(index, temp);
            }
    	  index = index->next;
        }
        moving = moving->next;
    }
  }
  free(temp);
}
//Kiirja megfelelő formátumban egy eseény adatait
void event_writer(EventList* event)
{
    printf("%s %d.%02d.%02d %02d:%02d %s %s\n", event->name, event->year, event->month, event->day,
           event->hour, event->minute, event->location, event->comment);
}
//Megkeres egy eseményt név alapján és visszatér a rá mutató pointerrel
EventList* event_search(char* name, EventList* events)
{
    EventList* moving = events;
    for(moving = events; moving != NULL; moving = moving->next)
    {
        if(strcmp(moving->name, name)==0)
        {
            return moving;
        }
    }
    return NULL;
}
//Felszabadítja a lista elemeit
void event_free(EventList* events)
{
    EventList* deleter = events;
    while(deleter != NULL)
    {
        EventList* next = deleter->next;
        free(deleter);
        deleter = next;
    }
    events = NULL;
}
