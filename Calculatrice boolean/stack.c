#include <stdio.h>  // Pour printf
#include <stdlib.h> // Pour malloc, free
#include <stdbool.h> // Pour le type booléen (true/false)

// Définition de la structure d'une 'boîte' (ou 'nœud') de la pile
// Chaque boîte contient une opération (un caractère) et un pointeur vers la boîte suivante
typedef struct box
{
    char op; // Correction: 'char op;' est plus idiomatique que 'char op[1];' pour un seul caractère
    struct box* next; // Pointeur vers le prochain élément dans la pile
    
} box;

// Définition de la structure de la pile
// Elle contient un pointeur vers le sommet (le dernier élément ajouté) de la pile
typedef struct stack
{
    struct box *top; // Correction: 'top' est le terme standard pour le sommet d'une pile (au lieu de 'peak')
    
} stack;

/**
 * @brief Crée et initialise une nouvelle pile vide.
 * * @return Un pointeur vers la pile nouvellement créée.
 */
stack* create_stack(){
    // Alloue de la mémoire pour la structure stack
    stack *s = (stack *)malloc(sizeof(stack));
    // Vérifie si l'allocation a échoué
    if (s == NULL) {
        perror("Erreur d'allocation mémoire pour la pile");
        exit(EXIT_FAILURE); // Quitte le programme en cas d'échec critique
    }
    // Initialise le pointeur top à NULL, indiquant que la pile est vide
    s->top = NULL;
    return s;
}

/**
 * @brief Vérifie si la pile est vide.
 * * @param s Pointeur vers la pile.
 * @return true si la pile est vide, false sinon.
 */
bool is_empty(stack *s) {
    return s->top == NULL;
}


char peak( stack *stk){
    if(is_empty(stk)){
        return NULL;
    }
    return stk->top->op;
}

/**
 * @brief Ajoute un élément au sommet de la pile.
 * * @param s Pointeur vers la pile.
 * @param op Le caractère de l'opération à ajouter.
 */
void push(stack *s, char op) { // Modification: prend un char directement
    // Alloue de la mémoire pour une nouvelle boîte
    box *new_box = (box *)malloc(sizeof(box));
    // Vérifie si l'allocation a échoué
    if (new_box == NULL) {
        perror("Erreur d'allocation mémoire pour une nouvelle boîte");
        exit(EXIT_FAILURE); // Quitte le programme en cas d'échec critique
    }
    // Assigne la valeur de l'opération à la nouvelle boîte
    new_box->op = op; // Modification: affectation directe
    // Le nouveau nœud pointe vers l'ancien sommet de la pile
    new_box->next = s->top;
    // Le nouveau nœud devient le nouveau sommet de la pile
    s->top = new_box;
}

/**
 * @brief Supprime et retourne l'élément au sommet de la pile.
 * * @param s Pointeur vers la pile.
 * @return Le caractère de l'opération retirée. Retourne '\0' si la pile est vide (avec un message d'erreur).
 */
char pop(stack *s) {
    // Vérifie si la pile est vide avant de tenter de retirer un élément
    if (is_empty(s)) { // Utilisation de la nouvelle fonction is_empty
        printf("Erreur: La pile est vide, impossible de retirer un element.\n");
        return '\0'; // Caractère nul pour indiquer un échec
    }
    // Sauvegarde un pointeur vers l'élément au sommet actuel
    box *temp = s->top;
    // Met à jour le pointeur du sommet vers l'élément suivant
    s->top = s->top->next;
    // Récupère la valeur de l'opération du nœud qui va être retiré
    char popped_value = temp->op;
    // Libère la mémoire de l'ancien nœud du sommet
    free(temp);
    return popped_value;
}

/**
 * @brief Retourne l'élément au sommet de la pile sans le supprimer.
 * * @param s Pointeur vers la pile.
 * @return Le caractère de l'opération au sommet. Retourne '\0' si la pile est vide (avec un message d'erreur).
 */
char peek(stack *s) {
    // Vérifie si la pile est vide
    if (is_empty(s)) {
        printf("Erreur: La pile est vide, impossible de voir l'element du sommet.\n");
        return '\0'; // Caractère nul pour indiquer un échec
    }
    // Retourne la valeur de l'opération au sommet sans la supprimer
    return s->top->op;
}

/**
 * @brief Libère toute la mémoire allouée pour la pile.
 * * @param s Pointeur vers la pile à détruire.
 */
void destroy_stack(stack *s) {
    box *current = s->top;
    box *next_node;
    // Parcourt tous les nœuds et les libère un par un
    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
    // Après avoir libéré tous les nœuds, libère la structure de la pile elle-même
    free(s);
}

/*
// --- Exemple d'utilisation (pour tester le code) ---
int main() {
    stack *my_stack = create_stack();

    printf("Est la pile vide? %s\n", is_empty(my_stack) ? "Oui" : "Non");

    push(my_stack, 'A');
    printf("Pushed 'A'. Top: %c\n", peek(my_stack));
    push(my_stack, 'B');
    printf("Pushed 'B'. Top: %c\n", peek(my_stack));
    push(my_stack, 'C');
    printf("Pushed 'C'. Top: %c\n", peek(my_stack));

    printf("Est la pile vide? %s\n", is_empty(my_stack) ? "Oui" : "Non");

    printf("Popped: %c\n", pop(my_stack));
    printf("Current top: %c\n", peek(my_stack));

    printf("Popped: %c\n", pop(my_stack));
    printf("Current top: %c\n", peek(my_stack));

    printf("Popped: %c\n", pop(my_stack));
    printf("Current top: %c\n", peek(my_stack)); // Ceci affichera une erreur car la pile est vide

    printf("Popped: %c\n", pop(my_stack)); // Ceci affichera une erreur car la pile est vide

    printf("Est la pile vide? %s\n", is_empty(my_stack) ? "Oui" : "Non");

    destroy_stack(my_stack);
    printf("Pile detruite.\n");

    return 0;
}
*/
