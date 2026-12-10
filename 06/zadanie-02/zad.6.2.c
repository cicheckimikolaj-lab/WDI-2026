#include <stdio.h>
int main() 
{
    int tablica[3][3];
    printf("Podaj 9 liczb calkowitych:\n");
    for (int i = 0; i < 3; i++) 
    {
        for (int j = 0; j < 3; j++) 
        {
            scanf("%d", &tablica[i][j]);
        }
    }
    printf("\nTranspozycja macierzy:\n");
    for (int i = 0; i < 3; i++) 
    {
        for (int j = 0; j < 3; j++) 
        {
            printf("%d ", tablica[j][i]);
        }
        printf("\n");
    }
    return 0;
}