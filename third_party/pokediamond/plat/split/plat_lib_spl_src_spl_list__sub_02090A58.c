#include "spl_list.h"

#include <null.h>

void SPLList_PushFront(SPLList *list, SPLNode *node);

void SPLList_PushBack(SPLList *list, SPLNode *node);

SPLNode *SPLList_PopFront(SPLList *list)
{
    SPLNode *node = NULL;
    SPLNode *begin = list->first;

    if (begin != NULL) { // list is not empty
        node = begin;
        list->first = begin->next;

        if (list->first != NULL) { // list has more than one node
            begin->next->prev = NULL;
        } else {
            list->first = NULL;
            list->last = NULL;
        }

        list->nodeCount -= 1;
    }

    return node;
}

SPLNode *SPLList_PopBack(SPLList *list);

SPLNode *SPLList_Erase(SPLList *list, SPLNode *node);
