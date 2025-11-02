#include "stack.h"

AStack* createAStack(int dim) {
    AStack *stack = (AStack*) malloc(sizeof(AStack));
    int *arr = (int*) calloc(dim, sizeof(int));
    stack->arr = arr;
    stack->top = 0;
    stack->max = dim;
    return stack;
}

void PushA(AStack *S, int x) {
    if (S->top == S->max) {
        fprintf(stderr, "Overflow nell'operazione di Push su uno stack basato su array!\n");
        exit(EXIT_FAILURE);
    }
    S->arr[S->top] = x;
    S->top++;
}

int PopA(AStack *S) {
    if (S->top == 0) {
        fprintf(stderr, "Underflow nell'operazione di Pop di uno stack basato su array!\n");
        exit(EXIT_FAILURE);
    }
    S->top--;
    int x = S->arr[S->top];
    return x;
}

void freeStackA(AStack *S) {
    free(S->arr);
    free(S);
}

LStack* createLStack() {
    LStack *stack = (LStack*) malloc(sizeof(LStack));
    List *list = createList();
    stack->list = list;
    return stack;
}

void PushL(LStack *stack, int x) {
    ListInsert(stack->list, x);
}

int PopL(LStack *stack) {
    if (stack->list->numel == 0) {
        fprintf(stderr, "Underflow nell'operazione di Pop di uno stack basato su array!\n");
        exit(EXIT_FAILURE);
    }
    ListNode *node = stack->list->head;
    ListDelete(stack->list, node);
    int x = node->val;
    free(node);
    return x;
}

void freeStackL(LStack *S) {
    freeList(S->list);
    free(S);
}