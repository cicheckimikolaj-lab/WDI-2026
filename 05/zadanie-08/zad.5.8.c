#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void) 
{
    int tab[3][3][3][3][3];
    int wybor;
    srand((unsigned int)time(NULL));
    for (int zb = 0; zb < 3; zb++) 
    {
        for (int ze = 0; ze < 3; ze++) 
        {
            for (int ko = 0; ko < 3; ko++) 
            {
                for (int wa = 0; wa < 3; wa++) 
                {
                    for (int wi = 0; wi < 3; wi++) 
                    {
                        tab[zb][ze][ko][wa][wi] = rand() % 100;
                    }
                }
            }
        }
    }
    do {
        printf("\n--- TABLICA 5D (indeksy 0-2: zbior, zestaw, kostka, warstwa, wiersz) ---\n");
        printf("1. Wyswietl konkretny element\n");
        printf("2. Wyswietl wybrana WARSTWE (3x3)\n");
        printf("3. Wyswietl wybrana KOSTKE (3 warstw x 3x3)\n");
        printf("4. Edytuj wybrany element\n");
        printf("0. Wyjscie\n");
        printf("Wybierz opcje: ");
        scanf("%d", &wybor);
        if (wybor == 1) 
        {
            int zb, ze, ko, wa, wi;
            printf("Podaj indeksy (zbior zestaw kostka warstwa wiersz): ");
            scanf("%d %d %d %d %d", &zb, &ze, &ko, &wa, &wi);
            if (zb >= 0 && zb < 3 && ze >= 0 && ze < 3 && ko >= 0 && ko < 3 &&wa >= 0 && wa < 3 && wi >= 0 && wi < 3) 
            {
                printf("Wartosc [%d][%d][%d][%d][%d] = %d\n",zb, ze, ko, wa, wi, tab[zb][ze][ko][wa][wi]);
            } 
            else 
            {
                printf("Bledne indeksy (dozwolone 0-2).\n");
            }
        } 
        else if (wybor == 2) 
        {
            int zb, ze, ko, wa;
            printf("Podaj indeksy (zbior zestaw kostka warstwa): ");
            scanf("%d %d %d %d", &zb, &ze, &ko, &wa);

            if (zb >= 0 && zb < 3 && ze >= 0 && ze < 3 && ko >= 0 && ko < 3 && wa >= 0 && wa < 3) 
            {
                printf("\nZbior %d | Zestaw %d | Kostka %d | Warstwa %d:\n",zb, ze, ko, wa);
                for (int wi = 0; wi < 3; wi++) 
                {
                    for (int k = 0; k < 3; k++) 
                    {
                        printf("%4d", tab[zb][ze][ko][wa][wi]);
                    }
                    printf("\n");
                }
            } 
            else 
            {
                printf("Bledne indeksy .\n");
            }
        } 
        else if (wybor == 3) 
        {
            int zb, ze, ko;
            printf("Podaj indeksy (zbior zestaw kostka): ");
            scanf("%d %d %d", &zb, &ze, &ko);
            if (zb >= 0 && zb < 3 && ze >= 0 && ze < 3 && ko >= 0 && ko < 3) 
            {
                for (int wa = 0; wa < 3; wa++) 
                {
                    printf("\n[Zbior %d | Zestaw %d | Kostka %d | Warstwa %d]\n",zb, ze, ko, wa);
                    for (int wi = 0; wi < 3; wi++) 
                    {
                        printf("  Wiersz %d: %4d\n", wi, tab[zb][ze][ko][wa][wi]);
                    }
                }
            } 
            else 
            {
                printf("Bledne indeksy (dozwolone 0-2).\n");
            }
        } 
        else if (wybor == 4) 
        {
            int zb, ze, ko, wa, wi, nowa_wartosc;
            printf("Podaj indeksy (zbior zestaw kostka warstwa wiersz): ");
            scanf("%d %d %d %d %d", &zb, &ze, &ko, &wa, &wi);

            if (zb >= 0 && zb < 3 && ze >= 0 && ze < 3 && ko >= 0 && ko < 3 && wa >= 0 && wa < 3 && wi >= 0 && wi < 3) 
                {
                printf("Aktualna wartosc: %d. Podaj nowa wartosc: ",tab[zb][ze][ko][wa][wi]);
                scanf("%d", &nowa_wartosc);
                tab[zb][ze][ko][wa][wi] = nowa_wartosc;
                printf("Zapisano nowa wartosc.\n");
            } 
            else 
            {
                printf("Bledne indeksy (dozwolone 0-2).\n");
            }
        } 
        else if (wybor != 0) 
        {
            printf("Niepoprawny wybor.\n");
        }
    } while (wybor != 0);

    return 0;
}