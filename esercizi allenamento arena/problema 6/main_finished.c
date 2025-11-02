#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

// Nodo per liste di adiacenza
typedef struct adj_edge {
    unsigned long long weight;
    int v;
    struct adj_edge *prev, *next;
} AdjEdge;

typedef struct {
    AdjEdge *head;
    int num_el;
} List;

List createEmptyList() {
    List list;
    list.head = NULL;
    list.num_el = 0;
    return list;
}

static inline AdjEdge* createEmptyNode(int v, unsigned long long weight) {
    AdjEdge *new_edge = (AdjEdge*) malloc(sizeof(AdjEdge));
    new_edge->next = NULL;
    new_edge->prev = NULL;
    new_edge->v = v;
    new_edge->weight = weight;
    return new_edge;
}

void ListInsert(List *list, int v, unsigned long long weight) {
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
    
    //free(node);
    list->num_el--;
}

AdjEdge* ListSearch(List *list, int v) {
    AdjEdge *curr_node = list->head;
    while (curr_node != NULL && curr_node->v != v)
        curr_node = curr_node->next;
    return curr_node;
}

void ListDeleteByValue(List *list, int v) {
    AdjEdge *node = ListSearch(list, v);
    ListDeleteByNode(list, node);
}


typedef struct {
    unsigned long long *arr; // array di priorità
    int *vals;      // array di valori (indici dei nodi)
    int *pos;       // mappatura: dato il nodo, posizione nella heap
    int size;
    int heapsize;
} MinHeap;

typedef struct {
    MinHeap heap;
} PriorityQueue; // Esiste più che altro per rendere il codice più leggibile

static inline int Parent(int i) { return (i-1)/2; }
static inline int Left(int i) { return 2*i + 1; }
static inline int Right(int i) { return 2*i + 2; }

static inline void SwapValue(MinHeap *heap, int u, int v) {
    // Scambio priorità
    unsigned long long tmp = heap->arr[u];
    heap->arr[u] = heap->arr[v];
    heap->arr[v] = tmp;

    // Scambio vals
    int tmp1 = heap->vals[u];
    heap->vals[u] = heap->vals[v];
    heap->vals[v] = tmp1;

    // Aggiorna la mappatura pos
    heap->pos[heap->vals[u]] = u;
    heap->pos[heap->vals[v]] = v;
}

MinHeap CreateEmptyMinHeap(int size) {
    MinHeap heap;
    heap.size = size;
    heap.heapsize = -1;
    heap.arr = (unsigned long long*) malloc(sizeof(unsigned long long) * size);
    heap.vals = (int*) malloc(sizeof(int) * size);
    heap.pos = (int*) malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++) heap.pos[i] = -1;
    return heap;
}

static void MinHeapify(MinHeap *heap, int i) {
    int l = Left(i);
    int r = Right(i);

    int smallest = i;
    if (l <= heap->heapsize && heap->arr[l] < heap->arr[i])
        smallest = l;
    if (r <= heap->heapsize && heap->arr[r] < heap->arr[smallest])
        smallest = r;
    
    if (smallest != i) {
        SwapValue(heap, i, smallest);
        MinHeapify(heap, smallest);
    }
}


void DecreaseKey(MinHeap *heap, int i, unsigned long long priority) {
    if (priority > heap->arr[i]) {
        fprintf(stderr, "Errore: DecreaseKey non può aumentare una chiave!\n");
        exit(EXIT_FAILURE);
    }
    heap->arr[i] = priority;
    while (i >= 0 && heap->arr[Parent(i)] > heap->arr[i]) {
        SwapValue(heap, i, Parent(i));
        i = Parent(i);
    }
}

static inline bool isEmpty(PriorityQueue *Q) { return Q->heap.heapsize == -1; }

PriorityQueue CreateEmptyPriorityQueue(int size) {
    MinHeap heap = CreateEmptyMinHeap(size);
    PriorityQueue queue;
    queue.heap = heap;
    return queue;
}

void Enqueue(PriorityQueue *Q, int val, unsigned long long priority) {
    if (Q->heap.heapsize + 1 == Q->heap.size) {
        fprintf(stderr, "Errore: overflow in Enqueue su priority queue!\n");
        exit(EXIT_FAILURE);
    }
    Q->heap.heapsize++;
    int i = Q->heap.heapsize;
    Q->heap.arr[i] = ULLONG_MAX;
    Q->heap.vals[i] = val;
    Q->heap.pos[val] = i; // <-- aggiorna la posizione
    DecreaseKey(&Q->heap, i, priority);
}

int ExtractMin(PriorityQueue *Q) {
    if (Q->heap.heapsize == -1) {
        fprintf(stderr, "Errore: underflow in ExtractMin!\n");
        exit(EXIT_FAILURE);
    }

    int min = Q->heap.vals[0];
    Q->heap.pos[min] = -1; // rimuovi dalla mappatura

    Q->heap.vals[0] = Q->heap.vals[Q->heap.heapsize];
    Q->heap.arr[0] = Q->heap.arr[Q->heap.heapsize];
    Q->heap.pos[Q->heap.vals[0]] = 0; // aggiorna la posizione del nuovo root

    Q->heap.heapsize--;
    MinHeapify(&Q->heap, 0);
    return min;
}

typedef struct {
    unsigned long long d;
    bool visited;
    int parent;
} Node;

typedef struct {
    Node *nodes;
    List *Adj;
    int num_nodes;
} Graph;

Graph createEmptyGraph(int num_nodes) {
    Graph graph;
    graph.nodes = (Node*) malloc(sizeof(Node) * num_nodes);
    graph.Adj = (List*) malloc(sizeof(List) * num_nodes);
    graph.num_nodes = num_nodes;

    for (int i = 0; i < num_nodes; i++)
        graph.Adj[i] = createEmptyList();
    
    return graph;
}

void InsertEdge(Graph *G, int u, int v, unsigned long long weight) {
    // Grafo indiretto, quindi bisogna inserire entrambi gli archi diretti
    ListInsert(&G->Adj[u], v, weight);
    ListInsert(&G->Adj[v], u, weight);
}

static inline void Relax(Graph *G, PriorityQueue *Q, int u, int v, unsigned long long w_uv) {
    unsigned long long new_distance = G->nodes[u].d + w_uv;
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
    for (int i = 0; i < G->num_nodes; i++) {
        G->nodes[i].d = ULLONG_MAX;
        G->nodes[i].parent = -1;
        G->nodes[i].visited = false;
        Enqueue(&Q, i, ULLONG_MAX);
    }
    G->nodes[s].d = 0;
    DecreaseKey(&Q.heap, Q.heap.pos[s], 0);
    while (!isEmpty(&Q) && !G->nodes[t].visited) {
        int u = ExtractMin(&Q);
        G->nodes[u].visited = true; // segnati subito l'uscita dalla coda

        List *adj_list = &G->Adj[u];
        AdjEdge *curr_edge = adj_list->head;
        while (curr_edge != NULL) {
            int v = curr_edge->v;

            // analogo di v in Q
            if (!G->nodes[v].visited && Q.heap.pos[v] != -1)
                Relax(G, &Q, u, v, curr_edge->weight);

            curr_edge = curr_edge->next;
        }
    }
}

int main() {
    FILE *in_file = fopen("input.txt", "r");
    if (!in_file) {
        perror("Errore apertura file input.txt");
        exit(EXIT_FAILURE);
    }

    int N, M; // num nodi e num. archi
    fscanf(in_file, "%d %d", &N, &M);

    int s, t; // nodo di partenza e traguardo
    fscanf(in_file, "%d %d", &s, &t);

    Graph G = createEmptyGraph(N);

    for (int i = 0; i < M; i++) {
        int u, v;
        unsigned long long w;
        fscanf(in_file, "%d %d %llu", &u, &v, &w);
        InsertEdge(&G, u, v, w);
    }

    fclose(in_file);

    Dijkstra(&G, s, t);
    FILE *out_file = fopen("output.txt", "w");
    fprintf(out_file, "%llu", G.nodes[t].d);
    fclose(out_file);
    return 0;
} 