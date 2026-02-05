#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int nbr_chiffres(char *mot);
int nbr_caracteres_speciaux(char *mot);
int est_palindrome(char *mot);
void inverser(char *mot);
void fonction(char *mot);

int nbr_chiffres(char *mot) {
    int n = strlen(mot);
    int nbr = 0;
    for (int i = 0; i < n; i++) {
        if (isdigit(mot[i])) {
            nbr++;
        }
    }
    return nbr;
}

int nbr_caracteres_speciaux(char *mot) {
    int n = strlen(mot);
    int nbr = 0;
    for (int i = 0; i < n; i++) {
        char c = mot[i];
        if (!isalnum(c) && !isspace(c)) {
            nbr++;
        }
    }
    return nbr;
}

int est_palindrome(char *mot) {
    int n = strlen(mot);
    for (int i = 0; i < n / 2; i++) {
        if (mot[i] != mot[n - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

void inverser(char *mot) {
    int n = strlen(mot);
    char temp;
    for (int i = 0; i < n / 2; i++) {
        temp = mot[i];
        mot[i] = mot[n - 1 - i];
        mot[n - 1 - i] = temp;
    }
}

void fonction(char *mot) {
    int nbr_chiffres_total = 0;
    int nbr_mots = 0;
    int nbr_caracteres_speciaux_total = 0;
    int nbr_palindromes = 0;

    char phrase_normalisee[1000] = "";
    char liste_palindromes[1000] = "";
    char phrase_inversee_mots[1000] = "";

    char *mot_copie = strdup(mot);
    if (mot_copie == NULL) {
        fprintf(stderr, "Erreur d'allocation memoire.\n");
        return;
    }

    char *token = strtok(mot_copie, " ");

    while (token != NULL) {
        nbr_mots++;
        nbr_chiffres_total += nbr_chiffres(token);
        nbr_caracteres_speciaux_total += nbr_caracteres_speciaux(token);

        strcat(phrase_normalisee, token);
        strcat(phrase_normalisee, " ");

        if (est_palindrome(token)) {
            nbr_palindromes++;
            strcat(liste_palindromes, token);
            strcat(liste_palindromes, " ");
        }

        char temp_mot[100];
        strcpy(temp_mot, token);
        inverser(temp_mot);
        strcat(phrase_inversee_mots, temp_mot);
        strcat(phrase_inversee_mots, " ");

        token = strtok(NULL, " ");
    }

    printf("Le nombre de mots est : %d\n", nbr_mots);
    printf("Le nombre de chiffres est : %d\n", nbr_chiffres_total);
    printf("Le nombre de caracteres speciaux est : %d\n", nbr_caracteres_speciaux_total);
    printf("Phrase normalisee : %s\n", phrase_normalisee);
    printf("Palindromes trouves (%d) : %s\n", nbr_palindromes, liste_palindromes);
    printf("Version inversee mot par mot : %s\n", phrase_inversee_mots);

    free(mot_copie);
}
