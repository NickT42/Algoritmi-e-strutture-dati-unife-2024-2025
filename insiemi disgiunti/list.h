#ifndef LIST_H
#define LIST_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
    List *set;
} ListNode;

typedef struct List {
    ListNode *head;
    ListNode *tail;
    int numel;
} List;

// crea una lista vuota
List* createList(int x);
void freeList(List *list);
void printList(List *list);


#endif