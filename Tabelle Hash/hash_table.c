#include "hash_table.h"

HashTable createEmptyHashTable(int num_slots) {
    HashTable table;
    table.list = (List**) malloc(sizeof(List) * num_slots);
    table.m = num_slots;

    for (int i = 0; i < num_slots; i++)
        table.list[i] = createList();

    return table;
}

void HashInsert(HashTable *table, int k) {
    int index = k % table->m;
    ListInsert(table->list[index], k);
}

ListNode* HashSearch(HashTable *table, int k) {
    int index = k % table->m;
    return ListSearch(table->list[index], k);
}

void HashDelete(HashTable *table, int k) {
    int index = k % table->m;
    ListDeleteByValue(table->list[index], k);
}