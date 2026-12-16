#include <stdio.h>

int main()
{
    int masa;
    printf("Podaj mase przedmiotu (1-40):\n");
    scanf("%d", &masa);
    int wagi[4] = {1, 3, 9, 27};
    int wynik = 0;
    for (int k = 0; k < 81; k++)
    {
        int temp = k;
        int lewa = masa;
        int prawa = 0;
        for (int i = 0; i < 4; i++)
        {
            int stan = temp % 3;
            temp = temp / 3;
            if (stan == 1) prawa += wagi[i];
            if (stan == 2) lewa += wagi[i];
        }
        if (lewa == prawa)
        {
            wynik = k;
            break; 
        }
    }
    int licznik = 0;
    printf("Lewa: ");
    int temp = wynik, pierwsza = 1;
    for (int i = 0; i < 4; i++)
    {
        if (temp % 3 == 2)
        {
            if (!pierwsza) printf(", ");
            printf("%d", wagi[i]);
            pierwsza = 0;
            licznik++;
        }
        temp /= 3;
    }
    if (pierwsza) printf("brak");
    printf("\nPrawa: ");
    temp = wynik;
    pierwsza = 1;
    for (int i = 0; i < 4; i++)
    {
        if (temp % 3 == 1)
        {
            if (!pierwsza) printf(", ");
            printf("%d", wagi[i]);
            pierwsza = 0;
            licznik++;
        }
        temp /= 3;
    }
    if (pierwsza) printf("brak");
    printf("\nLiczba odwaznikow: %d\n", licznik);
    return 0;
}