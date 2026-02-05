#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Stack.c"
#include "Queue.c"
#include "pro1.c"



int main() {
    char expr[100];
    printf("Entrez une expression infixée : ");
    fgets(expr, sizeof(expr), stdin);

    queue* q = infixe_to_postfixe(expr, strlen(expr));
    
    printf("Postfix : ");
    print_queue(q);

    int result = eval_postfix(q);
    printf("\nRésultat = %d\n", result);

    return 0;
}
