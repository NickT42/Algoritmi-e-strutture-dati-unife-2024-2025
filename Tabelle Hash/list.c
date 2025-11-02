#include "list.h"

// crea una lista vuota
List* createList() {
    List *list = (List*) malloc(sizeof(List));
    list->head = NULL;
    list->tail = NULL;
    list->numel = 0;
    return list;
}

void ListInsert(List *list, int x) {
    ListNode *new_node = (ListNode*) malloc(sizeof(ListNode));
    new_node->val = x;
    new_node->next = list->head;
    if (list->head != NULL)
        list->head->prev = new_node;
    
    if (list->tail == NULL)
        list->tail = new_node; // la tail poi non cambia più (salvo in operazioni di delete)
    list->head = new_node;
    new_node->prev = NULL;
    list->numel++;
}

void ListDelete(List *list, ListNode *node) {
    if (node->prev == NULL)
        list->head = node->next;
    else
        node->prev->next = node->next;
    if (node->next != NULL) 
        node->next->prev = node->prev;
    else // node->next è null --> node è tail, spostare il pointer a tail al valore precedente
        list->tail = list->tail->prev;
    list->numel--;
} 

ListNode* ListSearch(List *list, int val) {
    ListNode *curr = list->head;
    while (curr != NULL && curr->val != val)
        curr = curr->next;
    return curr;
}

void ListDeleteByValue(List *list, int val) {
    ListNode *node = ListSearch(list, val);
    ListDelete(list, node);
}

void freeList(List *list) {
    ListNode *curr = list->head;
    while (curr != NULL) {
        ListNode *next = curr->next;
        free(curr);
        curr = next;
    }
}

void printList(List *list) {
    ListNode *curr_node = list->head;
    while (curr_node != NULL) {
        printf("%d ", curr_node->val);
        curr_node = curr_node->next;
    }
    printf("\n");
}