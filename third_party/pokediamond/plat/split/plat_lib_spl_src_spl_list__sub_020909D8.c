#include "spl_list.h"

#include <null.h>

void SPLList_PushFront(SPLList *list, SPLNode *node);

void SPLList_PushBack(SPLList *list, SPLNode *node);

SPLNode *SPLList_PopFront(SPLList *list);

SPLNode *SPLList_PopBack(SPLList *list);

SPLNode *SPLList_Erase(SPLList *list, SPLNode *node)
{
    SPLNode *next = node->next;
    if (next == NULL) { // node is the last node
        if (list->first == node) { // node is the only node
            list->first = NULL;
            list->last = NULL;
        } else {
            node->prev->next = NULL;
            list->last = list->last->prev;
        }
    } else if (list->first == node) { // node is the first node
        list->first = next;
        list->first->prev = NULL;
    } else {
        next->prev = node->prev;
        node->prev->next = node->next;
    }

    list->nodeCount -= 1;
    return node;
}
