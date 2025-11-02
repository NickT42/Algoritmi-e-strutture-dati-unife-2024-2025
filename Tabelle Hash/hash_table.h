#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <math.h>
#include "list.h"

typedef struct {
    List **list;
    int m; // grandezza array di list
} HashTable;

HashTable createEmptyHashTable(int num_slots);
void HashInsert(HashTable *table, int k);
ListNode* HashSearch(HashTable *table, int k);
void HashDelete(HashTable *table, int k);

#endif