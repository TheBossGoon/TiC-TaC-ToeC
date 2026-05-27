#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <string.h> 
#include <ctype.h>
#include <math.h>
 
// function prototypes
void CommandsMenu();
void CommandsIngame(char szimb);
char *UjJatekBeallitas(int *meret);
void Jatek(char *jatekmap, int meret);
char *Betoltes(int *meret);
void JatekMentese(char *jatekmap, int meret);
int Ellenorzes(char *ellenorzesmap, int meret, char szimb);
void PalyaKirajzol(char *jatekmap, int meret);
 
char userInp[25];
 
// statisztikak
short OWins = 0;
short XWins = 0;
short draws = 0;
 
int main(){
    printf("Udv a Morgo-fele Amoba jatekban, avagy a \"Tic-Tac-Toe\"-ban\n");
 
    while(true){
        CommandsMenu();
        printf("Statisztikak: O gyozelmek: %d | X gyozelmek: %d | Dontetlen: %d\n", OWins, XWins, draws);
        printf(">");
        fgets(userInp, 25, stdin);
        userInp[strlen(userInp)-1] = '\0';
 
        if (strcasecmp(userInp, "exit") == 0 || strcasecmp(userInp, "kilepes") == 0){
            break;
        }
        else if(strcasecmp(userInp, "uj jatek") == 0 || strcasecmp(userInp, "uj") == 0){
            int meret = 0;
            char *map = UjJatekBeallitas(&meret);
            if (map != NULL){
                Jatek(map, meret);
                free(map);
            }
        }
        else if(strcasecmp(userInp, "jatek betoltese") == 0 || strcasecmp(userInp, "betoltes") == 0){
            int meret = 0;
            char *map = Betoltes(&meret);
            if (map != NULL){
                Jatek(map, meret);
                free(map);
            }
        }
        else{
            printf("Sajnalom, de nem ertettem ezt az utasitast.\n");
        }
    }
 
    printf("\nKoszonom, hogy ezt a programot hasznalta!\n");
    return 0;
}
 
void CommandsMenu(){
    printf("\nLehetseges funkciok:\n");
    printf("\t\"uj jatek\" vagy \"uj\" paranccsal uj jatekot indit.\n");
    printf("\t\"jatek betoltese\" vagy \"betoltes\" paranccsal be tud tolteni egy mar elkezdett jatekot.\n");
    printf("\t\"kilepes\" vagy \"exit\" paranccsal ki tud lepni a programbol.\n\n");
}
 
void CommandsIngame(char szimb){
    printf("\nLehetseges opciok:\n");
    printf("\t\"jatek mentese\" vagy \"mentes\" paranccsal elmenti a jatekot jelenlegi allapotban.\n");
    printf("\t\"lepes\" paranccsal rak egyet a sajat szimbolumabol. Jelenleg: %c\n", szimb);
    printf("\t\"kilepes\" vagy \"exit\" paranccsal ki tud lepni a jatekbol.\n\n");
}
 
// Visszaad egy dinamikusan allokalt, uresre inicializalt palya-tombott.
// A meret valtozot a megadott palya-meret alapjan toltik ki.
char *UjJatekBeallitas(int *meret){
    int ujmapsize = 0;
    printf("Mekkora palyan szeretne jatszani? (pl. 3 egy 3x3-as palyahoz)\n>");
    scanf("%d", &ujmapsize);
    while((getchar()) != '\n');
 
    if (ujmapsize < 2){
        printf("A palya merete legalabb 2 kell legyen!\n");
        return NULL;
    }
 
    *meret = ujmapsize;
    char *map = malloc(sizeof(char) * ujmapsize * ujmapsize);
    if (map == NULL){
        printf("Memoria hiba!\n");
        return NULL;
    }
 
    // Uresen inicializaljuk a jatekpalya cellait
    for(int i = 0; i < ujmapsize * ujmapsize; i++){
        map[i] = ' ';
    }
    return map;
}
 
// Kirajzolja a jatekpalya aktualis allapotat
void PalyaKirajzol(char *jatekmap, int meret){
    printf("\n");
    // Szamsor a teteje
    printf("   ");
    for(int k = 1; k <= meret; k++){
        printf(" %d  ", k);
    }
    printf("\n");
 
    for(int i = 0; i < meret; i++){
        // Elvalaszto sor
        printf("   ");
        for(int k = 0; k < meret; k++){
            printf("+---");
        }
        printf("+\n");
 
        // Sor szama es cellak
        printf("%2d ", i + 1);
        for(int j = 0; j < meret; j++){
            printf("| %c ", jatekmap[i * meret + j]);
        }
        printf("|\n");
    }
 
    // Also elvalaszto sor
    printf("   ");
    for(int k = 0; k < meret; k++){
        printf("+---");
    }
    printf("+\n\n");
}
 
// Ellenorzi, hogy az adott szimbolum nyert-e.
// Visszateresi ertekek: 1 = nyert, 2 = dontetlen, 0 = meg folyik a jatek
int Ellenorzes(char *ellenorzesmap, int meret, char szimb){
    // Soronkent ellenorzes
    for(int i = 0; i < meret; i++){
        bool sorokNyer = true;
        for(int j = 0; j < meret; j++){
            if(ellenorzesmap[i * meret + j] != szimb){
                sorokNyer = false;
                break;
            }
        }
        if(sorokNyer) return 1;
    }
 
    // Oszloponkent ellenorzes
    for(int j = 0; j < meret; j++){
        bool oszlopNyer = true;
        for(int i = 0; i < meret; i++){
            if(ellenorzesmap[i * meret + j] != szimb){
                oszlopNyer = false;
                break;
            }
        }
        if(oszlopNyer) return 1;
    }
 
    // Foatlo ellenorzes (bal felso -> jobb also)
    bool foatloNyer = true;
    for(int i = 0; i < meret; i++){
        if(ellenorzesmap[i * meret + i] != szimb){
            foatloNyer = false;
            break;
        }
    }
    if(foatloNyer) return 1;
 
    // Mellekатlo ellenorzes (jobb felso -> bal also)
    bool mellekAtloNyer = true;
    for(int i = 0; i < meret; i++){
        if(ellenorzesmap[i * meret + (meret - 1 - i)] != szimb){
            mellekAtloNyer = false;
            break;
        }
    }
    if(mellekAtloNyer) return 1;
 
    // Dontetlen ellenorzes: nincs-e meg ures cella?
    for(int i = 0; i < meret * meret; i++){
        if(ellenorzesmap[i] == ' ') return 0; // meg folyik a jatek
    }
    return 2; // dontetlen
}
 
void Jatek(char *jatekmap, int meret){
    char szimbolum = 'O';
    int lepesek = 0;
 
    while(true){
        PalyaKirajzol(jatekmap, meret);
        CommandsIngame(szimbolum);
        printf(">");
        fgets(userInp, 25, stdin);
        userInp[strlen(userInp)-1] = '\0';
 
        if(strcasecmp(userInp, "lepes") == 0){
            int sor, oszlop;
            bool ervenyesLepes = false;
 
            while(!ervenyesLepes){
                printf("Melyik sorba? (1-%d)\n>", meret);
                if(scanf("%d", &sor) != 1){ while((getchar())!='\n'); continue; }
                while((getchar())!='\n');
 
                printf("Melyik oszlopba? (1-%d)\n>", meret);
                if(scanf("%d", &oszlop) != 1){ while((getchar())!='\n'); continue; }
                while((getchar())!='\n');
 
                if(sor < 1 || sor > meret || oszlop < 1 || oszlop > meret){
                    printf("Ervenytelen pozicio! Probalja ujra.\n");
                    continue;
                }
 
                int index = (sor - 1) * meret + (oszlop - 1);
                if(jatekmap[index] != ' '){
                    printf("Ez a hely mar foglalt! Probalja ujra.\n");
                    continue;
                }
 
                jatekmap[index] = szimbolum;
                lepesek++;
                ervenyesLepes = true;
            }
 
            int eredmeny = Ellenorzes(jatekmap, meret, szimbolum);
            if(eredmeny == 1){
                PalyaKirajzol(jatekmap, meret);
                printf("*** %c nyert! Gratulalok! ***\n", szimbolum);
                if(szimbolum == 'O') OWins++;
                else XWins++;
                break;
            } else if(eredmeny == 2){
                PalyaKirajzol(jatekmap, meret);
                printf("*** Dontetlen! ***\n");
                draws++;
                break;
            }
 
            // Atkap a masik jatekosra
            szimbolum = (szimbolum == 'O') ? 'X' : 'O';
        }
        else if(strcasecmp(userInp, "kilepes") == 0 || strcasecmp(userInp, "exit") == 0){
            printf("Kilepes a jatekbol...\n");
            break;
        }
        else if(strcasecmp(userInp, "jatek mentese") == 0 || strcasecmp(userInp, "mentes") == 0){
            JatekMentese(jatekmap, meret);
        }
        else{
            printf("Nem ertettem ezt a parancsot.\n");
        }
    }
}
 
// Elmenti a jatekpalya allapotat egy fajlba.
// Format: elso sor = meret, tobbi sor = palya sorai
void JatekMentese(char *jatekmap, int meret){
    char fajlnev[100];
    printf("Mi legyen a mentes neve? (pl. jatek1.txt)\n>");
    fgets(fajlnev, sizeof(fajlnev), stdin);
    fajlnev[strlen(fajlnev)-1] = '\0';
 
    FILE *f = fopen(fajlnev, "w");
    if(f == NULL){
        printf("Nem sikerult megnyitni a fajlt: %s\n", fajlnev);
        return;
    }
 
    // Elso sorba a meret, majd palya cellai soronkent
    fprintf(f, "%d\n", meret);
    for(int i = 0; i < meret; i++){
        for(int j = 0; j < meret; j++){
            fprintf(f, "%c", jatekmap[i * meret + j]);
        }
        fprintf(f, "\n");
    }
 
    fclose(f);
    printf("Jatek elmentve ide: %s\n", fajlnev);
}
 
// Betolt egy korabban elmentett jatekot fajlbol.
// Visszaad egy dinamikusan allokalt palya-tombot, a meretet a meret mutatoba irja.
char *Betoltes(int *meret){
    char fajlnev[100];
    printf("Mi a betoltendo mentes neve? (pl. jatek1.txt)\n>");
    fgets(fajlnev, sizeof(fajlnev), stdin);
    fajlnev[strlen(fajlnev)-1] = '\0';
 
    FILE *f = fopen(fajlnev, "r");
    if(f == NULL){
        printf("Nem sikerult megnyitni a fajlt: %s\n", fajlnev);
        return NULL;
    }
 
    int betoltottMeret = 0;
    if(fscanf(f, "%d\n", &betoltottMeret) != 1 || betoltottMeret < 2){
        printf("Ervenytelen mentesi fajl!\n");
        fclose(f);
        return NULL;
    }
 
    *meret = betoltottMeret;
    char *map = malloc(sizeof(char) * betoltottMeret * betoltottMeret);
    if(map == NULL){
        printf("Memoria hiba!\n");
        fclose(f);
        return NULL;
    }
 
    char sor[256];
    for(int i = 0; i < betoltottMeret; i++){
        if(fgets(sor, sizeof(sor), f) == NULL){
            printf("Hiba a fajl olvasasakor!\n");
            free(map);
            fclose(f);
            return NULL;
        }
        for(int j = 0; j < betoltottMeret; j++){
            map[i * betoltottMeret + j] = sor[j];
        }
    }
 
    fclose(f);
    printf("Jatek sikeresen betoltve! (%dx%d palya)\n", betoltottMeret, betoltottMeret);
    return map;
}
 