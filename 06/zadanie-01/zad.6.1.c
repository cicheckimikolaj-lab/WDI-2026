#include <stdio.h>
#define MAX 6
void wczytaj_macierz(int macierz[MAX][MAX], int wiersze, int kolumny, char nazwa) 
{
    printf("\nPodaj elementy macierzy %c (%dx%d):\n", nazwa, wiersze, kolumny);
    for (int i = 0; i < wiersze; i++) 
    {
        for (int j = 0; j < kolumny; j++) 
        {
            printf("%c[%d][%d] = ", nazwa, i + 1, j + 1);
            scanf("%d", &macierz[i][j]);
        }
    }
}
void wypisz_macierz(int macierz[MAX][MAX], int wiersze, int kolumny) 
{
    for (int i = 0; i < wiersze; i++) 
    {
        for (int j = 0; j < kolumny; j++) 
        {
            printf("%4d ", macierz[i][j]);
        }
        printf("\n");
    }
}
int mnoz_macierze(int A[MAX][MAX], int wA, int kA,int B[MAX][MAX], int wB, int kB,int C[MAX][MAX]) 
{
    if (kA != wB) 
    {
        return -1;
    }
    for (int i = 0; i < wA; i++) 
    {
        for (int j = 0; j < kB; j++) 
        {
            C[i][j] = 0;
            for (int k = 0; k < kA; k++) 
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return 0;
}
int pobierz_wymiary(int *wiersze, int *kolumny, char nazwa) 
{
    printf("Podaj liczbe wierszy i kolumn macierzy %c (max %dx%d): ", nazwa, MAX, MAX);
    if (scanf("%d %d", wiersze, kolumny) != 2) 
    {
        return 0;
    }
    if (*wiersze < 1 || *wiersze > MAX || *kolumny < 1 || *kolumny > MAX) 
    {
        printf("Blad: Wymiary musza miescic sie w przedziale od 1 do %d!\n", MAX);
        return 0;
    }
    return 1;
}
int main() 
{
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
    int wA, kA, wB, kB;
    int wybor;
    do {
        printf("\n=== KALKULATOR MACIERZY (MAX %dx%d) ===\n", MAX, MAX);
        printf("1. Pomnoz dwie macierze (A * B)\n");
        printf("0. Wyjscie\n");
        printf("Wybierz opcje: ");
        scanf("%d", &wybor);
        if (wybor == 1) 
        {
            if (!pobierz_wymiary(&wA, &kA, 'A')) continue;
            if (!pobierz_wymiary(&wB, &kB, 'B')) continue;
            if (kA != wB) 
            {
                printf("\nBlad wymiarow! Liczba kolumn macierzy A (%d) musi byc rowna liczbie wierszy macierzy B (%d).\n", kA, wB);
                printf("Kod zwrotu funkcji: -1\n");
                continue;
            }
            wczytaj_macierz(A, wA, kA, 'A');
            wczytaj_macierz(B, wB, kB, 'B');
            int status = mnoz_macierze(A, wA, kA, B, wB, kB, C);
            if (status == -1) 
            {
                printf("\nMnozenie niemozliwe! (Kod zwrotu: -1)\n");
            } 
            else 
            {
                printf("\nMacierz A:\n");
                wypisz_macierz(A, wA, kA);
                printf("\nMacierz B:\n");
                wypisz_macierz(B, wB, kB);
                printf("\nWynik mnozenia A * B (macierz %dx%d, kod zwrotu: 0):\n", wA, kB);
                wypisz_macierz(C, wA, kB);
            }
        } 
        else if (wybor != 0) 
        {
            printf("Nieznana opcja. Sprobuj ponownie.\n");
        }
    } while (wybor != 0);
    printf("Koniec programu.\n");
    return 0;
}