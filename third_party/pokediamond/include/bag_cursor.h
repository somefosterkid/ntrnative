#ifndef POKEDIAMOND_BAG_CURSOR_H
#define POKEDIAMOND_BAG_CURSOR_H

#include "global.h"

#include "heap.h"

#include "../layer/field_bag_cursor.h"

#include "../layer/battle_bag_cursor.h"

#include "../layer/bag_cursor.h"

BagCursor *BagCursor_New(enum HeapID heapID);
void BagCursor_Field_PocketGetPosition(BagCursor *cursor, u32 pocket, u8 *position, u8 *scroll);
u16 BagCursor_Field_GetPocket(BagCursor *cursor);
void BagCursor_Field_PocketSetPosition(BagCursor *cursor, u32 pocket, u8 position, u8 scroll);
void BagCursor_Field_SetPocket(BagCursor *cursor, u16 pocket);
void BagCursor_Battle_PocketGetPosition(BagCursor *cursor, u32 pocket, u8 *position, u8 *scroll);
u16 BagCursor_Battle_GetLastUsedItem(BagCursor *cursor);
u16 BagCursor_Battle_GetLastUsedPocket(BagCursor *cursor);
u16 BagCursor_Battle_GetPocket(BagCursor *cursor);
void BagCursor_Battle_PocketSetPosition(BagCursor *cursor, u32 pocket, u8 position, u8 scroll);
void BagCursor_Battle_Init(BagCursor *cursor);
void BagCursor_Battle_SetLastUsedItem(BagCursor *cursor, u16 itemId, u16 pocket);
void BagCursor_Battle_SetPocket(BagCursor *cursor, u16 pocket);

#endif // POKEDIAMOND_BAG_CURSOR_H
