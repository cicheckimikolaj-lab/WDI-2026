#include <stdio.h>
int macierz[6][6];
int wiersze, kolumny;
void wczytaj(void) 
{
    printf("Podaj liczbe wierszy (max 6): ");
    scanf("%d", &wiersze);
    if (wiersze < 1) wiersze = 1;
    if (wiersze > 6) wiersze = 6;
    printf("Podaj liczbe kolumn (max 6): ");
    scanf("%d", &kolumny);
    if (kolumny < 1) kolumny = 1;
    if (kolumny > 6) kolumny = 6;
    printf("Podaj elementy macierzy:\n");
    for (int i = 0; i < wiersze; i++) 
    {
        for (int j = 0; j < kolumny; j++) 
        {
            scanf("%d", &macierz[i][j]);
        }
    }
}
void wyswietl(void) 
{
    printf("\nMacierz:\n");
    for (int i = 0; i < wiersze; i++) 
    {
        for (int j = 0; j < kolumny; j++) 
        {
            printf("%5d", macierz[i][j]);
        }
        printf("\n");
    }
}
int main(void) 
{
    wczytaj();
    wyswietl();
    return 0;
}