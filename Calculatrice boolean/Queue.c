#include <stdio.h>  // Pour printf
#include <stdlib.h> // Pour malloc, free
#include <stdbool.h> // Pour le type booléen (true/false)

// Définition de la structure d'un 'nœud' (ou 'maillon') de la queue
// Chaque nœud contient une donnée (ici un caractère) et un pointeur vers le nœud suivant
typedef struct node
{
    char data;          // La donnée stockée dans ce nœud
    struct node* next;  // Pointeur vers le prochain élément dans la queue
    
} node;

// Définition de la structure de la queue
// Elle contient des pointeurs vers le début (front) et la fin (rear) de la queue
typedef struct queue
{
    struct node *front; // Pointeur vers le premier élément de la queue
    struct node *rear;  // Pointeur vers le dernier élément de la queue
    
} queue;


/**
 * @brief Crée et initialise une nouvelle queue vide.
 * * @return Un pointeur vers la queue nouvellement créée.
 */
queue* create_queue(){
    // Alloue de la mémoire pour la structure queue
    queue *q = (queue *)malloc(sizeof(queue));
    // Vérifie si l'allocation a échoué
    if (q == NULL) {
        perror("Erreur d'allocation mémoire pour la queue");
        exit(EXIT_FAILURE); // Quitte le programme en cas d'échec critique
    }
    // Initialise les pointeurs front et rear à NULL, indiquant que la queue est vide
    q->front = NULL;
    q->rear = NULL;
    return q;
}

/**
 * @brief Vérifie si la queue est vide.
 * * @param q Pointeur vers la queue.
 * @return true si la queue est vide, false sinon.
 */
bool is_empty_queue(queue *q) {
    return q->front == NULL;
}

/**
 * @brief Ajoute un élément à la fin de la queue (opération 'enqueue').
 * * @param q Pointeur vers la queue.
 * @param data Le caractère de donnée à ajouter.
 */
void enqueue(queue *q, char data) {
    // Alloue de la mémoire pour un nouveau nœud
    node *new_node = (node *)malloc(sizeof(node));
    // Vérifie si l'allocation a échoué
    if (new_node == NULL) {
        perror("Erreur d'allocation mémoire pour un nouveau nœud de queue");
        exit(EXIT_FAILURE); // Quitte le programme en cas d'échec critique
    }
    // Assigne la donnée et initialise le pointeur next à NULL (car c'est le nouveau dernier élément)
    new_node->data = data;
    new_node->next = NULL;

    // Si la queue est vide, le nouveau nœud est à la fois le front et le rear
    if (is_empty_queue(q)) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        // Sinon, le nouveau nœud est ajouté après l'ancien rear, et devient le nouveau rear
        q->rear->next = new_node;
        q->rear = new_node;
    }
}

/**
 * @brief Supprime et retourne l'élément du début de la queue (opération 'dequeue').
 * * @param q Pointeur vers la queue.
 * @return Le caractère de donnée retiré. Retourne '\0' si la queue est vide (avec un message d'erreur).
 */
char dequeue(queue *q) {
    // Vérifie si la queue est vide avant de tenter de retirer un élément
    if (is_empty_queue(q)) {
        printf("Erreur: La queue est vide, impossible de retirer un element.\n");
        return '\0'; // Caractère nul pour indiquer un échec
    }
    // Sauvegarde un pointeur vers l'élément du début actuel
    node *temp = q->front;
    // Récupère la donnée de l'élément qui va être retiré
    char dequeued_value = temp->data;
    
    // Met à jour le pointeur front vers l'élément suivant
    q->front = q->front->next;

    // Si le front devient NULL après le retrait, cela signifie que la queue est maintenant vide
    // Il faut aussi mettre rear à NULL dans ce cas
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    // Libère la mémoire de l'ancien nœud du début
    free(temp);
    return dequeued_value;
}

/**
 * @brief Retourne l'élément du début de la queue sans le supprimer.
 * * @param q Pointeur vers la queue.
 * @return Le caractère de donnée au début. Retourne '\0' si la queue est vide (avec un message d'erreur).
 */
char peek_front(queue *q) {
    // Vérifie si la queue est vide
    if (is_empty_queue(q)) {
        printf("Erreur: La queue est vide, impossible de voir l'element du debut.\n");
        return '\0'; // Caractère nul pour indiquer un échec
    }
    // Retourne la donnée de l'élément du début sans la supprimer
    return q->front->data;
}

/**
 * @brief Affiche les éléments de la queue du front vers le rear.
 * @param q Pointeur vers la queue.
 */
void display_queue(queue *q) {
    if (is_empty_queue(q)) {
        printf("La queue est vide.\n");
        return;
    }
    printf("Elements de la queue (front -> rear): ");
    node *current = q->front;
    while (current != NULL) {
        printf("%c ", current->data);
        current = current->next;
    }
    printf("\n");
}

/**
 * @brief Libère toute la mémoire allouée pour la queue.
 * * @param q Pointeur vers la queue à détruire.
 */
void destroy_queue(queue *q) {
    node *current = q->front;
    node *next_node;
    // Parcourt tous les nœuds et les libère un par un
    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
    // Après avoir libéré tous les nœuds, libère la structure de la queue elle-même
    free(q);
}

// --- Exemple d'utilisation (pour tester le code) ---
/* int main() {
    queue *my_queue = create_queue();

    printf("La queue est-elle vide ? %s\n", is_empty_queue(my_queue) ? "Oui" : "Non");

    enqueue(my_queue, 'X');
    printf("Enqueued 'X'. Front: %c\n", peek_front(my_queue));
    enqueue(my_queue, 'Y');
    printf("Enqueued 'Y'. Front: %c\n", peek_front(my_queue));
    enqueue(my_queue, 'Z');
    printf("Enqueued 'Z'. Front: %c\n", peek_front(my_queue));

    printf("La queue est-elle vide ? %s\n", is_empty_queue(my_queue) ? "Oui" : "Non");

    printf("Dequeued: %c\n", dequeue(my_queue));
    printf("Current front: %c\n", peek_front(my_queue));

    printf("Dequeued: %c\n", dequeue(my_queue));
    printf("Current front: %c\n", peek_front(my_queue));

    printf("Dequeued: %c\n", dequeue(my_queue));
    printf("Current front: %c\n", peek_front(my_queue)); // Ceci affichera une erreur car la queue est vide

    printf("Dequeued: %c\n", dequeue(my_queue)); // Ceci affichera une erreur car la queue est vide

    printf("La queue est-elle vide ? %s\n", is_empty_queue(my_queue) ? "Oui" : "Non");

    destroy_queue(my_queue);
    printf("Queue detruite.\n");

    return 0;
}
*/
