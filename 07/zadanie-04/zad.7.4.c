#include <stdio.h>

int main()
{
    int n, cel;
    printf("Podaj liczbe osob (2-30) oraz numer osoby docelowej:\n");
    scanf("%d %d", &n, &cel);
    int znaleziono = 0;
    for (int k = 1; k <= n; k++)
    {
        int obecni[30];
        for (int i = 0; i < n; i++)
        {
            obecni[i] = 1; 
        }
        int odpadajacy[30];
        int ile_odpadlo = 0;
        int pozostalo = n;
        int idx = 0; 
        while (pozostalo > 1)
        {
            int licznik = 0;
            while (licznik < k)
            {
                if (obecni[idx] == 1)
                {
                    licznik++;
                    if (licznik == k)
                    {
                        break; 
                }
                idx = (idx + 1) % n;
            }
            obecni[idx] = 0;
            odpadajacy[ile_odpadlo] = idx + 1; 
            ile_odpadlo++;
            pozostalo--;
            do {
                idx = (idx + 1) % n;
            } while (obecni[idx] == 0);
        }
        int ostatni = 0;
        for (int i = 0; i < n; i++)
        {
            if (obecni[i] == 1)
            {
                ostatni = i + 1;
                break;
            }
        }
        if (ostatni == cel)
        {
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for (int i = 0; i < ile_odpadlo; i++)
            {
                printf(" %d", odpadajacy[i]);
            }
            printf("\n");
            printf("Pozostaje: %d\n", ostatni);
            znaleziono = 1;
            break;
        }
    }
    if (!znaleziono)
    {
        printf("brak\n");
    }
    return 0;
}