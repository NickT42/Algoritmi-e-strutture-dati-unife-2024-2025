#include "list.h"

int main() {
    List list = createEmptyList();

    ListInsert(&list, 5, 1);
    ListInsert(&list, 4, 2);
    ListInsert(&list, 3, 3);
    
    printf("Before: \n");
    ListPrint(&list);

    ListDeleteByValue(&list, 5);
    printf("After: \n");
    ListPrint(&list);


    ListFree(&list);
    return 0;
}