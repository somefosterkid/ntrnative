#ifndef POKEDIAMOND_LIST_MENU_ITEMS_H
#define POKEDIAMOND_LIST_MENU_ITEMS_H

#include "msgdata.h"
#include "string16.h"

#include "../layer/string_list.h"

struct StringList *ListMenuItems_New(u32 count, enum HeapID heapID);
void ListMenuItems_Delete(struct StringList *items);
void ListMenuItems_AppendFromMsgData(struct StringList *items, struct MsgData *msgData, u32 msgNo, s32 value);
void ListMenuItems_AddItem(struct StringList *items, struct String *str, s32 value);
void ListMenuItems_CopyItem(struct StringList *items, struct StringList *src);
struct StringList *ListMenuItems_SeekEnd(struct StringList *items, enum HeapID *heapIdPtr);
void ListMenuItems_DestroyMenuStrings(struct StringList *items);

#endif // POKEDIAMOND_LIST_MENU_ITEMS_H
