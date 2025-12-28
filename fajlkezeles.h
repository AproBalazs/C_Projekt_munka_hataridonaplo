#include "lista.h"
#ifndef FAJLKEZELES_H_INCLUDED
#define FAJLKEZELES_H_INCLUDED
EventList* read_from_file(FILE* file_ptr, EventList* events);
void write_to_file(EventList* events, FILE** file_ptr);
#endif // FAJLKEZELES_H_INCLUDED
