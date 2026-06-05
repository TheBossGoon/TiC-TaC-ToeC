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
void UjJatekBeallitas(char *ujmap);
void Jatek(char *jatekmap);
void Betoltes(char *betoltesmap);
void JatekMentese();
int Ellenorzes(char* ellenorzesmap,char szimb){
    
}

char userInp[25];

// statisztikak
short OWins = 0;
short XWins = 0;
short draws = 0;

// note: akarnam hogy kulon megadja hogy egy specifikus palya mereten mennyi winje van az embernek, de ahhoz memoriat kene allokalni 

int main(){
    printf("Udv a Morgo-fele Amoba jatekban, avagy a \"Tic-Tac-Toe\"-ban\n");

    while(true){
        CommandsMenu();
        printf(">");
        fgets(userInp, 25, stdin);
        userInp[strlen(userInp)-1] = '\0';
        if (strcmpi(userInp, "exit") == 0  || strcmpi(userInp, "kilepes") == 0){ 
            break;
        }
        else if(strcmpi(userInp, "uj jatek") == 0 || strcmpi(userInp, "uj") == 0){
            char *map;
            UjJatekBeallitas(map);
            Jatek(map);
        }
        else if(strcmpi(userInp, "jatek betoltese") == 0 || strcmpi(userInp, "betoltes") == 0){
            char *map;
            Betoltes(map);
            Jatek(map);
        }
        else{
            printf("Sajnalom, de nem ertettem ezt az utasitast.\n");
        }
        //printf("%s", userInp);
    }

    printf("\nKoszonom, hogy ezt a programot hasznalta!");
    return 0;
}

void CommandsMenu(){
    printf("Lehetseges funkciok:\n");
    printf("\t\"uj jatek\" vagy \"uj\" paranccsal uj jatekot indit.\n");
    printf("\t\"jatek betoltese\" vagy \"betoltes\" paranccsal be tud tolteni egy mar elkezdett jatekot.\n");
    printf("\t\"kilepes\" vagy \"exit\" paranccsal ki tud lepni egy jatekbol vagy a programbol teljesen.\n");
}
void CommandsIngame(char szimb){
    printf("Lehetseges opciok:\n");
    printf("\t\"jatek mentese\" vagy \"mentes\" paranccsal elmenti a jatekot jelenlegi allapotban.\n");
    printf("\t\"lepes\" paranccsal rak egyet a sajat szimbolumabol. Jelenleg %c\n", szimb);
    printf("\t\"kilepes\" vagy \"exit\" paranccsal ki tud lepni egy jatekbol vagy a programbol teljesen.\n");
}
void UjJatekBeallitas(char *ujmap){
    int ujmapsize;
    printf("Mekkora palyan szeretne jatszani?\n>");
    scanf("%d", &ujmapsize);
    /* if (strlen(userInp) == 1 && isdigit(atoi(userInp)) == 0){
        if (atoi(userInp) > 0){

        }
        else {
            printf("Nem lehet 1-nel kisebb szam!\n");
            //result = {-1}
        }
    }
    else{
        printf("Nem egy szamot adott meg!\n");
        //result = {-1}
    } */
   ujmap = malloc(sizeof(char) * ujmapsize * ujmapsize);
}
void Jatek(char *jatekmap){
    char szimbolum = 'O';
    while (true)
    {
        int nyert = 0;
        int verticalpos;
        int horizontalpos;
        CommandsIngame(szimbolum);
        printf(">");
        scanf("%s", &userInp);
        if (strcmpi(userInp, "lepes") == 0){
            while(true){
                printf("horizontalis pozicio\n>");
                scanf("%d", &verticalpos);
                while((getchar())!= '\n');
                printf("vertikalis pozicio\n>");
                scanf("%d", &horizontalpos);
                while((getchar())!= '\n');
                if (jatekmap[(verticalpos - 1) * sqrt(sizeof(jatekmap)/sizeof(char)) + horizontalpos] == ' '){
                    jatekmap[(verticalpos - 1) * sqrt(sizeof(jatekmap)/sizeof(char)) + horizontalpos] == 'O';
                    nyert = Ellenorzes(jatekmap, szimbolum);
                    szimbolum = 'X';
                    break;
                } 
            printf("ez a hely foglalt!");
            }
            while(true){
                printf("horizontalis pozicio\n>");
                scanf("%d", &verticalpos);
                while((getchar())!= '\n');
                printf("vertikalis pozicio\n>");
                scanf("%d", &horizontalpos);
                while((getchar())!= '\n');
                if (jatekmap[(verticalpos - 1) * sqrt(sizeof(jatekmap)/sizeof(char)) + horizontalpos] == ' '){
                    jatekmap[(verticalpos - 1) * sqrt(sizeof(jatekmap)/sizeof(char)) + horizontalpos] == 'X';
                    Ellenorzes(jatekmap, szimbolum);
                    szimbolum = 'O';
                    break;
                } 
            printf("ez a hely foglalt!");
            }
        }
        else if(strcmpi(userInp, "kilepes") == 0 || strcmpi(userInp, "exit") == 0){
            break;
        }
        else if(strcmpi(userInp, "jatek mentese") == 0  || strcmpi(userInp, "mentes") == 0){
            JatekMentese();
        }
        else{
            printf("Nem ertettem.");
        }
        
    }
    
}
void Betoltes(char *betoltesmap){

    char betoltottmap[1024] = {0};
    char betoltendomapneve[] = "";
    printf("mi a betoltendo mentes neve? (txt included)\n>");
    scanf("%s", &betoltendomapneve);
    FILE *betoltendofile = fopen(betoltendomapneve, "r");
    fgets(betoltottmap, sizeof(betoltottmap), betoltendofile) != NULL;
    betoltesmap = malloc(sizeof(char) * strlen(betoltottmap) * strlen(betoltottmap));
    while (fgets(betoltottmap, sizeof(betoltottmap), betoltendofile) != NULL){
        for (int i = 0; i < strlen(betoltesmap); i++){
            betoltesmap[i] = betoltottmap[i];
        }
    }
    fclose(betoltendofile);
}
void JatekMentese(){
    
}
void Ellenorzes(char* ellenorzesmap,char szimb){
    int threeinarow = 0;
    int helper = sqrt(sizeof(ellenorzesmap)/sizeof(char));
    for (int j = 0; j < helper; j++){
        for (int k = 0; k < helper; k++){
            if (ellenorzesmap[(j-1) * helper]){

            }
        }
    }
}
