#ifndef LIST_H
#define LIST_H

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct ListNode {
    int val;
    struct ListNode *prev, *next;
} ListNode;

typedef struct List {
    ListNode *head;
    ListNode *tail;
    int numel;
} List;

// crea una lista vuota
List* createList();
void ListInsert(List *list, int x);
void ListDelete(List *list, ListNode *node);
ListNode* ListSearch(List *list, int val);
void freeList(List *list);
void printList(List *list);


#endif