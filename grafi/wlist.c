#include "wlist.h"

List createEmptyList() {
    List list;
    list.head = NULL;
    list.tail = NULL;
    list.numel = 0;
    return list;
}

static AdjEdge* createEmptyNode(int val, double weight) {
    AdjEdge *new_edge = (AdjEdge*) malloc(sizeof(AdjEdge));
    new_edge->weight = weight;
    new_edge->next = NULL;
    new_edge->prev = NULL;
    new_edge->val = val;
    return new_edge;
}

List createListFromElement(int val) {
    List list;
    AdjEdge *new_edge = createEmptyNode(val, 1);
    list.head = new_edge;
    list.tail = new_edge;
    list.numel = 1;
    return list;
}

List createListFromElementWithWeight(int val, double weight) {
    List list;
    AdjEdge *new_edge = createEmptyNode(val, weight);
    list.head = new_edge;
    list.tail = new_edge;
    list.numel = 1;
    return list;
}

void ListInsert(List *list, int val) {
    AdjEdge *new_node = createEmptyNode(val, 1);
    new_node->next = list->head;
    if (list->head != NULL)
        list->head->prev = new_node;
    if (list->tail == NULL)
        list->tail = new_node;
    list->head = new_node;
    list->numel++;
}

void ListInsertWithWeight(List *list, int val, double weight) {
    AdjEdge *new_node = createEmptyNode(val, weight);
    new_node->next = list->head;
    if (list->head != NULL)
        list->head->prev = new_node;
    else
        list->tail = new_node;
    list->head = new_node;
    list->numel++;
}

void ListDeleteByNode(List *list, AdjEdge *node) {
    if (node->prev == NULL)
        list->head = node->next;
    else
        node->prev->next = node->next;

    if (node->next != NULL)
        node->next->prev = node->prev;
    else // node non ha next --> è la tail della lista
        list->tail = node->prev;
    
    list->numel--;
    free(node);
}

void ListDeleteByValue(List *list, int val) {
    AdjEdge *del_node = ListSearch(list, val);
    if (del_node != NULL)
        ListDeleteByNode(list, del_node);
}

AdjEdge* ListSearch(List *list, int val) {
    AdjEdge *curr = list->head;
    while (curr != NULL && curr->val != val)
        curr = curr->next;
    return curr;
}

void ListPrint(List *list) {
    AdjEdge *curr = list->head;
    printf("[ ");
    while (curr != NULL) {
        printf("%d ", curr->val);
        curr = curr->next;
    }
    printf("]\n");
}

void freeList(List *list) {
    AdjEdge *curr = list->head;
    while (curr != NULL) {
        AdjEdge *tmp = curr;
        curr = curr->next;
        free(tmp);
    }
}