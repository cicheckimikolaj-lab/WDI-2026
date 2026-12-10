#include <stdio.h>
#include <stdlib.h>
struct Punkt 
{
    int x;
    int y;
};
int odleglosc_miejska(struct Punkt p1, struct Punkt p2) 
{
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}
int main() 
{
    struct Punkt p1, p2;
    printf("Podaj wspolrzedne pierwszego punktu (x1 y1 z zakresu -1000 do 1000): ");
    scanf("%d %d", &p1.x, &p1.y);
    printf("Podaj wspolrzedne drugiego punktu (x2 y2 z zakresu -1000 do 1000): ");
    scanf("%d %d", &p2.x, &p2.y);
    if (p1.x < -1000 || p1.x > 1000 || p1.y < -1000 || p1.y > 1000 || p2.x < -1000 || p2.x > 1000 || p2.y < -1000 || p2.y > 1000) {
        printf("Blad: Wspolrzedne musza miescic sie w przedziale od -1000 do 1000.\n");
        return 1;
    }
    int wynik = odleglosc_miejska(p1, p2);
    printf("Odleglosc miejska wynosi: %d\n", wynik);
    return 0;
}