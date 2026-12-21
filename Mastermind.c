/*
 * NUMP1 - Projet Mastermind
 * Base de code fournie
 *
 * Compilation : gcc -Wall -o mastermind mastermind.c
 * Utilisation : ./mastermind              (propositions au clavier)
 *               ./mastermind game_1.txt   (deroule lu depuis un fichier)
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//Can be modified
#define VALUE    6    
#define PIN      4     
#define CHANCES  12    

// Déclaration des fonctions appelées avant d'être défini

int power(int nombre,int puissance);

char* combinaison(int ind);

char* machine_optimal(int* CAND);

// Donne le résulatat de la proposition au jeu du Mastermind

void compute_result(char* solution, char* proposition, char* result) {
    int X_amount = 0;
    int ignore[PIN] = {};
    int used[PIN] = {};
    int O_amount = 0;
    for (int i=0; i<PIN; i++) {
        if (solution[i] == proposition[i]) {
            X_amount += 1;
            ignore[i] = 1;
        }
    }
    for (int i=0; i<PIN; i++) {
        if (ignore[i] == 0) {
            for (int j=0; j<PIN; j++) {
                if (!ignore[j] && !used[j] && solution[j] == proposition[i]) {
                    O_amount += 1;
                    used[j] = 1;
                    break;
                }
            }
        }
    }
    for (int i=0; i<PIN; i++) {
        if (X_amount != 0) {
            result[i] = 'X';
            X_amount -= 1;
        }
        else if (O_amount != 0) {
            result[i] = 'O';
            O_amount -= 1;
        }
        else {
            result[i] = '_';
        }
    }
    result[PIN] = '\0';
}

// Vérifie si les entrées de l'utilisateur sont correctes

void verif_proposition(FILE* input, char* proposition) {
    int proposition_invalide = 1;
    while (proposition_invalide) {
        if (fscanf(input, "%s", proposition) != 1) {
            break;
        }
        proposition_invalide = 0;
        if (proposition[PIN] != '\0') {
                printf("Proposition invalide, veuillez entrer une nouvelle proposition :");
                proposition_invalide = 1;
                continue;
        }
        printf("Proposition :%s\n", proposition);
        for (int j = 0; j < PIN; j++) {
            if (proposition[j] < 48 || proposition[j] > VALUE + 48) {
                printf("Proposition invalide, veuillez entrer une nouvelle proposition : ");
                proposition_invalide = 1;
                break;
            }
        }
    }
    return;
}

// Propose des valeurs aléatoire de proposition au jeu du Mastermind

void machine_random(char* solution, char* proposition, char* result){
    int essaie = CHANCES;
    while(essaie!=0){
        for(int i=0; i<PIN;i++){
            int x = rand()%VALUE;
            proposition[i]='0'+x;
        }
        proposition[PIN] = '\0';
        compute_result(solution,proposition,result);
        if(strcmp(result, "XXXX") == 0){
            printf("gagné en : %d coups", CHANCES - essaie);
        }
        essaie-=1;
    }
}

// Calcul le score d'une proposition par rapport à la solution au jeu du Mastermind

int compute_score(char* S,char* P) {
    int X_amount = 0;
    int O_amount = 0;
    char* result = malloc((PIN+1)*sizeof(char));
    compute_result(S,P,result);
    for (int i=0; i<PIN; i++) {
        if (result[i] == 'X') {
            X_amount += 1;
        }
        else if (result[i] == 'O') {
            O_amount += 1;
        }
    }
    free(result);
    return 10*X_amount + O_amount;
}

// élimine les candidats/propositions par l'algorithme de la question 3.2.2 et 3.3.3

char* machine_eliminate(char* S){
    int taille=power(VALUE,PIN);        // on définit la taille de CAND
    int CAND[taille]={};                // oninitialise la taille du tableau
    for(int j=0;j<taille;j++){
        CAND[j]=1;                      //on initialise chaque valeur a 1
    }
    srand(time(NULL));                  // Proposition aléatoire 
    int x = rand()%power(VALUE,PIN);
    char* P = combinaison(x);
    int s=compute_score(S,P);
    int essaie=1;
    while(s!=40 && essaie< CHANCES){
        for(int i=0;i<taille;i++){      // on met a 0 les candidats éliminés
            char* C = combinaison(i);
            if(compute_score(C,P)!=s){
                CAND[i]=0;
            }
            free(C);
        }
        /*for(int j=0;j<taille;j++){      // on determine le nouveau P Q3.2.2
            if(CAND[j]!=0){
                free(P);
                P = combinaison(j);
                break;
            }
        }*/
        free(P);
        P = machine_optimal(CAND);             // on determine le nouveau P Q3.2.3
        printf("%s",P);
        s=compute_score(S,P);
        essaie+=1;
        printf("%d\n",s!=40 && essaie< CHANCES);
    }
    if (s == 40) {
        return P;
    }
    else {return NULL;}
}

// Determine une combinaison a partir d'un indice

char* combinaison(int indice){                     
    char* C = malloc(PIN + 1);
    for (int i = PIN - 1; i >= 0; i--) {
        C[i] = '0' + indice % VALUE;
        indice /= VALUE;
    }
    C[PIN] = '\0';
    return C;
}

// Détermine le maximum de la ligne "ligne" du tableau "TAB" 

int max_ligne(int* TAB, int ligne) {
        int max = 0;
        for (int j = 0; j < 41; j++) {
            if (*(TAB + ligne*41 + j) >= max) {
                max = *(TAB + ligne*41 + j);
            }
        }
        return max;
}

// Détermine l'indice du minimum du tableau "TAB"

int indice_min(int* TAB) {
    int val_min = *(TAB);
    int indice_min = 0;
    for (int i = 1; i < power(VALUE,PIN); i++) {
        if (*(TAB + i) < val_min) {
            val_min = *(TAB + i);
            indice_min = i;
        }
    }
    return indice_min;
}

// Détermine le futur candidat optimal pour réduire le nombre d'essaidans le fonction machine_eliminate

char* machine_optimal(int* CAND){

    // Renvoie C si un seul candidat restant

    int nb_un = 0;
    int index = 0;
    for (int i =0; i<power(VALUE,PIN); i++){
        if (*(CAND + i) == 1) {
            nb_un += 1;
            index = i;
        }
    }
    if (nb_un == 1) {
        return combinaison(index);
    }


    int TAB[power(VALUE,PIN)*41] = {};
    for (int i = 0; i < power(VALUE,PIN); i++) {
        for (int j = 0; j < power(VALUE,PIN); j++) {
            if (CAND[j] == 1) {
                char* a = combinaison(i);
                char* b = combinaison(j);
                int S = compute_score(a,b);
                *(TAB + i*41 + S) = *(TAB + i*41 + S) + 1;      // Incrémente le nombre de candidats donnant le score S si on joue la combinaison i
                free(a);
                free(b);
            }
        }
    }
    int MAX[power(VALUE,PIN)*41] = {};
    for (int i = 0; i < power(VALUE,PIN); i++) {
        MAX[i] = max_ligne(TAB,i);                              // retroune le maximum de chaque ligne
    }
    return combinaison(indice_min(MAX));
}

// Renvoie "nombre" à la puiissance "puissance"

int power(int nombre,int puissance) {
    int r = 1;
    for (int i=0;i<puissance;i++) {
        r = r * nombre;
    }
    return r;
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    char solution[PIN+1] = "";
    char proposition[PIN+1] = "";
    char result[PIN+1] = "";
    FILE* input = stdin;                                //read on standard input (keyboard)
    
    if (argc > 1) {                                     //If filename specified
        input = fopen(argv[1],"r");
        if (!input) {
            printf("File incorrect %s\n", argv[1]);
            return 1;
        }
    }
    
    // Génère une solution aléatoire

    if (argc > 1) {
        fscanf(input, "%s", solution);
        printf("Solution (file) : %s\n", solution);
    }
    else {
        for (int i = 0; i < PIN; i++) {
            solution[i] = '0' + rand() % VALUE;
            solution[PIN] = '\0';
        }
    }

    printf("solution : %s\n",solution);

    int Mode_de_jeu = 2;

    while (Mode_de_jeu != 1 && Mode_de_jeu != 0) {
        printf("jouer (0), laisser l'ordinateur jouer (1) : "); // Détermine le mode de jeu
        fscanf(input, "%d", &Mode_de_jeu);
    }

    if (Mode_de_jeu != 0) {
        //machine_random(solution, proposition, result);        // proposition aléatoire
        char* machine_solution = machine_eliminate(solution);
        printf("%s\n",machine_solution);                        // proposition suivant l'algorithme question 3.2.2 et 3.2.3
        free(machine_solution);
        return 0;
    } 

    for (int i=0; i<CHANCES; i++) {
        
        // vérifie l'entrée de l'utilisateur

        verif_proposition(input, proposition);

        if (argc > 1) {
            //Read from file
            if (fscanf(input, "%s", result) != 1) {
                break;
            }
            printf("Result (file) : %s\n", result);
        }
        else {
            char* result;
        }

        // donne le résultat de la proposition

        compute_result(solution, proposition, result);

        // vérifie si gagné !

        if (strcmp(result, "XXXX") == 0){
            printf("You Won !");
            break;
        }
        printf("%s\n", result);
    }

    if (argc>1) {
        fclose(input);
    }
    return 0;
}