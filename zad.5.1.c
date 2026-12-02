#include <stdio.h>
int main(void) 
{
    int a, b;
    int kopia;
    int odwrocona = 0;
    printf("Podaj pierwsza liczbe: ");
    scanf("%d", &a);
    printf("Podaj druga liczbe: ");
    scanf("%d", &b);
    kopia = a;
    while (kopia > 0) 
    {
        odwrocona = odwrocona * 10 + (kopia % 10);
        kopia = kopia / 10;
    }
    if (a > 0 && odwrocona == b) 
    {
        printf("Liczby sa lustrzane.\n");
    } else 
    {
        printf("Liczby nie sa lustrzane.\n");
    }
    return 0;
}