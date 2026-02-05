#include <stdio.h> // Pour printf
#include <stdlib.h> // Pour l'utilisation de malloc/free si la pile était dynamique, mais ici elle est statique
#include <string.h> // Non utilisé directement, mais souvent inclus pour les chaînes
#include <ctype.h> // Non utilisé dans ce code, mais souvent inclus pour les caractères

/**
 * @brief Échange deux entiers.
 * C'est une fonction utilitaire fondamentale pour de nombreux algorithmes de tri.
 *
 * @param a Pointeur vers le premier entier.
 * @param b Pointeur vers le second entier.
 */
void echanger(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * @brief Fonction de partitionnement pour Quicksort, adaptée pour un tri **décroissant**.
 * Prend le dernier élément comme pivot. Place les éléments plus grands que le pivot
 * à sa gauche, et les éléments plus petits à sa droite.
 *
 * @param tab Le tableau d'entiers à partitionner.
 * @param low L'index de début de la sous-partie du tableau.
 * @param high L'index de fin de la sous-partie du tableau.
 * @return L'index du pivot après le partitionnement.
 */
int partition(int tab[], int low, int high) {
    int pivot = tab[high]; // On choisit le dernier élément comme pivot (peut être n'importe quel élément)
    int i = low - 1;       // Index du plus grand élément trouvé jusqu'à présent (initialisé avant le début du segment)

    // Parcourt les éléments de 'low' jusqu'à l'avant-dernier élément (excluant le pivot)
    for (int j = low; j < high; j++) {
        // Pour un ordre décroissant : si l'élément courant est PLUS GRAND que le pivot,
        // il doit être placé dans la partie "supérieure" (gauche) du tableau.
        if (tab[j] > pivot) {
            i++; // Incrémente l'index pour faire de la place au nouvel "grand" élément
            echanger(&tab[i], &tab[j]); // Échange tab[i] et tab[j]
        }
    }
    // Place le pivot (qui était à tab[high]) à sa position finale correcte
    // Tous les éléments de tab[low] à tab[i] sont maintenant > pivot
    // Tous les éléments de tab[i+1] à tab[high-1] (avant l'échange) sont <= pivot
    echanger(&tab[i + 1], &tab[high]);
    return i + 1; // Retourne l'index final du pivot
}

/**
 * @brief Implémentation de l'algorithme de tri Quicksort **itératif** (non récursif)
 * pour trier un tableau en ordre **décroissant**.
 * Utilise une pile explicite pour gérer les sous-problèmes, remplaçant les appels récursifs.
 *
 * @param tab Le tableau d'entiers à trier.
 * @param n La taille totale du tableau.
 */
void quicksort_iteratif(int tab[], int n) {
    // Pile statique pour stocker les bornes (low et high) des sous-tableaux à trier.
    // La taille 'n' est une approximation de la taille maximale de la pile,
    // suffisante pour éviter les débordements de pile dans la plupart des cas.
    int stack[n];
    int top = -1; // Index du sommet de la pile (-1 signifie pile vide)

    // Initialisation de la pile : Empile l'intervalle initial complet (tout le tableau)
    // On empile d'abord 'low', puis 'high' pour qu'ils soient dépilés dans l'ordre inverse (high, low)
    stack[++top] = 0;     // low pour le tableau complet
    stack[++top] = n - 1; // high pour le tableau complet

    // Tant que la pile n'est pas vide, il y a des sous-problèmes à traiter
    while (top >= 0) {
        // Dépile les bornes de l'intervalle courant (high puis low)
        int high = stack[top--];
        int low = stack[top--];

        // Appelle la fonction de partitionnement sur l'intervalle actuel.
        // 'pi' est l'index où le pivot est placé après partition.
        int pi = partition(tab, low, high);

        // Traitement de la sous-partie gauche (éléments plus grands que le pivot)
        // Si la sous-partie gauche a au moins deux éléments (low < pi - 1),
        // alors empile ses bornes pour un traitement ultérieur.
        if (pi - 1 > low) {
            stack[++top] = low;
            stack[++top] = pi - 1;
        }

        // Traitement de la sous-partie droite (éléments plus petits que le pivot)
        // Si la sous-partie droite a au moins deux éléments (pi + 1 < high),
        // alors empile ses bornes pour un traitement ultérieur.
        if (pi + 1 < high) {
            stack[++top] = pi + 1;
            stack[++top] = high;
        }
    }
}

/**
 * @brief Fonction utilitaire pour afficher un tableau.
 *
 * @param tab Le tableau à afficher.
 * @param n La taille du tableau.
 */
void afficher_tableau(int tab[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", tab[i]);
    }
    printf("\n");
}

/**
 * @brief Programme principal pour tester l'algorithme Quicksort itératif et décroissant.
 */
int main() {
    int tab[] = {25, 17, 31, 13, 2, 88, 7};
    int n = sizeof(tab) / sizeof(tab[0]);

    printf("Tableau original :\n");
    afficher_tableau(tab, n);

    quicksort_iteratif(tab, n); // Appel de la fonction de tri itératif

    printf("\nTableau trie en ordre decroissant :\n");
    afficher_tableau(tab, n);

    // Test avec un autre tableau
    int tab2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n2 = sizeof(tab2) / sizeof(tab2[0]);
    printf("\nTableau original 2 :\n");
    afficher_tableau(tab2, n2);
    quicksort_iteratif(tab2, n2);
    printf("Tableau trie en ordre decroissant 2 :\n");
    afficher_tableau(tab2, n2);

    // Test avec un tableau déjà trié (décroissant)
    int tab3[] = {10, 9, 8, 7, 6};
    int n3 = sizeof(tab3) / sizeof(tab3[0]);
    printf("\nTableau original 3 (deja trie decroissant) :\n");
    afficher_tableau(tab3, n3);
    quicksort_iteratif(tab3, n3);
    printf("Tableau trie en ordre decroissant 3 :\n");
    afficher_tableau(tab3, n3);

    // Test avec un tableau vide
    int tab4[] = {};
    int n4 = 0;
    printf("\nTableau original 4 (vide) :\n");
    afficher_tableau(tab4, n4);
    quicksort_iteratif(tab4, n4);
    printf("Tableau trie en ordre decroissant 4 :\n");
    afficher_tableau(tab4, n4); // Affichera une ligne vide

    // Test avec un seul élément
    int tab5[] = {42};
    int n5 = 1;
    printf("\nTableau original 5 (un seul element) :\n");
    afficher_tableau(tab5, n5);
    quicksort_iteratif(tab5, n5);
    printf("Tableau trie en ordre decroissant 5 :\n");
    afficher_tableau(tab5, n5);


    return 0;
}
