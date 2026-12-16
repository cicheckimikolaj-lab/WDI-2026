#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));

    int wylosowana = rand() % 10000;
    int kod[4];
    kod[0] = wylosowana / 1000;
    kod[1] = (wylosowana / 100) % 10;
    kod[2] = (wylosowana / 10) % 10;
    kod[3] = wylosowana % 10;
    int liczba;
    int proby = 0;
    int x, y;
    do {
        printf("Podaj 4-cyfrowy kod:\n");
        scanf("%d", &liczba);
        proby++;
        int p[4];
        p[0] = liczba / 1000;
        p[1] = (liczba / 100) % 10;
        p[2] = (liczba / 10) % 10;
        p[3] = liczba % 10;
        int k[4] = { kod[0], kod[1], kod[2], kod[3] };
        x = 0;
        y = 0;
        for (int i = 0; i < 4; i++)
        {
            if (p[i] == k[i])
            {
                x++;
                k[i] = -1; 
                p[i] = -2;
            }
        }
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                if (p[i] == k[j])
                {
                    y++;
                    k[j] = -1; 
                    break;
                }
            }
        }
        printf("%d | %d\n", x, y);
    } while (x != 4);
    printf("Wygrana w %d probach!\n", proby);
    return 0;
}