#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "lista.h"
#include "listakezeles.h"
#include "menukezeles.h"
#include "fajlkezeles.h"
#include "datumkezeles.h"
int main()
{
    EventList* events = NULL;
    int state = 0;
    //Egy lokális változó amit név alapú keresésekhez használtam
    char local_name[50];
    //a menühöz használt változó illetve a kilistázáshoz használt évnek hónapnak és napnak létrehozott változók
    int menu_options, searchable_year, searchable_month, searchable_week, searchable_day;
    //Lokális lista tipusú változó amit a listába beszúráshoz használtam
    EventList* local_event = NULL;
    FILE* file_ptr;
    file_ptr = fopen("Events.txt", "r+");
    //Ezt a lista tipusú változót léptetem ha haladni akarok a listában
    EventList* moving = NULL;
    events = read_from_file(file_ptr, events);
    menu_display(&state);
    while(windowswitcher(&state) != 4 && state != 0)
    {
        menu_display(&state);
        if(state == 1)
        {
            menu_options = read();
            if(menu_options == 1)
            {
                printf("Kerem adja meg az esemeny nevet, datumat, pontos idejet, helyszinet es egy megjegyzest hozza!\n");
                local_event = read_from_stdin(events);
                EventList* talalat = event_search(local_event->name, events);
                if(talalat == NULL)
                {
                    events = event_expander(events, local_event);
                    printf("Az esemeny sikeresen hozza lett adva a naplohoz!\n");
                }
                else
                {
                    printf("Ilyen nevvel mar letezik esemeny, talalj ki egy masikat!\n");
                    printf("%s\n", talalat->name);
                }
            }
            else if(menu_options == 2)
            {

                printf("Melyik esemenyt szeretne modositani?\n");
                scanf("%s", local_name);
                local_event = event_search(local_name, events);
                if(local_event != NULL)
                {
                    printf("Hanyadik tulajdonsagot szeretne modositani?\n");
                    int changeable_data = read();
                    switch(changeable_data)
                    {
                    case 1:
                        scanf("%s", local_name);
                        if(event_search(local_name, events)== NULL)
                        {
                            strcpy(local_event->name, local_name);
                            printf("A nev sikeresen modositva lett!\n");
                        }
                        else
                        {
                            printf("Ilyen nevvel mar letezik esemeny, talalj ki egy masikat!\n");
                        }
                        break;
                    case 2:
                        scanf("%d.%d.%d", &local_event->year, &local_event->month, &local_event->day);
                        printf("A datum sikeresen modositva lett!\n");
                        break;
                    case 3:
                        scanf("%d:%d", &local_event->hour, &local_event->minute);
                        printf("A pontos ido sikeresen modositva lett!\n");
                        break;
                    case 4:
                        scanf("%s", &(local_event->location));
                        printf("A helyszin sikeresen modositva lett!\n");
                        break;
                    case 5:
                        scanf("%s", &local_event->comment);
                        printf("A megjegyzes sikeresen modositva lett!\n");
                    default:
                        printf("Ilyen sorszámú tulajdonsága nincsen az eseményeknek");
                    }
                }
                else
                {
                    printf("Nincsen ilyen esemeny a hataridonaploban!:(\n");
                }
            }

            else if(menu_options == 3)
            {
                printf("Melyik esemenyt szeretne torolni? Adja meg a nevet!\n");
                scanf("%s", local_name);
                local_event = event_search(local_name, events);
                if(local_event == NULL)
                {
                    printf("Ilyen esemeny nem letezik!\n");
                }
                else
                {
                    events = event_remover(&events, local_name);
                    printf("Az esemeny sikeresen torolve lett a naplobol!\n");
                }
            }
        }
        else if (state == 2)
        {
            menu_options = read();
            event_sort(&events);

            if(menu_options == 1)
            {
                printf("Kerjuk adja meg, hogy melyik ev, melyik honapjanak esemenyeit szeretne kilistazni!\n");
                scanf("%d.%d", &searchable_year, &searchable_month);
                for(moving = events; moving != NULL; moving = moving->next)
                {
                    if(searchable_year == moving->year && searchable_month == moving->month)
                    {
                        event_writer(moving);
                    }
                }
                printf("Ebben a honapban ennyi esemeny varhato!\n");

            }
            else if (menu_options == 2)
            {
                printf("Adja meg az esemeny evet, illetve, hogy hanyadik het esemenyeire kivancsi!");
                scanf("%d %d",&searchable_year, &searchable_week);
                for(moving = events; moving != NULL; moving = moving->next)
                {
                    if(moving->year == searchable_year && months_in_weeks(moving) == searchable_week)
                    {
                        event_writer(moving);
                    }
                }
                printf("Ezen a heten ezek az esemenyek varhatoak!\n");

            }
            else if (menu_options == 3)
            {
                printf("Adja meg, hogy melyik nap esemenyeit szeretne kiirni!");
                scanf("%d.%d.%d", &searchable_year, &searchable_month, &searchable_day);
                for(moving = events; moving != NULL; moving = moving->next)
                {
                    if(searchable_year == moving->year && searchable_month == moving->month && searchable_day == moving->day)
                    {
                        event_writer(moving);
                    }
                }
                printf("Ezen a napon ennyi esemeny varhato!\n");

            }
        }
        else if(state == 3)
        {
            scanf("%s", local_name);
            local_event = event_search(local_name, events);
            if(local_event == NULL)
            {
                printf("Nem letezik ilyen esemeny!");
            }
            else
            {
                event_writer(local_event);
            }
        }
        delayer();
        back_to_mainmenu(&state);
    }
    file_ptr = freopen("Events.txt"," w+",file_ptr);
    write_to_file(events, &file_ptr);
    event_free(events);
    fclose(file_ptr);
    return 0;
}

