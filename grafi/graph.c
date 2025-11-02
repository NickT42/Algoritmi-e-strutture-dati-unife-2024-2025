#include "graph.h"

// inizializza un nodo con valori default
inline static void initializeNode(Node *node) {
    node->color = WHITE;
    node->d = -1;
    node->p = -1;
    node->f = -1;
    node->disc = -1;
}

// crea un grafo senza archi con il numero di nodi specificato
Graph createEmptyGraph(int num_nodes, bool initialize) {
    Graph graph;
    graph.nodes = (Node*) malloc(sizeof(Node) * num_nodes);
    graph.Adj = (List*) malloc(sizeof(List) * num_nodes);

    for (int i = 0; i < num_nodes; i++)
        graph.Adj[i] = createEmptyList();

    if (initialize) {
        for (int i = 0; i < num_nodes; i++)
            initializeNode(&graph.nodes[i]);
    }
    graph.num_nodes = num_nodes;
    return graph;
}

// aggiunge un arco tra il nodo u e il nodo v
void addEdge(Graph *G, int u, int v) {
    if (u < 0 || u >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a AddEdge!\n", u);
        exit(EXIT_FAILURE);
    }
    if (v < 0 || v >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a AddEdge!\n", v);
        exit(EXIT_FAILURE);
    }

    ListInsert(&G->Adj[u], v);
}

// aggiunge un arco indiretto tra il nodo u e il nodo v
void addUndirectedEdge(Graph *G, int u, int v) {
    if (u < 0 || u >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a addUndirectedEdge!\n", u);
        exit(EXIT_FAILURE);
    }
    if (v < 0 || v >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a addUndirectedEdge!\n", v);
        exit(EXIT_FAILURE);
    }

    ListInsert(&G->Adj[u], v);
    ListInsert(&G->Adj[v], u);
}

// aggiunge un arco pesato tra il nodo u e il nodo v con il peso w
void addWeightedEdge(Graph *G, int u, int v, double w) {
    if (u < 0 || u >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a addWeightedEdge!\n", u);
        exit(EXIT_FAILURE);
    }
    if (v < 0 || v >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a addWeightedEdge!\n", v);
        exit(EXIT_FAILURE);
    }

    ListInsertWithWeight(&G->Adj[u], v, w);
}

// aggiunge un arco indiretto pesato tra il nodo u e il nodo v con il peso w
void addUndirectedWeightedEdge(Graph *G, int u, int v, double w) {
    if (u < 0 || u >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a addUndirectedWeightedEdge!\n", u);
        exit(EXIT_FAILURE);
    }
    if (v < 0 || v >= G->num_nodes) {
        fprintf(stderr, "Errore: indice di un nodo \"%d\" non valido nella chiamata a addUndirectedWeightedEdge!\n", v);
        exit(EXIT_FAILURE);
    }

    ListInsertWithWeight(&G->Adj[u], v, w);
    ListInsertWithWeight(&G->Adj[v], u, w);
}

void BreadthFirstSearch(Graph *G, int s) {
    for (int i = 0; i < G->num_nodes; i++) {
        G->nodes[i].color = WHITE;
        G->nodes[i].d = -1; // -1 sta ad indicare infinito
        G->nodes[i].p = -1;
    }

    G->nodes[s].color = GRAY;
    G->nodes[s].d = 0;
    Queue Q = createEmptyQueue();
    Enqueue(&Q, s);
    while (!isEmpty(&Q)) {
        int u = Dequeue(&Q);

        // loop sulla lista di adiacenza
        List *adj_list = &G->Adj[u];
        AdjEdge *curr_el = adj_list->head;
        while (curr_el != NULL) {
            int v = curr_el->val;

            if (G->nodes[v].color == WHITE) {
                Enqueue(&Q, v);
                G->nodes[v].color = GRAY;
                G->nodes[v].d = G->nodes[u].d + 1;
                G->nodes[v].p = u;
            }
            
            curr_el = curr_el->next;
        }

        G->nodes[u].color = BLACK;
    }

    freeQueue(&Q);
}

static void DepthVisit(Graph *G, int u, int *time) {
    (*time)++;
    G->nodes[u].disc = *time;
    G->nodes[u].color = GRAY;

    List *adj_list = &G->Adj[u];
    AdjEdge *curr_edge = adj_list->head;
    while (curr_edge != NULL) {
        int v = curr_edge->val;

        if (G->nodes[v].color == WHITE) {
            G->nodes[v].p = u;
            DepthVisit(G, v, time);
        }

        curr_edge = curr_edge->next;
    }

    G->nodes[u].color = BLACK;
    (*time)++;
    G->nodes[u].f = *time;
}

void DepthFirstSearch(Graph *G, int s) {
    for (int i = 0; i < G->num_nodes; i++) {
        G->nodes[i].color = WHITE;
        G->nodes[i].p = NULL;
    }
    int time = 0;
    for (int i = 0; i < G->num_nodes; i++)
        if (G->nodes[i].color == WHITE)
            DepthVisit(G, i, &time);
}


static bool DepthVisitCycle(Graph *G, int u) {
    G->nodes[u].color = GRAY;
    List *adj_list = &G->Adj[u];
    AdjEdge *curr_edge = adj_list->head;
    
    while (curr_edge != NULL) {
        int v = curr_edge->val;

        if (G->nodes[v].color == WHITE) {
            if (DepthVisitCycle(G, v))
                return true;
        }
        else if (G->nodes[v].color == GRAY)
            return true;

        curr_edge = curr_edge->next;
    }

    G->nodes[u].color = BLACK;
    return false;
}

bool CycleDet(Graph *G) {
    for (int i = 0; i < G->num_nodes; i++)
        G->nodes[i].color = WHITE;

    for (int i = 0; i < G->num_nodes; i++)
        if (G->nodes[i].color == WHITE) 
            if (DepthVisitCycle(G, i))
                return true;
}