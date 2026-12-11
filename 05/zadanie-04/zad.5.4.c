#include <ctype.h>
#include <stdio.h>
int main(void) 
{
    char slowo[21];
    int licznik = 0;
    printf("Podaj slowo (max 20 znakow): ");
    scanf("%20s", slowo);
    for (int i = 0; slowo[i] != '\0'; i++) 
    {
        char z = tolower(slowo[i]);
        if (z == 'a' || z == 'e' || z == 'i' || z == 'o' || z == 'u' || z == 'y') 
        {
            licznik++;
        }
    }
    printf("Liczba samoglosek: %d\n", licznik);
    return 0;
}