#include "list.h"

// crea una lista vuota
List* createList(int x) {
    List *list = (List*) malloc(sizeof(List));
    ListNode *head = (ListNode*) malloc(sizeof(ListNode));
    head->set = list;
    head->next = NULL;
    head->val = x;

    list->head = head;
    list->tail = head;
    list->numel = 1;
    return list;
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