#include "list_menu_items.h"

#include "global.h"

#include "heap.h"
#include "msgdata.h"

void ListMenuItems_DestroyMenuStrings(struct StringList *items);

struct StringList *ListMenuItems_New(u32 count, enum HeapID heapID) {
    s32 i;
    struct StringList *ret = Heap_Alloc(heapID, (count + 1) * sizeof(struct StringList));
    if (ret != NULL) {
        for (i = 0; i < count; i++) {
            ret[i].entry = NULL;
            ret[i].index = 0;
        }
        ret[i].entry = (struct String *)-1u;
        ret[i].index = (s32)heapID;
    }
    return ret;
}

void ListMenuItems_Delete(struct StringList *items) {
    ListMenuItems_DestroyMenuStrings(items);
    Heap_Free(items);
}

void ListMenuItems_AppendFromMsgData(struct StringList *items, struct MsgData *msgData, u32 msgNo, s32 value) {
    enum HeapID heapID;
    struct StringList *newItem = ListMenuItems_SeekEnd(items, &heapID);
    if (newItem != NULL) {
        newItem->entry = NewString_ReadMsgData(msgData, msgNo);
        newItem->index = value;
    }
}

void ListMenuItems_AddItem(struct StringList *items, struct String *str, s32 value) {
    enum HeapID heapID;
    struct StringList *newItem = ListMenuItems_SeekEnd(items, &heapID);
    if (newItem != NULL) {
        newItem->entry = StringDup(str, heapID);
        newItem->index = value;
    }
}

void ListMenuItems_CopyItem(struct StringList *items, struct StringList *src) {
    enum HeapID heapID;
    struct StringList *newItem = ListMenuItems_SeekEnd(items, &heapID);
    if (newItem != NULL) {
        newItem->entry = src->entry;
        newItem->index = src->index;
    }
}

struct StringList *ListMenuItems_SeekEnd(struct StringList *items, enum HeapID *heapIdPtr) {
    struct StringList *ret;
    for (; items->entry != NULL; items++) {
        if (items->entry == (struct String *)-1u) {
            GF_ASSERT(0);
            return NULL;
        }
    }
    ret = items;
    for (; items->entry != (struct String *)-1u; items++)
        ;
    *heapIdPtr = (enum HeapID)items->index;
    return ret;
}

void ListMenuItems_DestroyMenuStrings(struct StringList *items) {
    s32 i;
    for (i = 0; items[i].entry != (struct String *)-1u; i++) {
        if (items[i].entry == NULL) {
            break;
        }
        String_Delete(items[i].entry);
        items[i].entry = NULL;
    }
}
