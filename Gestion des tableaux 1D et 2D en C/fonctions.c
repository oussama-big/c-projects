#include <stdio.h>
#include <stdlib.h>
#include <string.h> 


void inverse_tableau(int *tab, int taille);
int trouver_doublon_index(int *tab, int taille);
int* init_2D_tableau_correct(int lignes, int colonnes);
int* transpose_tableau_correct(int *tab, int lignes, int colonnes);
void permutation_circulaire_correcte(int *tab, int taille);
void detruire_tableau_correct(int **tab_ptr);



void afficher_tableau(int *tab, int taille) {
    for (int i = 0; i < taille; i++) {
        printf("%d ", *(tab + i)); 
    }
    printf("\n"); 
};

void afficher_tableau_2D(int *tab, int lignes, int colonnes) {
    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            printf("%d ", *(tab + j + i * colonnes)); 
        }
        printf("\n"); 
    }
}



void inverse_tableau(int *tab, int taille) {
    int p; 
    for (int i = 0; i < taille / 2; i++) {
        p = *(tab + i); 
        *(tab + i) = *(tab + taille - i - 1); 
        *(tab + taille - i - 1) = p; 
    }
}


int trouver_doublon_index(int *tab, int taille) {
    
    for (int i = 0; i < taille; i++) {
        
        for (int j = i + 1; j < taille; j++) {
            if (*(tab + i) == *(tab + j)) {
                return j; 
            }
        }
    }
    return -1; 
}


int* init_2D_tableau_correct(int lignes, int colonnes) {
    
    int *mat = (int *)malloc(sizeof(int) * lignes * colonnes);
    if (mat == NULL) { 
        fprintf(stderr, "Erreur d'allocation memoire pour init_2D_tableau.\n");
        return NULL; 
    }

    printf("Veuillez saisir les elements du tableau 2D:\n");
    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            printf("L'element [%d][%d] = : ", i, j);
            
            if (scanf("%d", (mat + j + i * colonnes)) != 1) { 
                fprintf(stderr, "Erreur de saisie pour l'element [%d][%d]. Liberation memoire.\n", i, j);
                free(mat); 
                return NULL; 
            }
        }
    }
    return mat; 
}



int* transpose_tableau_correct(int *tab, int lignes, int colonnes) {
    
    int *mat = (int *)malloc(sizeof(int) * lignes * colonnes);
    if (mat == NULL) { 
        fprintf(stderr, "Erreur d'allocation memoire pour transpose_tableau.\n");
        return NULL; 
    }

    for (int i = 0; i < lignes; i++) {
        for (int j = 0; j < colonnes; j++) {
            
            *(mat + j * lignes + i) = *(tab + i * colonnes + j);
        }
    }
    return mat; 
}



void permutation_circulaire_correcte(int *tab, int taille) {
    if (taille <= 1) { 
        return;
    }

    int dernier_element = *(tab + taille - 1); 

    
    for (int i = taille - 1; i > 0; i--) {
        *(tab + i) = *(tab + i - 1);
    }

    *tab = dernier_element; 
}



void detruire_tableau_correct(int **tab_ptr) { 
    if (tab_ptr != NULL && *tab_ptr != NULL) {
        free(*tab_ptr); 
        *tab_ptr = NULL;  
    }
}
