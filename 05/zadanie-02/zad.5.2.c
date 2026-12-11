#include <stdio.h>
int main(void) 
{
    int liczba;
    char napis[20];
    int i = 0;
    int ujemna = 0;
    printf("Podaj liczbe calkowita: ");
    scanf("%d", &liczba);
    if (liczba == 0) 
    {
        napis[0] = '0';
        napis[1] = '\0';
    } 
    else 
    {
        if (liczba < 0) 
        {
            ujemna = 1;
            liczba = -liczba;
        }
        while (liczba > 0) 
        {
            int cyfra = liczba % 10;
            napis[i] = '0' + cyfra;
            i++;
            liczba = liczba / 10;
        }
        if (ujemna) 
        {
            napis[i] = '-';
            i++;
        }
        napis[i] = '\0';
        int lewy = 0;
        int prawy = i - 1;
        while (lewy < prawy) 
        {
            char temp = napis[lewy];
            napis[lewy] = napis[prawy];
            napis[prawy] = temp;
            lewy++;
            prawy--;
        }
    }
    printf("Lancuch znakow: %s\n", napis);
    return 0;
}