#include "Queue.c"
#include "Stack.c"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int MAX_SIZE = 100; // Taille maximale de la pile et de la queue

char* get_infixe(){
    char* arr = malloc(50*sizeof(char));
    printf(" entre l'expression : ");
    fgets(arr, 50 , stdin);

    return arr;
};

bool is_Operator( char c ){
    if(c=='-'|| c=='*' || c=='+' || c=='/' || c=='%' || c=='^') return 1;
    return 0 ;
};

int get_Priorite(char c ){
    switch (c)
    {
    case '^':
     return 3 ;
    break;
    
    case '*':
    case '/':
     return 2;
    break;
    
    case '+':
    case '-':
     return 1 ;
    break;
    default:
        break;
    }

    return 0 ;
}

queue* infixe_to_postfixe(char* exp, int n) {
    stack* stk = create_stack();
    queue* que = create_queue();

    for (int i = 0; i < n && exp[i] != '\0'; i++) {
        char c = exp[i];

        if (c == ' ' || c == '\n') continue;

        if (isdigit(c)) {
            enqueue(que, c);
        }
        else if (c == '(') {
            push(stk, c);
        }
        else if (c == ')') {
            while (!is_empty(stk) && peek(stk) != '(') {
                enqueue(que, pop(stk));
            }
            if (!is_empty(stk)) pop(stk); // Enlève la parenthèse ouvrante
        }
        else if (is_Operator(c)) {
            while (!is_empty(stk) && is_Operator(peek(stk)) &&
                   get_Priorite(peek(stk)) >= get_Priorite(c)) {
                enqueue(que, pop(stk));
            }
            push(stk, c);
        }
    }

    // Vider la pile restante
    while (!is_empty(stk)) {
        enqueue(que, pop(stk));
    }


    return que;
}

void display_postfixe(queue *q){
    display_queue(q);
};


int eval_postfix(queue* que) {
    stack* stk = create_stack();

    while (!is_empty_queue(que)) {
        char token = dequeue(que);

        if (isdigit(token)) {
            push(stk, token - '0'); // convertir '3' → 3
        }
        else if (is_Operator(token)) {
            int b = pop(stk);
            int a = pop(stk);
            int result;

            switch (token) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                case '%': result = a % b; break;
                case '^': result = pow(a, b); break;
            }

            push(stk, result);
        }
    }

    return pop(stk); // résultat final
}

