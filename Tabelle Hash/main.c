#include <stdio.h>
#include <stdlib.h>
#include "hash_table.h"

int main() {
    HashTable table = createEmptyHashTable(10);
    HashInsert(&table, 3);
    HashInsert(&table, 10);
    HashInsert(&table, 8);

    ListNode *node = HashSearch(&table, 3);
    printf("First node value: %d\n", node->val);
    node = HashSearch(&table, 10);
    printf("Second node value: %d\n", node->val);
    node = HashSearch(&table, 5); // NULL perché l'elemento non esiste
    if (node == NULL) {
        printf("Third node is NULL: %p\n", node);
    } else
        printf("Second node value: %d\n", node->val);

    return 0;
}