#include <stdlib.h>
#include <stdio.h>
#include "graph.h"

int main() {
    Graph graph = createEmptyGraph(8, false);
    addUndirectedEdge(&graph, 0, 1);
    addUndirectedEdge(&graph, 1, 5);
    addUndirectedEdge(&graph, 0, 4);
    addUndirectedEdge(&graph, 5, 6);
    addUndirectedEdge(&graph, 5, 2);
    addUndirectedEdge(&graph, 2, 6);

    addUndirectedEdge(&graph, 2, 3);
    addUndirectedEdge(&graph, 3, 7);
    addUndirectedEdge(&graph, 3, 6);
    addUndirectedEdge(&graph, 6, 7);

    BreadthFirstSearch(&graph, 1);
    for (int i = 0; i < 8; i++)
        printf("Nodo %d: %d\n", i+1, graph.nodes[i].d);

    return 0;
}


/**
//Main per test delle liste
#include "wlist.h"

int main() {
    List list = createEmptyList();
    ListInsert(&list, 5);
    ListInsert(&list, 4);
    ListInsert(&list, 8);
    

    ListPrint(&list);
    printf("Tail lista: %d\n", list.tail->node_idx);
    AdjEdge *del_edge = ListSearch(&list, 8);
    ListDeleteByNode(&list, del_edge);
    ListPrint(&list);
    printf("Tail lista: %d\n", list.tail->node_idx);

    freeList(&list);
    return 0;
} */