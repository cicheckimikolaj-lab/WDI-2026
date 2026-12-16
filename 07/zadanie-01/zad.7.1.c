#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main()
{
srand(time(NULL));
int liczbadzg = (rand() % 100);
int liczbapodana;
int b = 0;
do {
    printf("Sprobuj zgadnac:\n");
    scanf("%d",&liczbapodana);
    if(liczbapodana <=100 && liczbapodana >=0)
    {
        if(liczbapodana < liczbadzg)
        {
            printf("Wieksza\n");
            b++;
            }
            if(liczbapodana > liczbadzg)
            {
                printf("Mniejsza\n");
                b++;
            }
        }
        else
        {
            printf("Podaj liczbe z wlasciwego przedzialu(0-100)\n");
        }
    }while(liczbapodana != liczbadzg);
    printf("Zgadles!!!   liczba prob ->%d\n",b + 1);

}
