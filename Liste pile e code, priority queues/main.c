#include <stdio.h>
#include <stdlib.h>
#include "list.h"
#include "stack.h"
#include "queue.h"
#include "priority_queue.h"

/*
// Test Lista 
int main() {
    List *list = createList();

    printf("Inserting in the list!\n");
    
    ListInsert(list, 5);
    ListInsert(list, 9);

    ListNode *node = ListSearch(list, 5);
    if (node == NULL)
        printf("node is NULL\n");
    else {
        printf("Node val: %d\nRemoving node...", node->val);
        ListDelete(list, node);
        printf("Provando a ritrovare il nodo...\n");

        ListNode *node1 = ListSearch(list, 5);
        if (node1 == NULL)
            printf("Nodo non ritrovato, null");        
        else
            printf("Nodo ritrovato e ha valore %d\n", node1->val);
    }
    

    freeList(list);
    return 0;
} */

/*
// Test Stack basato su array
int main() {
    AStack *stack = createAStack(5);

    PushA(stack, 1);
    PushA(stack, 2);
    PushA(stack, 3);

    int x = Pop(stack);
    printf("Primo valore popped: %d\n", x);
    x = PopA(stack);
    printf("Secondo valore popped: %d\n", x);
    x = PopA(stack);
    printf("Terzo valore popped: %d\n", x);
    x = PopA(stack);
    printf("Quarto valore popped: %d\n", x);

    freeStackA(stack);
} */

/*
// Test Stack basato su lista
int main() {
    LStack *stack = createLStack();

    PushL(stack, 1);
    PushL(stack, 2);
    PushL(stack, 3);

    int x = PopL(stack);
    printf("Primo valore popped: %d\n", x);
    x = PopL(stack);
    printf("Secondo valore popped: %d\n", x);
    x = PopL(stack);
    printf("Terzo valore popped: %d\n", x);
    x = PopL(stack);
    printf("Quarto valore popped: %d\n", x);

    freeStackL(stack);
}  */

/*
// Test Queue basata su array
int main() {    
    AQueue *queue = createAQueue(5);

    EnqueueA(queue, 1);
    EnqueueA(queue, 2);
    EnqueueA(queue, 3);

    int x = DequeueA(queue);
    printf("Primo valore dequeued: %d\n", x);
    x = DequeueA(queue);
    printf("Secondo valore dequeued: %d\n", x);
    x = DequeueA(queue);
    printf("Terzo valore dequeued: %d\n", x);
    x = DequeueA(queue);
    printf("Quarto valore dequeued: %d\n", x);

    freeQueueA(queue);
} */

/*
// Test Queue basata su list
int main() {    
    LQueue *queue = createLQueue();

    EnqueueL(queue, 1);
    EnqueueL(queue, 2);
    EnqueueL(queue, 3);

    printf("Lista: "); printList(queue->list);

    int x = DequeueL(queue);
    printf("Lista: "); printList(queue->list);
    printf("Primo valore dequeued: %d\n", x);
    x = DequeueL(queue);
    printf("Lista: "); printList(queue->list);
    printf("Secondo valore dequeued: %d\n", x);
    x = DequeueL(queue);
    printf("Lista: "); printList(queue->list);
    printf("Terzo valore dequeued: %d\n", x);
    x = DequeueL(queue);
    printf("Lista: "); printList(queue->list);
    printf("Quarto valore dequeued: %d\n", x);

    freeQueueL(queue);
}*/

/**
// Test Priority Queue basata su min-heap
int main() {
    HPriorityQueue queue = createEmptyPriorityQueue(10);

    EnqueueP(&queue, 5);
    printf("Dimensione: %d\n", queue.heap.heapsize);
    EnqueueP(&queue, 3);
    printf("Dimensione: %d\n", queue.heap.heapsize);
    EnqueueP(&queue, 8);
    printf("Dimensione: %d\n", queue.heap.heapsize);
    EnqueueP(&queue, 1);
    printf("Dimensione: %d\n", queue.heap.heapsize);
    EnqueueP(&queue, 4);
    printf("Dimensione: %d\n", queue.heap.heapsize);
    EnqueueP(&queue, 2);
    printf("Dimensione: %d\n", queue.heap.heapsize);

    printf("Minimo estratto: %d\n", ExtractMin(&queue));
    printf("Dimensione: %d\n", queue.heap.heapsize);
    printf("Minimo estratto: %d\n", ExtractMin(&queue));
    printf("Dimensione: %d\n", queue.heap.heapsize);
    printf("Minimo estratto: %d\n", ExtractMin(&queue));
    printf("Dimensione: %d\n", queue.heap.heapsize);
    printf("Minimo estratto: %d\n", ExtractMin(&queue));
    printf("Dimensione: %d\n", queue.heap.heapsize);
    printf("Minimo estratto: %d\n", ExtractMin(&queue));
    printf("Dimensione: %d\n", queue.heap.heapsize);
    printf("Minimo estratto: %d\n", ExtractMin(&queue));
    printf("Dimensione: %d\n", queue.heap.heapsize);

    // Prova a estrarre da una coda vuota
    printf("Minimo estratto: %d\n", ExtractMin(&queue)); // Questo dovrebbe causare un errore
    free(queue.heap.arr);
    return 0;
} */