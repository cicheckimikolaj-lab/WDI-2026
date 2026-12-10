#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_PILKARZY 20
#define MAX_DRUZYN 4
#define MAX_MECZOW 6
#define MAX_SKLAD 5
#define MAX_TEKST 50
enum Kategoria 
{
    TRAMPKARZ, 
    JUNIOR,    
    SENIOR     
};
enum StanMeczu 
{
    ZAPLANOWANY,
    ROZEGRANY,
    ODWOLANY
};
enum Rezultat 
{
    WYGRANA,
    PRZEGRANA,
    REMIS
};
struct Pilkarz 
{
    char imie[MAX_TEKST];
    char nazwisko[MAX_TEKST];
    int wiek;
    enum Kategoria kategoria;
    int id_druzyny; 
};
struct Druzyna 
{
    char nazwa[MAX_TEKST];
    enum Kategoria kategoria;
    int indeksy_pilkarzy[MAX_SKLAD]; 
    int liczba_pilkarzy;
};
struct WynikMeczu 
{
    int gole1;
    int gole2;
    enum Rezultat rezultat_pierwszej;
};
union SzczegolyMeczu 
{
    struct WynikMeczu wynik;
    char powod_odwolania[MAX_TEKST];
};
struct Mecz 
{
    int id_druzyny1;
    int id_druzyny2;
    enum StanMeczu stan;
    union SzczegolyMeczu szczegoly;
};
struct Liga 
{
    int aktywna; // 0 = nie utworzona, 1 = utworzona
    enum Kategoria kategoria;
    int indeksy_druzyn[MAX_DRUZYN];
    int liczba_druzyn;
    struct Mecz mecze[MAX_MECZOW];
    int liczba_meczow;
};
struct Pilkarz pilkarze[MAX_PILKARZY];
int liczba_pilkarzy = 0;
struct Druzyna druzyny[MAX_DRUZYN];
int liczba_druzyn = 0;
struct Liga liga = {0};
const char* nazwa_kategorii(enum Kategoria kat) 
{
    switch (kat) 
    {
        case TRAMPKARZ: return "TRAMPKARZ (10-14)";
        case JUNIOR:    return "JUNIOR (15-18)";
        case SENIOR:    return "SENIOR (19+)";
        default:        return "NIEZNANA";
    }
}
const char* nazwa_rezultatu(enum Rezultat rez) 
{
    switch (rez) 
    {
        case WYGRANA:   return "WYGRANA";
        case PRZEGRANA: return "PRZEGRANA";
        case REMIS:     return "REMIS";
        default:        return "";
    }
}
int ustal_kategorie(int wiek, enum Kategoria *kat) 
{
    if (wiek >= 10 && wiek <= 14) 
    {
        *kat = TRAMPKARZ;
        return 1;
    } 
    else if (wiek >= 15 && wiek <= 18) 
    {
        *kat = JUNIOR;
        return 1;
    } 
    else if (wiek >= 19) 
    {
        *kat = SENIOR;
        return 1;
    }
    return 0;
}
void wypisz_pilkarza(int idx) 
{
    printf("[%d] %s %s | Wiek: %d | Kat: %s | Druzyna: %s\n",
           idx,
           pilkarze[idx].imie,
           pilkarze[idx].nazwisko,
           pilkarze[idx].wiek,
           nazwa_kategorii(pilkarze[idx].kategoria),
           pilkarze[idx].id_druzyny == -1 ? "Brak" : druzyny[pilkarze[idx].id_druzyny].nazwa);
}
void wypisz_druzyne(int idx) 
{
    printf("[%d] %s | Kat: %s | Pilkarze (%d/%d): ",
           idx, druzyny[idx].nazwa, nazwa_kategorii(druzyny[idx].kategoria),
           druzyny[idx].liczba_pilkarzy, MAX_SKLAD);
    if (druzyny[idx].liczba_pilkarzy == 0) 
    {
        printf("brak");
    } 
    else 
    {
        for (int i = 0; i < druzyny[idx].liczba_pilkarzy; i++)
        {
            int p_idx = druzyny[idx].indeksy_pilkarzy[i];
            printf("%s %s%s", pilkarze[p_idx].imie, pilkarze[p_idx].nazwisko,
                   (i < druzyny[idx].liczba_pilkarzy - 1) ? ", " : "");
        }
    }
    printf("\n");
}
void wypisz_mecz(struct Mecz m, int nr) 
{
    printf("Mecz #%d: %s vs %s -> ",
           nr, druzyny[m.id_druzyny1].nazwa, druzyny[m.id_druzyny2].nazwa);
    if (m.stan == ZAPLANOWANY) 
    {
        printf("[ZAPLANOWANY]\n");
    } 
    else if (m.stan == ROZEGRANY) 
    {
        printf("[ROZEGRANY] Wynik: %d : %d (Rezultat %s: %s)\n",
               m.szczegoly.wynik.gole1,
               m.szczegoly.wynik.gole2,
               druzyny[m.id_druzyny1].nazwa,
               nazwa_rezultatu(m.szczegoly.wynik.rezultat_pierwszej));
    } 
    else if (m.stan == ODWOLANY) 
    {
        printf("[ODWOLANY] Powod: %s\n", m.szczegoly.powod_odwolania);
    }
}
void demonstracja_etap1_etap2() 
{
    printf("=== DEMONSTRACJA ETAPOW 1 i 2 ===\n");
    struct Pilkarz p_demo;
    strcpy(p_demo.imie, "Jan");
    strcpy(p_demo.nazwisko, "Kowalski");
    p_demo.wiek = 17;
    ustal_kategorie(p_demo.wiek, &p_demo.kategoria);
    p_demo.id_druzyny = -1;
    struct Druzyna d_demo;
    strcpy(d_demo.nazwa, "Orly Warszawa");
    d_demo.kategoria = JUNIOR;
    d_demo.liczba_pilkarzy = 0;
    printf("Przykladowy pilkarz: %s %s, lat %d, kategoria: %s\n",
           p_demo.imie, p_demo.nazwisko, p_demo.wiek, nazwa_kategorii(p_demo.kategoria));
    printf("Przykladowa druzyna: %s, kategoria: %s\n",
           d_demo.nazwa, nazwa_kategorii(d_demo.kategoria));
    struct Mecz m_roz;
    m_roz.stan = ROZEGRANY;
    m_roz.szczegoly.wynik.gole1 = 3;
    m_roz.szczegoly.wynik.gole2 = 1;
    m_roz.szczegoly.wynik.rezultat_pierwszej = WYGRANA;
    struct Mecz m_odw;
    m_odw.stan = ODWOLANY;
    strcpy(m_odw.szczegoly.powod_odwolania, "Zalane boisko po ulewie");
    if (m_roz.stan == ROZEGRANY) 
    {
        printf("Przykladowy mecz rozegrany: %d:%d (%s)\n",
               m_roz.szczegoly.wynik.gole1, m_roz.szczegoly.wynik.gole2,
               nazwa_rezultatu(m_roz.szczegoly.wynik.rezultat_pierwszej));
    }
    if (m_odw.stan == ODWOLANY) 
    {
        printf("Przykladowy mecz odwolany: %s\n", m_odw.szczegoly.powod_odwolania);
    }
    printf("=================================\n\n");
}
void dodaj_pilkarza() {
    if (liczba_pilkarzy >= MAX_PILKARZY) {
        printf("Blad: Osiagnieto limit %d pilkarzy!\n", MAX_PILKARZY);
        return;
    }
    struct Pilkarz p;
    printf("Imie: ");
    scanf("%49s", p.imie);
    printf("Nazwisko: ");
    scanf("%49s", p.nazwisko);
    printf("Wiek (min. 10 lat): ");
    scanf("%d", &p.wiek);
    if (!ustal_kategorie(p.wiek, &p.kategoria)) 
    {
        printf("Blad: Pilkarz musi miec co najmniej 10 lat!\n");
        return;
    }
    p.id_druzyny = -1;
    pilkarze[liczba_pilkarzy++] = p;
    printf("Dodano pilkarza w kategorii %s.\n", nazwa_kategorii(p.kategoria));
}
void edytuj_pilkarza() 
{
    if (liczba_pilkarzy == 0) 
    {
        printf("Brak pilkarzy w bazie.\n");
        return;
    }
    for (int i = 0; i < liczba_pilkarzy; i++) wypisz_pilkarza(i);
    int idx;
    printf("Podaj indeks pilkarza do edycji: ");
    scanf("%d", &idx);
    if (idx < 0 || idx >= liczba_pilkarzy) 
    {
        printf("Nieprawidlowy indeks.\n");
        return;
    }
    char imie[MAX_TEKST], nazwisko[MAX_TEKST];
    int wiek;
    enum Kategoria nowa_kat;
    printf("Nowe imie: ");
    scanf("%49s", imie);
    printf("Nowe nazwisko: ");
    scanf("%49s", nazwisko);
    printf("Nowy wiek: ");
    scanf("%d", &wiek);
    if (!ustal_kategorie(wiek, &nowa_kat)) 
    {
        printf("Blad: Wiek musi wynosic co najmniej 10 lat.\n");
        return;
    }
    if (pilkarze[idx].id_druzyny != -1) 
    {
        int d_id = pilkarze[idx].id_druzyny;
        if (druzyny[d_id].kategoria != nowa_kat) 
        {
            printf("Blad: Zmiana wieku zmienia kategorie na %s, co koliduje z druzyna %s! Najpierw usun pilkarza z druzyny.\n",
                   nazwa_kategorii(nowa_kat), druzyny[d_id].nazwa);
            return;
        }
    }
    strcpy(pilkarze[idx].imie, imie);
    strcpy(pilkarze[idx].nazwisko, nazwisko);
    pilkarze[idx].wiek = wiek;
    pilkarze[idx].kategoria = nowa_kat;
    printf("Zaktualizowano dane pilkarza.\n");
}
void usun_pilkarza() {
    if (liczba_pilkarzy == 0) 
    {
        printf("Brak pilkarzy w bazie.\n");
        return;
    }
    for (int i = 0; i < liczba_pilkarzy; i++) wypisz_pilkarza(i);
    int idx;
    printf("Podaj indeks pilkarza do usuniecia: ");
    scanf("%d", &idx);
    if (idx < 0 || idx >= liczba_pilkarzy) 
    {
        printf("Nieprawidlowy indeks.\n");
        return;
    }
    if (pilkarze[idx].id_druzyny != -1) 
    {
        printf("Blad: Pilkarz jest przypisany do druzyny '%s'. Najpierw usun go z tej druzyny!\n",
               druzyny[pilkarze[idx].id_druzyny].nazwa);
        return;
    }
    for (int i = idx; i < liczba_pilkarzy - 1; i++) 
    {
        pilkarze[i] = pilkarze[i + 1];
    }
    liczba_pilkarzy--;
    for (int d = 0; d < liczba_druzyn; d++) 
    {
        for (int s = 0; s < druzyny[d].liczba_pilkarzy; s++) 
        {
            if (druzyny[d].indeksy_pilkarzy[s] > idx) 
            {
                druzyny[d].indeksy_pilkarzy[s]--;
            }
        }
    }
    printf("Usunieto pilkarza z ewidencji.\n");
}
void dodaj_druzyne() 
{
    if (liczba_druzyn >= MAX_DRUZYN) 
    {
        printf("Blad: Osiagnieto limit %d druzyn!\n", MAX_DRUZYN);
        return;
    }
    struct Druzyna d;
    int kat_wybor;
    printf("Nazwa druzyny (bez spacji lub podkreslnik): ");
    scanf("%49s", d.nazwa);
    printf("Kategoria (0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR): ");
    scanf("%d", &kat_wybor);
    if (kat_wybor < 0 || kat_wybor > 2) 
    {
        printf("Blad: Nieprawidlowa kategoria.\n");
        return;
    }
    d.kategoria = (enum Kategoria)kat_wybor;
    d.liczba_pilkarzy = 0;
    druzyny[liczba_druzyn++] = d;
    printf("Utworzono druzyne '%s' (%s).\n", d.nazwa, nazwa_kategorii(d.kategoria));
}
void przypisz_pilkarza_do_druzyny() 
{
    if (liczba_druzyn == 0 || liczba_pilkarzy == 0) 
    {
        printf("Brak druzyn lub pilkarzy.\n");
        return;
    }
    printf("--- Druzyny ---\n");
    for (int i = 0; i < liczba_druzyn; i++) wypisz_druzyne(i);
    int d_idx;
    printf("Wybierz indeks druzyny: ");
    scanf("%d", &d_idx);
    if (d_idx < 0 || d_idx >= liczba_druzyn) 
    {
        printf("Nieprawidlowy indeks druzyny.\n");
        return;
    }
    if (druzyny[d_idx].liczba_pilkarzy >= MAX_SKLAD) 
    {
        printf("Blad: Druzyna ma juz pelny sklad (%d/%d)!\n", MAX_SKLAD, MAX_SKLAD);
        return;
    }
    printf("--- Pilkarze ---\n");
    for (int i = 0; i < liczba_pilkarzy; i++) wypisz_pilkarza(i);
    int p_idx;
    printf("Wybierz indeks pilkarza: ");
    scanf("%d", &p_idx);
    if (p_idx < 0 || p_idx >= liczba_pilkarzy) 
    {
        printf("Nieprawidlowy indeks pilkarza.\n");
        return;
    }
    if (pilkarze[p_idx].id_druzyny != -1) 
    {
        printf("Blad: Ten pilkarz nalezy juz do druzyny '%s'!\n",
               druzyny[pilkarze[p_idx].id_druzyny].nazwa);
        return;
    }
    if (pilkarze[p_idx].kategoria != druzyny[d_idx].kategoria) 
    {
        printf("Blad: Niezgodnosc kategorii! Pilkarz: %s, Druzyna: %s.\n",
               nazwa_kategorii(pilkarze[p_idx].kategoria),
               nazwa_kategorii(druzyny[d_idx].kategoria));
        return;
    }
    druzyny[d_idx].indeksy_pilkarzy[druzyny[d_idx].liczba_pilkarzy++] = p_idx;
    pilkarze[p_idx].id_druzyny = d_idx;
    printf("Przypisano pilkarza do druzyny '%s'.\n", druzyny[d_idx].nazwa);
}
void usun_pilkarza_z_druzyny() 
{
    if (liczba_druzyn == 0) 
    {
        printf("Brak druzyn.\n");
        return;
    }
    for (int i = 0; i < liczba_druzyn; i++) wypisz_druzyne(i);
    int d_idx;
    printf("Wybierz indeks druzyny: ");
    scanf("%d", &d_idx);
    if (d_idx < 0 || d_idx >= liczba_druzyn) 
    {
        printf("Nieprawidlowy indeks druzyny.\n");
        return;
    }
    if (druzyny[d_idx].liczba_pilkarzy == 0) 
    {
        printf("Ta druzyna nie ma przypisanych pilkarzy.\n");
        return;
    }
    printf("Sklad druzyny %s:\n", druzyny[d_idx].nazwa);
    for (int i = 0; i < druzyny[d_idx].liczba_pilkarzy; i++) 
    {
        int p_idx = druzyny[d_idx].indeksy_pilkarzy[i];
        printf("[%d] %s %s\n", i, pilkarze[p_idx].imie, pilkarze[p_idx].nazwisko);
    }
    int poz;
    printf("Podaj numer pozycji w skladzie do usuniecia: ");
    scanf("%d", &poz);
    if (poz < 0 || poz >= druzyny[d_idx].liczba_pilkarzy) 
    {
        printf("Nieprawidlowa pozycja.\n");
        return;
    }
    int p_idx = druzyny[d_idx].indeksy_pilkarzy[poz];
    pilkarze[p_idx].id_druzyny = -1;
    for (int i = poz; i < druzyny[d_idx].liczba_pilkarzy - 1; i++) 
    {
        druzyny[d_idx].indeksy_pilkarzy[i] = druzyny[d_idx].indeksy_pilkarzy[i + 1];
    }
    druzyny[d_idx].liczba_pilkarzy--;
    printf("Usunieto pilkarza z druzyny.\n");
}
void utworz_lige_i_generuj_mecze() 
{
    if (liczba_druzyn < 2) 
    {
        printf("Blad: Potrzeba co najmniej 2 druzyn w systemie, aby utworzyc lige.\n");
        return;
    }
    int kat_wybor;
    printf("Wybierz kategorie ligi (0 - TRAMPKARZ, 1 - JUNIOR, 2 - SENIOR): ");
    scanf("%d", &kat_wybor);
    if (kat_wybor < 0 || kat_wybor > 2) 
    {
        printf("Nieprawidlowa kategoria.\n");
        return;
    }
    enum Kategoria wybrana_kat = (enum Kategoria)kat_wybor;
    int pasujace[MAX_DRUZYN];
    int ile_pasujacych = 0;
    for (int i = 0; i < liczba_druzyn; i++) 
    {
        if (druzyny[i].kategoria == wybrana_kat) 
        {
            pasujace[ile_pasujacych++] = i;
        }
    }

    if (ile_pasujacych < 2) 
    {
        printf("Blad: Znaleziono tylko %d druzyn(y) w kategorii %s. Wymagane minimum 2.\n",
               ile_pasujacych, nazwa_kategorii(wybrana_kat));
        return;
    }

    liga.aktywna = 1;
    liga.kategoria = wybrana_kat;
    liga.liczba_druzyn = ile_pasujacych;
    for (int i = 0; i < ile_pasujacych; i++)
    {
        liga.indeksy_druzyn[i] = pasujace[i];
    }
    liga.liczba_meczow = 0;
    for (int i = 0; i < liga.liczba_druzyn; i++) 
    {
        for (int j = i + 1; j < liga.liczba_druzyn; j++) 
        {
            if (liga.liczba_meczow < MAX_MECZOW) 
            {
                liga.mecze[liga.liczba_meczow].id_druzyny1 = liga.indeksy_druzyn[i];
                liga.mecze[liga.liczba_meczow].id_druzyny2 = liga.indeksy_druzyn[j];
                liga.mecze[liga.liczba_meczow].stan = ZAPLANOWANY;
                liga.liczba_meczow++;
            }
        }
    }
    for (int i = liga.liczba_meczow - 1; i > 0; i--) 
    {
        int j = rand() % (i + 1);
        struct Mecz temp = liga.mecze[i];
        liga.mecze[i] = liga.mecze[j];
        liga.mecze[j] = temp;
    }
    printf("Utworzono lige kategorii %s (%d druzyn) i wylosowano terminarz (%d meczow).\n",
           nazwa_kategorii(liga.kategoria), liga.liczba_druzyn, liga.liczba_meczow);
}
void wyswietl_lige() 
{
    if (!liga.aktywna) 
    {
        printf("Liga nie zostala jeszcze utworzona.\n");
        return;
    }
    printf("\n=== LIGA KATEGORII: %s ===\n", nazwa_kategorii(liga.kategoria));
    printf("Uczestnicy: ");
    for (int i = 0; i < liga.liczba_druzyn; i++) 
    {
        printf("%s%s", druzyny[liga.indeksy_druzyn[i]].nazwa,
               (i < liga.liczba_druzyn - 1) ? ", " : "\n");
    }
    printf("\n--- Terminarz i wyniki ---\n");
    for (int i = 0; i < liga.liczba_meczow; i++) 
    {
        wypisz_mecz(liga.mecze[i], i);
    }
}
void rozstrzygnij_lub_odwolaj_mecz() 
{
    if (!liga.aktywna || liga.liczba_meczow == 0) 
    {
        printf("Brak wygenerowanych meczow w lidze.\n");
        return;
    }
    wyswietl_lige();
    int m_idx;
    printf("\nPodaj numer meczu (#) do obslugi: ");
    scanf("%d", &m_idx);
    if (m_idx < 0 || m_idx >= liga.liczba_meczow) 
    {
        printf("Nieprawidlowy numer meczu.\n");
        return;
    }
    if (liga.mecze[m_idx].stan != ZAPLANOWANY) 
    {
        printf("Blad: Ten mecz ma juz ustalony stan koncowy (%s) i nie moze byc zmieniony!\n",
               liga.mecze[m_idx].stan == ROZEGRANY ? "ROZEGRANY" : "ODWOLANY");
        return;
    }
    int akcja;
    printf("Wybierz akcje (1 - Wpisz wynik, 2 - Odwolaj mecz): ");
    scanf("%d", &akcja);
    if (akcja == 1) 
    {
        int g1, g2;
        printf("Gole dla %s: ", druzyny[liga.mecze[m_idx].id_druzyny1].nazwa);
        scanf("%d", &g1);
        printf("Gole dla %s: ", druzyny[liga.mecze[m_idx].id_druzyny2].nazwa);
        scanf("%d", &g2);
        if (g1 < 0 || g2 < 0) 
        {
            printf("Blad: Liczba goli nie moze byc ujemna.\n");
            return;
        }
        liga.mecze[m_idx].stan = ROZEGRANY;
        liga.mecze[m_idx].szczegoly.wynik.gole1 = g1;
        liga.mecze[m_idx].szczegoly.wynik.gole2 = g2;
        if (g1 > g2) 
        {
            liga.mecze[m_idx].szczegoly.wynik.rezultat_pierwszej = WYGRANA;
        } 
        else if (g1 < g2) 
        {
            liga.mecze[m_idx].szczegoly.wynik.rezultat_pierwszej = PRZEGRANA;
        } 
        else 
        {
            liga.mecze[m_idx].szczegoly.wynik.rezultat_pierwszej = REMIS;
        }

        printf("Zapisano wynik meczu. Rezultat pierwszej druzyny: %s.\n",
               nazwa_rezultatu(liga.mecze[m_idx].szczegoly.wynik.rezultat_pierwszej));
    } 
    else if (akcja == 2) 
    {
        liga.mecze[m_idx].stan = ODWOLANY;
        printf("Podaj powod odwolania (bez spacji lub uzyj _): ");
        scanf("%49s", liga.mecze[m_idx].szczegoly.powod_odwolania);
        printf("Mecz zostal odwolany.\n");
    } 
    else 
    {
        printf("Nieznana akcja.\n");
    }
}
int main() 
{
    srand((unsigned int)time(NULL));
    demonstracja_etap1_etap2();
    int wybor;
    do {
        printf("\n=== SYSTEM EWIDENCJI LIGI PILKARSKIEJ ===\n");
        printf("1. Dodaj pilkarza (%d/%d)\n", liczba_pilkarzy, MAX_PILKARZY);
        printf("2. Edytuj pilkarza\n");
        printf("3. Usun pilkarza\n");
        printf("4. Wyswietl wszystkich pilkarzy\n");
        printf("5. Dodaj druzyne (%d/%d)\n", liczba_druzyn, MAX_DRUZYN);
        printf("6. Przypisz pilkarza do druzyny\n");
        printf("7. Usun pilkarza z druzyny\n");
        printf("8. Wyswietl wszystkie druzyny\n");
        printf("9. Utworz lige i wygeneruj losowy terminarz\n");
        printf("10. Wpisz wynik lub odwolaj mecz\n");
        printf("11. Wyswietl terminarz i wyniki ligi\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");
        if (scanf("%d", &wybor) != 1) 
        {
            while (getchar() != '\n');
            wybor = -1;
            continue;
        }
        switch (wybor) 
        {
            case 1: dodaj_pilkarza(); break;
            case 2: edytuj_pilkarza(); break;
            case 3: usun_pilkarza(); break;
            case 4:
                if (liczba_pilkarzy == 0) printf("Brak pilkarzy.\n");
                for (int i = 0; i < liczba_pilkarzy; i++) wypisz_pilkarza(i);
                break;
            case 5: dodaj_druzyne(); break;
            case 6: przypisz_pilkarza_do_druzyny(); break;
            case 7: usun_pilkarza_z_druzyny(); break;
            case 8:
                if (liczba_druzyn == 0) printf("Brak druzyn.\n");
                for (int i = 0; i < liczba_druzyn; i++) wypisz_druzyne(i);
                break;
            case 9: utworz_lige_i_generuj_mecze(); break;
            case 10: rozstrzygnij_lub_odwolaj_mecz(); break;
            case 11: wyswietl_lige(); break;
            case 0: printf("Zamykanie systemu.\n"); break;
            default: printf("Nieprawidlowa opcja.\n");
        }
    } while (wybor != 0);
    return 0;
}