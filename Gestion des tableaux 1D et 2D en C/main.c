#include <stdio.h>
#include <stdlib.h>
#include "fonctions.c"

int main() {
    int taille = 5;
    int tableau[] = {1, 2, 3, 4, 5};
    int *tab_ptr = tableau;
    printf("Tableau original: ");
    afficher_tableau(tab_ptr, taille);

    int index_doublon = trouver_doublon_index(tab_ptr, taille);
    if (index_doublon != -1) {
        printf("Premier doublon trouve a l'index: %d\n", index_doublon);
    } else {
        printf("Aucun doublon trouve.\n");
    }

    printf("Inversion du tableau...\n");

    inverse_tableau(tab_ptr, taille);
    printf("Tableau inverse: ");
    afficher_tableau(tab_ptr, taille);


    permutation_circulaire_correcte(tab_ptr, taille);
    printf("Tableau apres permutation circulaire: ");
    afficher_tableau(tab_ptr, taille);



    int lignes = 2, colonnes = 3;
    int *matrice = init_2D_tableau_correct(lignes, colonnes);
    if (matrice != NULL) {
        printf("Matrice 2D initialisee avec succes.\n");
        afficher_tableau_2D(matrice, lignes, colonnes);
    }

    int *matrice_transposee = transpose_tableau_correct(matrice, lignes, colonnes);

    if (matrice_transposee != NULL) {
        printf("Matrice transposee : \n");
        afficher_tableau_2D(matrice_transposee, colonnes, lignes);
    } else {    
        free(matrice_transposee); // Libération de la mémoire allouée pour la matrice transposée
    }

    free(matrice); // Libération de la mémoire allouée pour la matrice 2D
    printf("Fin du programme.\n");
    // Libération de la mémoire allouée pour le tableau original
    // Note: Le tableau original est statique, donc pas besoin de le libérer.
    // Cependant, si vous aviez alloué dynamiquement, vous utiliseriez free(tab_ptr);
    // free(tab_ptr);
    // Note: Le tableau original est statique, donc pas besoin de le libérer.
    // Cependant, si vous aviez alloué dynamiquement, vous utiliseriez free(tab_ptr);
    // free(tab_ptr);
    

    return 0;
}

