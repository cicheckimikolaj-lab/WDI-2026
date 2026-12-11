#include <stdio.h>

int main(void) 
{
    int tab[4][4];
    printf("Podaj 16 liczb do tablicy 4x4:\n");
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++) 
        {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &tab[i][j]);
        }
    }
    for (int i = 0; i < 4; i++) 
    {
        for (int a = 0; a < 4 - 1; a++) 
        {
            for (int b = 0; b < 4 - 1 - a; b++) 
            {
                if (tab[i][b] > tab[i][b + 1]) 
                {
                    int temp = tab[i][b];
                    tab[i][b] = tab[i][b + 1];
                    tab[i][b + 1] = temp;
                }
            }
        }
    }
    printf("\nTabela 4x4 posortowana wierszami:\n");
    for (int i = 0; i < 4; i++) 
    {
        for (int j = 0; j < 4; j++) 
        {
            printf("%5d", tab[i][j]);
        }
        printf("\n");
    }
    return 0;
}