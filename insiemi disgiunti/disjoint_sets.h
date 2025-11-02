#ifndef DISJOINT_SETS_H
#define DISJOINT_SETS_H

#include <stdlib.h>
#include "list.h"

// La struttura S sarà un array di puntatori ai vari nodi, questi avranno poi i riferimenti
// necessari ai singoli set, rappresentati dalle liste
ListNode** createDisjointSetsArray(int size) {
    ListNode **arr = (ListNode**) malloc(sizeof(ListNode*) * size);
    for (int i = 0; i < size; i++)
        arr[i] = NULL;

    return arr;
}

void MakeSet(ListNode **sets, int i, int x) {
    List *new_set = createList(x);
    sets[i] = new_set->head;
}

List* FindSet(ListNode *x) {
    return x->set;
}

void Union(ListNode *x, ListNode *y) {
    List *S1 = FindSet(x);
    List *S2 = FindSet(y);

    if (S1 != S2) {
        // Euristica per unire la lista più corta in fondo a quella più lunga
        if (S2->numel > S1->numel) {
            List *tmp = S1;
            S1 = S2;
            S2 = tmp;
        }
        S1->tail->next = S2->head;
        ListNode *z = S2->head;
        while (z != NULL) {
            z->set = S1;
            z = z->next;
        }
        S1->tail = S2->tail;
        S1->numel += S2->numel;
    }
}

#endif
