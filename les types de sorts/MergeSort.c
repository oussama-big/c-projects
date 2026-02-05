#include <stdio.h>   // Pour les fonctions d'entrée/sortie (printf)
#include <stdlib.h>  // Pour l'allocation dynamique de mémoire (malloc, free)

/**
 * @brief Fusionne deux sous-tableaux triés en un seul tableau trié.
 * Cette fonction est le cœur de l'algorithme de tri par fusion.
 *
 * @param tab Le tableau principal dans lequel la fusion a lieu.
 * @param gauche L'index de début du premier sous-tableau.
 * @param milieu L'index de fin du premier sous-tableau et début du second sous-tableau - 1.
 * @param droite L'index de fin du second sous-tableau.
 */
void fusion(int tab[], int gauche, int milieu, int droite) {
    // Calcul de la taille des deux sous-tableaux
    int n1 = milieu - gauche + 1;
    int n2 = droite - milieu;

    // Création de tableaux temporaires pour stocker les éléments des sous-tableaux
    int *G = (int *)malloc(n1 * sizeof(int));
    int *D = (int *)malloc(n2 * sizeof(int));

    // Vérification de l'allocation mémoire pour G
    if (G == NULL) {
        fprintf(stderr, "Erreur d'allocation memoire pour le tableau temporaire G.\n");
        // Gérer l'erreur, potentiellement sortir ou retourner un indicateur d'échec
        if (D != NULL) free(D); // Libérer D si alloué avant de quitter
        return;
    }
    // Vérification de l'allocation mémoire pour D
    if (D == NULL) {
        fprintf(stderr, "Erreur d'allocation memoire pour le tableau temporaire D.\n");
        if (G != NULL) free(G); // Libérer G si alloué avant de quitter
        return;
    }

    // Copie des données dans les tableaux temporaires G[] et D[]
    for (int i = 0; i < n1; i++) {
        G[i] = tab[gauche + i];
    }
    for (int j = 0; j < n2; j++) {
        D[j] = tab[milieu + 1 + j];
    }

    // Indices pour les tableaux temporaires et le tableau principal
    int i = 0; // Indice initial du premier sous-tableau (G)
    int j = 0; // Indice initial du second sous-tableau (D)
    int k = gauche; // Indice initial du sous-tableau fusionné dans 'tab'

    // Fusion des tableaux temporaires G[] et D[] dans le tableau principal tab[]
    // Les éléments sont placés dans l'ordre croissant.
    while (i < n1 && j < n2) {
        if (G[i] <= D[j]) { // Si l'élément de G est plus petit ou égal à celui de D
            tab[k++] = G[i++]; // Copier l'élément de G et avancer dans G et tab
        } else { // Sinon (l'élément de D est plus petit)
            tab[k++] = D[j++]; // Copier l'élément de D et avancer dans D et tab
        }
    }

    // Copier les éléments restants de G[], s'il y en a
    while (i < n1) {
        tab[k++] = G[i++];
    }

    // Copier les éléments restants de D[], s'il y en a
    while (j < n2) {
        tab[k++] = D[j++];
    }

    // Libérer la mémoire allouée pour les tableaux temporaires
    free(G);
    free(D);
}

/**
 * @brief Fonction récursive de tri par fusion (Merge Sort).
 * Divise le tableau en deux moitiés, les trie récursivement, puis les fusionne.
 *
 * @param tab Le tableau d'entiers à trier.
 * @param gauche L'index de début du sous-tableau.
 * @param droite L'index de fin du sous-tableau.
 */
void tri_fusion(int tab[], int gauche, int droite) {
    // Condition de base pour la récursion: si le sous-tableau contient plus d'un élément
    if (gauche < droite) {
        // Calcul du milieu du tableau pour le diviser en deux
        // Utilise (droite - gauche) / 2 pour éviter un éventuel débordement si gauche et droite sont très grands
        int milieu = gauche + (droite - gauche) / 2;

        // Tri récursif de la première moitié
        tri_fusion(tab, gauche, milieu);
        // Tri récursif de la seconde moitié
        tri_fusion(tab, milieu + 1, droite);

        // Fusion des deux moitiés triées
        fusion(tab, gauche, milieu, droite);
    }
}

/**
 * @brief Affiche le contenu d'un tableau d'entiers.
 *
 * @param tab Le tableau à afficher.
 * @param taille La taille du tableau.
 */
void afficher(int tab[], int taille) {
    for (int i = 0; i < taille; i++) {
        printf("%d ", tab[i]);
    }
    printf("\n");
}

/**
 * @brief Programme principal pour tester l'algorithme de tri par fusion.
 */
int main() {
    int tab[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(tab) / sizeof(tab[0]);

    printf("Avant tri :\n");
    afficher(tab, n);

    tri_fusion(tab, 0, n - 1); // Appel de la fonction de tri par fusion

    printf("Apres tri fusion croissant :\n");
    afficher(tab, n);

    // Test avec un autre tableau
    int tab2[] = {5, 4, 3, 2, 1, 0, -1};
    int n2 = sizeof(tab2) / sizeof(tab2[0]);
    printf("\nAvant tri 2 :\n");
    afficher(tab2, n2);
    tri_fusion(tab2, 0, n2 - 1);
    printf("Apres tri fusion croissant 2 :\n");
    afficher(tab2, n2);

    // Test avec un tableau déjà trié
    int tab3[] = {1, 2, 3, 4, 5};
    int n3 = sizeof(tab3) / sizeof(tab3[0]);
    printf("\nAvant tri 3 (deja trie) :\n");
    afficher(tab3, n3);
    tri_fusion(tab3, 0, n3 - 1);
    printf("Apres tri fusion croissant 3 :\n");
    afficher(tab3, n3);

    // Test avec un tableau vide
    int tab4[] = {};
    int n4 = 0;
    printf("\nAvant tri 4 (vide) :\n");
    afficher(tab4, n4);
    tri_fusion(tab4, 0, n4 - 1);
    printf("Apres tri fusion croissant 4 :\n");
    afficher(tab4, n4);

    // Test avec un seul élément
    int tab5[] = {99};
    int n5 = 1;
    printf("\nAvant tri 5 (un seul element) :\n");
    afficher(tab5, n5);
    tri_fusion(tab5, 0, n5 - 1);
    printf("Apres tri fusion croissant 5 :\n");
    afficher(tab5, n5);

    return 0;
}
