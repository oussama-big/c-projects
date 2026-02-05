#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "fonctions.h"


/**
 * @brief Fonction principale du programme.
 * Demande à l'utilisateur d'entrer une phrase et appelle la fonction de traitement.
 */

int main() {
    char texte[1000];
    printf("Entrez une phrase :\n");
   
    fgets(texte, sizeof(texte), stdin);
    
    texte[strcspn(texte, "\n")] = '\0';
    fonction(texte); 
    return 0; 
}