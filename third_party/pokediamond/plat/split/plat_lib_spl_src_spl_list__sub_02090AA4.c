#include "spl_list.h"

#include <null.h>

void SPLList_PushFront(SPLList *list, SPLNode *node)
{
    if (list->first == NULL) { // list is empty
        list->first = node;
        list->last = node;
        node->next = NULL;
        node->prev = node->next;
    } else {
        node->next = list->first;
        node->prev = NULL;
        list->first->prev = node;
        list->first = node;
    }

    list->nodeCount += 1;
}

void SPLList_PushBack(SPLList *list, SPLNode *node);

SPLNode *SPLList_PopFront(SPLList *list);

SPLNode *SPLList_PopBack(SPLList *list);

SPLNode *SPLList_Erase(SPLList *list, SPLNode *node);
