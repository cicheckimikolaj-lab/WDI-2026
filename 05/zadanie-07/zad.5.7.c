#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void) 
{
    int tab[10][10][10];
    srand((unsigned int)time(NULL));
    for (int z = 0; z < 10; z++) 
    {
        for (int i = 0; i < 10; i++) 
        {
            for (int j = 0; j < 10; j++) 
            {
                tab[z][i][j] = rand() % 10;
            }
        }
    }
    for (int z = 0; z < 10; z++) 
    {
        printf("\n--- Warstwa %d ---\n", z);
        for (int i = 0; i < 10; i++) 
        {
            for (int j = 0; j < 10; j++) 
            {
                printf("%3d", tab[z][i][j]);
            }
            printf("\n");
        }
    }
    return 0;
}