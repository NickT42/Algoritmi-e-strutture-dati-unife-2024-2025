#ifndef STACK_H
#define STACK_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "list.h"

// Stack basato su array
typedef struct {
    int *arr;
    int top; // numero di elementi attualmente nello stack
    int max; // dimensione di arr
} AStack;

// stack basato su lista
typedef struct {
    List *list;
} LStack;

inline bool isAStackEmpty(AStack *stack) {
    return stack->top == 0;
}

AStack* createAStack(int dim);
void PushA(AStack *S, int x);
int PopA(AStack *S);
void freeStackA(AStack *S);

inline bool isLStackEmpty(LStack *stack) {
    return stack->list->numel == 0;
}

LStack* createLStack();
void PushL(LStack *stack, int x);
int PopL(LStack *stack);
void freeStackL(LStack *S);

#endif