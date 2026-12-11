#include <stdio.h>

int main(void) {
    int liczba;
    int kopia;
    int suma = 0;
    int iloczyn = 1;
    int w1 = 0;
    int w2 = 0;

    printf("Podaj liczbe calkowita: ");
    scanf("%d", &liczba);
    if (liczba < 0) 
    {
        kopia = -liczba;
    } else 
    {
        kopia = liczba;
    }
    if (kopia == 0) 
    {
        suma = 0;
        iloczyn = 0;
    } 
    else 
    {
        while (kopia > 0) 
        {
            int cyfra = kopia % 10;
            suma = suma + cyfra;
            iloczyn = iloczyn * cyfra;
            kopia = kopia / 10;
        }
    }
    if (suma == liczba) 
    {
        w1 = 1;
    }
    if (iloczyn == liczba) 
    {
        w2 = 1;
    }
    if (w1 && w2) 
    {
        printf("Liczba spelnia oba warunki.\n");
    }
    else if (w1) 
    {
        printf("Liczba spelnia warunek I: Suma cyfr rowna liczbie.\n");
    } 
    else if (w2) 
    {
        printf("Liczba spelnia warunek II: iloczyn cyfr rowny liczbie.\n");
    } 
    else 
    {
        printf("Liczba nie spelnia zadnego warunku.\n");
    }
    return 0;
}