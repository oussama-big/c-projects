#include <stdio.h> // Pour les fonctions d'entrée/sortie (printf)

/**
 * @brief Réorganise un sous-arbre pour maintenir la propriété de tas (max-heap).
 * Cette fonction est récursive et s'assure que le plus grand élément est à la racine.
 *
 * @param arr Le tableau représentant le tas.
 * @param n La taille actuelle du tas (nombre d'éléments non triés).
 * @param i L'index de la racine du sous-arbre à "heapifier".
 */
void heapify(int arr[], int n, int i) {
    int largest = i;     // Initialise 'largest' comme la racine
    int left = 2 * i + 1;  // Index du fils gauche
    int right = 2 * i + 2; // Index du fils droit

    // Si le fils gauche est plus grand que la racine actuelle
    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }

    // Si le fils droit est plus grand que le plus grand élément trouvé jusqu'à présent (racine ou fils gauche)
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    // Si le plus grand élément n'est pas la racine (c'est-à-dire qu'un fils est plus grand)
    if (largest != i) {
        // Échange la racine avec le plus grand fils
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        // Applique récursivement 'heapify' sur le sous-arbre affecté
        heapify(arr, n, largest);
    }
}

/**
 * @brief Implémentation de l'algorithme de tri HeapSort (tri par tas).
 * Trie un tableau d'entiers en ordre croissant en utilisant la structure de tas.
 *
 * @param arr Le tableau d'entiers à trier.
 * @param n La taille du tableau.
 */
void heapSort(int arr[], int n) {
    // Étape 1 : Construire un tas (max-heap).
    // On commence de la dernière branche non feuille (n/2 - 1) et on remonte vers la racine (index 0).
    // Chaque sous-arbre est "heapifié" pour s'assurer qu'il respecte la propriété de tas.
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    // Étape 2 : Extraire les éléments un par un du tas.
    // Après la construction du tas, le plus grand élément est à la racine (arr[0]).
    // On l'échange avec le dernier élément non trié, puis on "heapifie" le tas réduit.
    for (int i = n - 1; i > 0; i--) {
        // Échange l'élément courant (le plus grand) avec le dernier élément du tas
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        // Applique 'heapify' à la nouvelle racine (arr[0]) sur le tas réduit
        // La taille du tas est maintenant 'i' (l'élément échangé est considéré comme trié)
        heapify(arr, i, 0);
    }
}

/**
 * @brief Fonction utilitaire pour afficher le contenu d'un tableau.
 *
 * @param arr Le tableau à afficher.
 * @param n La taille du tableau.
 */
void afficher(int arr[], int n) {
    for (int i = 0; i < n; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/**
 * @brief Fonction principale pour tester l'algorithme HeapSort.
 */
int main() {
    // Test 1: Tableau général
    int tab1[] = {12, 11, 13, 5, 6, 7};
    int n1 = sizeof(tab1) / sizeof(tab1[0]);

    printf("Tableau initial 1 :\n");
    afficher(tab1, n1);

    heapSort(tab1, n1);

    printf("Tableau trie avec HeapSort 1 :\n");
    afficher(tab1, n1);

    // Test 2: Tableau déjà trié
    int tab2[] = {1, 2, 3, 4, 5, 6};
    int n2 = sizeof(tab2) / sizeof(tab2[0]);

    printf("\nTableau initial 2 (deja trie) :\n");
    afficher(tab2, n2);

    heapSort(tab2, n2);

    printf("Tableau trie avec HeapSort 2 :\n");
    afficher(tab2, n2);

    // Test 3: Tableau trié en ordre inverse
    int tab3[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int n3 = sizeof(tab3) / sizeof(tab3[0]);

    printf("\nTableau initial 3 (ordre inverse) :\n");
    afficher(tab3, n3);

    heapSort(tab3, n3);

    printf("Tableau trie avec HeapSort 3 :\n");
    afficher(tab3, n3);

    // Test 4: Tableau avec des éléments dupliqués
    int tab4[] = {4, 2, 8, 2, 4, 1};
    int n4 = sizeof(tab4) / sizeof(tab4[0]);

    printf("\nTableau initial 4 (elements dupliques) :\n");
    afficher(tab4, n4);

    heapSort(tab4, n4);

    printf("Tableau trie avec HeapSort 4 :\n");
    afficher(tab4, n4);

    // Test 5: Tableau vide
    int tab5[] = {};
    int n5 = 0;

    printf("\nTableau initial 5 (vide) :\n");
    afficher(tab5, n5); // Affichera une ligne vide

    heapSort(tab5, n5);

    printf("Tableau trie avec HeapSort 5 :\n");
    afficher(tab5, n5); // Affichera une ligne vide

    // Test 6: Tableau avec un seul élément
    int tab6[] = {42};
    int n6 = sizeof(tab6) / sizeof(tab6[0]);

    printf("\nTableau initial 6 (un seul element) :\n");
    afficher(tab6, n6);

    heapSort(tab6, n6);

    printf("Tableau trie avec HeapSort 6 :\n");
    afficher(tab6, n6);

    return 0;
}
