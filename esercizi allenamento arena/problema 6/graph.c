#include "graph.h"

Graph createEmptyGraph(int num_nodes) {
    Graph graph;
    graph.nodes = (Node*) malloc(sizeof(Node) * num_nodes);
    graph.Adj = (List*) malloc(sizeof(List) * num_nodes);
    graph.num_nodes = num_nodes;

    for (int i = 0; i < num_nodes; i++)
        graph.Adj[i] = createEmptyList();
    
    return graph;
}

void InsertEdge(Graph *G, int u, int v, long long weight) {
    // Grafo indiretto, quindi bisogna inserire entrambi gli archi diretti
    ListInsert(&G->Adj[u], v, weight);
    ListInsert(&G->Adj[v], u, weight);
}

static inline void Relax(Graph *G, PriorityQueue *Q, int u, int v, long long w_uv) {
    long long new_distance = G->nodes[u].d + w_uv;
    if (G->nodes[v].d > new_distance) {
        G->nodes[v].d = new_distance;
        DecreaseKey(&Q->heap, Q->heap.pos[v], new_distance);
        G->nodes[v].parent = u;
    }
}

void Dijkstra(Graph *G, int s, int t) {
    // Creo subito la coda, mettendo prima s poi ad ogni Enqueue DecreaseKey non fa nulla perché l'unico
    // elemento diverso dagli altri, s, è già in H[0] alla radice della min heap
    PriorityQueue Q = CreateEmptyPriorityQueue(G->num_nodes);
    Enqueue(&Q, s, 0);
    for (int i = 0; i < G->num_nodes; i++) {
        G->nodes[i].d = LLONG_MAX;
        G->nodes[i].parent = -1;
        G->nodes[i].visited = false;
        if (i != s)
            Enqueue(&Q, i, LLONG_MAX);
    }
    G->nodes[s].d = 0;
    while (!isEmpty(&Q) && !G->nodes[t].visited) {
        int u = ExtractMin(&Q);
        G->nodes[u].visited = true; // segnati subito l'uscita dalla coda

        List *adj_list = &G->Adj[u];
        AdjEdge *curr_edge = adj_list->head;
        while (curr_edge != NULL) {
            int v = curr_edge->v;

            // analogo di v in Q
            if (!G->nodes[v].visited)
                Relax(G, &Q, u, v, curr_edge->weight);

            curr_edge = curr_edge->next;
        }
    }
}


void FreeGraph(Graph *G);