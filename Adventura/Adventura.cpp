// adventura.c
// Textová adventura s načítáním mapy ze souboru
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

//add_andr – pro barevný text (jen Windows, ale funguje v konzoli VS)
#include <windows.h>
#define COL_RESET    7
#define COL_GREEN    10
#define COL_RED      12
#define COL_YELLOW   14
#define COL_CYAN     11

void setColor(int color) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color); }

#define SAVE_FILE "save.txt"
#define MAP_FILE "map.txt"
#define MAX_LOCATIONS 20

typedef struct {
    int id;
    char name[50];
    char description[200];
    char options[200];
} Location;

typedef struct {
    char name[50];
    int location;
} Player;

int running = 1;
Location map[MAX_LOCATIONS];
int map_count = 0;

//add_andr – krásný header s jménem, kroky a klíčem
void showHeader(const Player* p, int kroky, int klic) {
    setColor(COL_CYAN);
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("  HRAC: %-20s   KROKY: %-4d   KLIC: %s          \n",
        p->name, kroky, klic ? "ANO" : "NE ");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    setColor(COL_RESET);
}

// --------------------- ULOZENI A NACITANI ---------------------
void saveGame(const Player* p) {
    FILE* f = fopen(SAVE_FILE, "w");
    if (!f) {
        setColor(COL_RED);
        printf("Chyba pri ukladani hry!\n");
        setColor(COL_RESET);
        return;
    }
    fprintf(f, "%s\n%d\n", p->name, p->location);
    fclose(f);
}

bool loadGame(Player* p) {
    FILE* f = fopen(SAVE_FILE, "r");
    if (!f) return false;
    if (fscanf(f, "%49s", p->name) != 1) { fclose(f); return false; }
    if (fscanf(f, "%d", &p->location) != 1) { fclose(f); return false; }
    fclose(f);
    return true;
}

// --------------------- MAPA ---------------------
bool loadMap(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        setColor(COL_RED);
        printf("Soubor s mapou (%s) nelze otevrit!\n", filename);
        setColor(COL_RESET);
        return false;
    }
    char line[512];
    while (fgets(line, sizeof(line), f) != NULL) {
        if (line[0] == '#' || strlen(line) < 5) continue;
        Location loc;
        char* token = strtok(line, "|");
        if (!token) continue;
        loc.id = atoi(token);
        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(loc.name, token, sizeof(loc.name));
        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(loc.description, token, sizeof(loc.description));
        token = strtok(NULL, "\n");
        if (!token) strcpy(loc.options, "");
        else strncpy(loc.options, token, sizeof(loc.options));
        map[map_count++] = loc;
        if (map_count >= MAX_LOCATIONS) break;
    }
    fclose(f);
    return true;
}

void showLocation(int id) {
    for (int i = 0; i < map_count; i++) {
        if (map[i].id == id) {
            setColor(COL_YELLOW);
            printf("\n--- %s ---\n", map[i].name);
            setColor(COL_RESET);
            printf("%s\n", map[i].description);
            if (strlen(map[i].options) > 0)
                printf("Moznosti: %s\n", map[i].options);
            return;
        }
    }
    setColor(COL_RED);
    printf("\nNeznama lokace %d!\n", id);
    setColor(COL_RESET);
}

// --------------------- BONUS – PRVOČÍSLA ---------------------
int jePrvocislo(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}

int ukolPrvocisla(void) {
    int cislo = rand() % 50 + 10;
    printf("Dostal jsi cislo %d.\n", cislo);
    printf("Zadej tri nejblizsi nasledujici prvocisla (oddelena mezerou):\n");
    int spravne[3];
    int nalezene = 0;
    int test = cislo + 1;
    while (nalezene < 3) {
        if (jePrvocislo(test))
            spravne[nalezene++] = test;
        test++;
    }
    int odpoved[3];
    printf("Tvoje odpoved: ");
    if (scanf("%d %d %d", &odpoved[0], &odpoved[1], &odpoved[2]) != 3) return 0;
    for (int i = 0; i < 3; i++)
        if (odpoved[i] != spravne[i]) {
            setColor(COL_RED);
            printf("Spatne. Spravna cisla byla: %d %d %d\n", spravne[0], spravne[1], spravne[2]);
            setColor(COL_RESET);
            return 0;
        }
    setColor(COL_GREEN);
    printf("Vyborne! Vsechna cisla jsou spravne!\n");
    setColor(COL_RESET);
    return 1;
}

// --------------------- HLAVNÍ HRA ---------------------
void play(Player* p) {
    static int vyreseno = 0, klic = 0, utek = 0, duch = 0;
    static int pocet_kroku = 0;

    while (running) {
        pocet_kroku++;
        showHeader(p, pocet_kroku, klic);     //add_andr – status nahoře
        showLocation(p->location);

        if (p->location == 1) {
            printf("Kam chces jit?\n");
            printf("1) Krcma\n2) Radnice\n3) Hrbitov\n4) Ulozit a konec\nVolba: ");
            int volba;
            scanf_s("%d", &volba);
            if (volba == 1) p->location = 2;
            else if (volba == 2) p->location = 3;
            else if (volba == 3) p->location = 4;
            else { saveGame(p); running = 0; }
        }
        else if (p->location == 2) {
            if (!vyreseno) {
                printf("\nVchazis do krcmy. Hostinsky ti vypravi o starostovi,\n");
                printf("ktery ma truhlu plnou zlataku, ale ztratil klic.\n");
                printf("Hostinsky a jeho kamaradi te pozadaji o pomoc s hadankou.\n\n");
                printf("HADANKA:\n");
                printf("Kdyz si pet valecniku chtelo rozdelit zlataky na pet stejnych hromadek,\n");
                printf("zbyly tri zlataky. Kdyz je zkouseli delit na ctyri, zbyly dva.\n");
                printf("Nakonec prisel sesty valecnik, pridal jeden zlatak a vsechni meli stejne\n");
                printf("Kolik zlataku bylo puvodne, pokud jich bylo mene nez 200?\n\n");
                printf("Tvoje odpoved: ");
                int odpoved;
                scanf_s("%d", &odpoved);
                if (odpoved == 59) {
                    setColor(COL_GREEN);
                    printf("Spravne! Hostinsky ti dekuje.\n");
                    setColor(COL_RESET);
                    vyreseno = 1;
                }
                else {
                    setColor(COL_RED);
                    printf("Spatne, zkus priste.\n");
                    setColor(COL_RESET);
                }
                p->location = 1;
            }
            else {
                printf("Nemuzes furt sedet v hospode, vrat se do vesnice.\n");
                p->location = 1;
            }
        }
        else if (p->location == 3) {
            if (vyreseno && !duch) {
                // ... (tvoj původní text beze změny) ...
                int a, b, c; scanf("%d %d %d", &a, &b, &c);
                if (a == 8 && b == 34 && c == 233) {
                    setColor(COL_GREEN);
                    printf("Spravne! Starosta ti rekne, ze mu klic ukryl duch ze hrbitova.\n");
                    setColor(COL_RESET);
                    duch = 1;
                }
                else {
                    setColor(COL_RED);
                    printf("To neni spravne.\n");
                    setColor(COL_RESET);
                }
                p->location = 1;
            }
            else if (duch && klic) {
                setColor(COL_YELLOW);
                printf("S klicem v ruce vstupujes do radnice...\n");
                setColor(COL_GREEN);
                printf("*** GRATULUJI, VYHRAL JSI ZA %d KROKU! ***\n", pocet_kroku);
                setColor(COL_RESET);
                saveGame(p);
                running = 0;
            }
            else if (utek && !klic) {
                printf("Finalni ukol: prvocisla!\n");
                if (ukolPrvocisla()) {
                    setColor(COL_GREEN);
                    printf("*** Dokazal jsi to! Vyhral jsi za %d kroku! ***\n", pocet_kroku);
                    setColor(COL_RESET);
                    running = 0;
                }
                else {
                    setColor(COL_RED);
                    printf("Nezvladl jsi ukol, koncis ve vezeni.\n");
                    setColor(COL_RESET);
                    p->location = 5;
                }
            }
            else {
                printf("Starosta na tebe nyni nema cas.\n");
                p->location = 1;
            }
        }
        else if (p->location == 4) {
            if (duch) {
                printf("Duch se pta: Jaka je odpoved na zakladni otazku zivota, vesmiru a vubec?\nOdpověď: ");
                int odp;
                scanf_s("%d", &odp);
                if (odp == 42) {
                    setColor(COL_GREEN);
                    printf("Spravne! Duch ti dava klic.\n");
                    setColor(COL_RESET);
                    klic = 1;
                }
                else {
                    setColor(COL_RED);
                    printf("Spatne!\n");
                    setColor(COL_RESET);
                }
                p->location = 1;
            }
            else {
                printf("Na hrbitove je klid...\n");
                p->location = 1;
            }
        }
        else if (p->location == 5) {
            // ... (tvoj původní kód vězení beze změny) ...
        }
        else {
            printf("Neznama lokace.\n");
            p->location = 1;
        }
    }
}

// --------------------- MAIN ---------------------
int main(void) {
    srand((unsigned)time(NULL));
    if (!loadMap(MAP_FILE)) {
        printf("Mapa nenactena, konec programu.\n");
        return 1;
    }

    Player p;
    if (loadGame(&p)) {
        printf("Nalezena ulozena postava: %s (pozice %d)\nPokracovat? (a/n): ", p.name, p.location);
        char c;
        scanf(" %c", &c);
        if (c != 'a' && c != 'A') {
            printf("Zadej nove jmeno: ");
            scanf("%49s", p.name);
            p.location = 1;
        }
    }
    else {
        printf("Zadej jmeno postavy: ");
        scanf("%49s", p.name);
        p.location = 1;
    }

    play(&p);
    printf("Konec hry. Stav ulozen.\n");
    return 0;
}