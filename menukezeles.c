#include <stdio.h>
#include "menukezeles.h"
/* Ezt fuggveny arra lehet majd hasznalni, hogy ha a menuk kozott lepeget a felhasznalo,
 akkor ne kelljen mindig ujra kiirni a kulonbozo menuk opcioit*/
void menu_display(int* state)
{
    system("cls");
    if(*state == 0)
    {
        printf("Hataridonaplo\n");
        printf("1 - Esemenyek modositasa \n");
        printf("2 - Esemenyek kilistazasa \n");
        printf("3 - Esemeny kikeresese \n");
        printf("4 - Kilepes \n");
    }
    else if (*state == 1)
    {
        printf("1 - Uj esemeny hozzaadasa \n");
        printf("2 - Meglevo esemeny modositasa \n");
        printf("3 - Meglevo esemeny torlese \n");
    }
    else if (*state == 2)
    {
        printf("1 - Egy honap esemenyeinek kilistazasa \n");
        printf("2 - Egy het esemenyeinek kilistazasa \n");
        printf("3 - Egy nap esemenyeinek kilistazasa \n");
    }
    else if (*state == 3)
    {
        printf(" Adja meg az esemeny nevet amelyet meg szeretne keresni! \n");
    }
    else if(*state == 4)
    {
        exit(0);
    }
}
//Ez felel azért, hogy amikor menüket változtatjuk akkor ne adhasson meg akármilyen értéket a state változónak illetve átállitja annak az értéket
int windowswitcher(int* state)
{
    int tmp = read();
    if(tmp >= 0 && tmp < 4)
    {
        *state = tmp;
    }
    return tmp;
}
//Bekér a felhasználótól egy számot,hogy az option-t arra állítsa át
int read()
{
    int option;
    scanf("%d", &option);
    return option;
}
//visszaléptet a fõmenübe
void back_to_mainmenu(int* state)
{
    *state = 0;
    menu_display(state);
}
//Ez késlelteti a fõmenübe visszalépést azért, hogy ha valamit kiír az adott funkció akkor lehessen böngészni, ne csak visszadobjon automatikusan
void delayer()
{
    printf("Nyomd meg az enter-t a visszalepeshez!");
    getch();
}
