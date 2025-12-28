#ifndef TOMBKEZELES_H_INCLUDED
#define TOMBKEZELES_H_INCLUDED
EventList* convert_into_ListItem(EventList* events, char* name, int year, int month , int day , int hour, int minute, char* location,char* comment);
EventList* read_from_stdin(EventList* events);
EventList* event_expander(EventList* events, EventList* new_event);
EventList* event_remover(EventList** events, char* removable);
void event_sort(EventList** events);
void event_writer(EventList* event);
EventList* event_search(char* name, EventList* events);
void event_free(EventList* events);
#endif //TOMBKEZELES_H_INCLUDED
