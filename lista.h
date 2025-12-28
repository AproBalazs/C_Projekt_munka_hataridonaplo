#ifndef STRUKTURA_H_INCLUDED
#define STRUKTURA_H_INCLUDED
/*Ebben a láncolt listában fogom tarolni egy esemenynek az osszes adatat.*/
typedef struct EventList
{
    char name[50];// Az esemeny nevenek a valtozoja
    int year, month, day; // Az esemeny datumanak valtozoi
    int hour, minute; // Az esemeny pontos idejenek valtozoi
    char location[50]; // Az esemeny helyszinenek valtozoja
    char comment[50]; // Az esemenyhez tartozo megjegyzes
    struct EventList* next; // A következõ eseményre mutató pointer
} EventList;
#endif // STRUKTURA_H_INCLUDED
