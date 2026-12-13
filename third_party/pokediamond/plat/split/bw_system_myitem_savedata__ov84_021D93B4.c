// From pokebw2 (GPL-3.0, https://github.com/fuddlesworth/pokebw2), src/system/myitem_savedata.c, ported by tools/port_file.py.
#include "types.h"
#include "save/bag.h"
#include "constants/items.h"
#include "gfl/heap.h"
#include "gfl/key.h"
#include "gfl/std.h"
#include "pml/item.h"

// The bag's save block: the five pockets, the items the player moved to the Free Space, and the cursor memory of the
// bag and the battle bag. The name is the ROM's string. The functions' names are swan's, except where the header
// says otherwise

// The layout of this table is not known: three groups of five words
extern const u32 data_0209dd64[1];

static u32 BagSave_GetPocketPtr(BagSave *bag, u32 pocket, BagItem **items, u32 *max);
u32 func_02007d6c(BagSave *bag, u16 item, BagItem **items, u32 *max, HeapID heapId);
BagItem *BagSave_GetItemHandleAddCheckCore(BagItem *items, u32 max, u32 item, int count, u16 maxCount);
BagItem *func_02007df8(BagSave *bag, u16 item, int count, HeapID heapId);
static BagItem *BagSave_GetItemHandleIfAmountCore(BagItem *items, u32 max, u32 item, u32 count);
BagItem *func_02007ef8(BagSave *bag, u16 item, u32 count, HeapID heapId);
static void BagSave_SwapItems(BagItem *a, BagItem *b);
void BagSave_MoveLastToFirst(BagItem *items, u32 count);
static void BagSave_ClearEmpty(BagItem *items, u32 max);
static void BagSave_Defragment(BagItem *items, u32 max);
void func_020080a0(BagItem *items, u32 max);
void func_020080fc(BagItem *items, u32 max);


u32 func_02007cb0(void);

void func_02007cb8(BagSave *bag);


void BagSave_CopyPocketRaw(BagSave *bag, BagItem *items, u32 pocket, BOOL load);

// A pocket's slots and their number (pokebw2's BagSave_GetPocketPtr)
u32 BagSave_GetPocketPtr(BagSave *bag, u32 pocket, BagItem **items, u32 *max);

// The slots of the pocket an item belongs in, and that pocket (pokebw2's BagSave_GetPocketPtrByItem)
u32 func_02007d6c(BagSave *bag, u16 item, BagItem **items, u32 *max, HeapID heapId);

// The slot that count more of an item go in: the item's own, unless it would hold more than maxCount, or else the
// first empty one
BagItem *BagSave_GetItemHandleAddCheckCore(BagItem *items, u32 max, u32 item, int count, u16 maxCount);

// The slot that count more of an item go in, in its pocket (pokebw2's BagSave_GetItemHandleAddCheck)
BagItem *func_02007df8(BagSave *bag, u16 item, int count, HeapID heapId);

BOOL BagSave_CheckAvailItemSpace(BagSave *bag, u16 item, u16 count, HeapID heapId);

// Adds count of an item, then sorts the Berries and the TMs and HMs, or puts an item the bag didn't hold first
BOOL BagSave_AddItem(BagSave *bag, u16 item, u16 count, HeapID heapId);

// An item's slot, if it holds at least count
BagItem *BagSave_GetItemHandleIfAmountCore(BagItem *items, u32 max, u32 item, u32 count);

// An item's slot in its pocket, if it holds at least count (pokebw2's BagSave_GetItemHandleIfAmount)
BagItem *func_02007ef8(BagSave *bag, u16 item, u32 count, HeapID heapId);

BOOL BagSave_SubItem(BagSave *bag, u16 item, u16 count, HeapID heapId);

BOOL BagSave_CheckAmount(BagSave *bag, u16 item, u16 count, HeapID heapId) {
    if (func_02007ef8(bag, item, count, heapId) != NULL) {
        return TRUE;
    }
    return FALSE;
}

u32 BagSave_GetUniqueItemCount(BagItem *items, u32 max);

// The number of slots of a pocket that hold an item
u32 BagSave_GetPocketItemCount(BagSave *bag, u32 pocket);

u16 BagSave_GetItemCountByID(BagSave *bag, u16 item, HeapID heapId);

void BagSave_SwapItems(BagItem *a, BagItem *b);

// Moves the slots of a pocket up by one and puts the last one first
void BagSave_MoveLastToFirst(BagItem *items, u32 count);

// Clears the count of the slots that hold no item
void BagSave_ClearEmpty(BagItem *items, u32 max);

// Moves the empty slots of a pocket behind the others
void BagSave_Defragment(BagItem *items, u32 max);

// Sorts a pocket by item number, the empty slots last
void func_020080a0(BagItem *items, u32 max);

// Sorts the TMs and HMs by their number, the empty slots last
void func_020080fc(BagItem *items, u32 max);

void sortItemBlocks(BagSave *bag);

BagItem *BagSave_GetItemIndexHandle(BagSave *bag, u32 pocket, u16 index);

u32 PML_ItemGetMaxStorageCount(u16 item);

BagCursor *func_02008254(HeapID heapId);

void func_02008270(BagCursor *cursor, u32 pocket, s16 *row, s16 *scroll);


u16 func_02008284(BagCursor *cursor);

void func_02008288(BagCursor *cursor, u32 pocket, s16 row, s16 scroll);


void func_02008298(BagCursor *cursor, u16 pocket);

void func_0200829c(BagCursor *cursor, u16 pocket, s16 *row, s16 *page);


u16 func_020082b0(BagCursor *cursor);

u16 func_020082b4(BagCursor *cursor);

void func_020082b8(BagCursor *cursor, const s16 *rows, const s16 *pages);


void func_020082d4(BagCursor *cursor, u16 item, u16 pocket);






void func_020082dc(void);



