#include <stdio.h>

int n;
int wartosci[12];
int suma_calkowita = 0;
int wybrana[6]; // maksymalnie n/2 = 6 elementow w pierwszej grupie
int znaleziono = 0;

// idx_tab: ktory element tablicy wybrana[] teraz uzupelniamy (0 .. n/2 - 1)
// nastepny_indeks: najmniejszy indeks (1..n), jaki mozna teraz wybrac
// aktualna_suma: suma wartosci dotychczas wybranych elementow
void szukaj(int idx_tab, int nastepny_indeks, int aktualna_suma)
{
    int polowa = n / 2;

    // Jesli mamy juz n/2 elementow w pierwszej grupie
    if (idx_tab == polowa)
    {
        int suma_drugiej = suma_calkowita - aktualna_suma;
        if (aktualna_suma == suma_drugiej)
        {
            for (int i = 0; i < polowa; i++)
            {
                if (i > 0) printf(" ");
                printf("%d", wybrana[i]);
            }
            printf("\n");
            znaleziono = 1;
        }
        return;
    }

    // Ile jeszcze brakuje elementow do skompletowania grupy
    int brakuje = polowa - idx_tab;

    
    for (int indeks = nastepny_indeks; indeks <= n - brakuje + 1; indeks++)
    {
        if (znaleziono) return; 
        wybrana[idx_tab] = indeks;
        szukaj(idx_tab + 1, indeks + 1, aktualna_suma + wartosci[indeks - 1]);
    }
}
int main()
{
    printf("Podaj parzysta liczbe elementow n (2-12):\n");
    scanf("%d", &n);

    printf("Podaj %d liczb calkowitych (1-30):\n", n);
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &wartosci[i]);
        suma_calkowita += wartosci[i];
    }
    if (suma_calkowita % 2 == 0)
    {
        wybrana[0] = 1;
        szukaj(1, 2, wartosci[0]);
    }
    if (!znaleziono)
    {
        printf("brak\n");
    }
    return 0;
}