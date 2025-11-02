#include "list.h"

List createEmptyList() {
    List list;
    list.head = NULL;
    list.num_el = 0;
    return list;
}

static inline AdjEdge* createEmptyNode(int v, long weight) {
    AdjEdge *new_edge = (AdjEdge*) malloc(sizeof(AdjEdge));
    new_edge->next = NULL;
    new_edge->prev = NULL;
    new_edge->v = v;
    new_edge->weight = weight;
    return new_edge;
}

void ListInsert(List *list, int v, long weight) {
    AdjEdge *new_edge = createEmptyNode(v, weight);
    new_edge->next = list->head;
    if (list->head != NULL)
        list->head->prev = new_edge;

    list->head = new_edge;
    list->num_el++;
}

void ListDeleteByNode(List *list, AdjEdge *node) {
    // Aggiorna node->next se c'è
    if (node->next != NULL)
        node->next->prev = node->prev;
    
    // Aggiorna node->prev se c'è
    if (node->prev != NULL)
        node->prev->next = node->next;
    else // l'elemento rimosso era la testa, aggiornare list->head
        list->head = node->next;
    
    free(node);
    list->num_el--;
}

void ListDeleteByValue(List *list, int v) {
    AdjEdge *node = ListSearch(list, v);
    ListDeleteByNode(list, node);
    free(node);
}

AdjEdge* ListSearch(List *list, int v) {
    AdjEdge *curr_node = list->head;
    while (curr_node != NULL && curr_node->v != v)
        curr_node = curr_node->next;
    return curr_node;
}

void ListPrint(List *list) {
    AdjEdge *curr_node = list->head;
    while (curr_node != NULL) {
        printf("\t[v: %d | w: %lld]\n", curr_node->v, curr_node->weight);
        curr_node = curr_node->next;
    }
}

void ListFree(List *list) {
    AdjEdge *curr_node = list->head;
    while (curr_node != NULL) {
        AdjEdge *tmp = curr_node->next;
        printf("Freeing memory %p\n", curr_node);
        free(curr_node);
        curr_node = tmp;
    }
}