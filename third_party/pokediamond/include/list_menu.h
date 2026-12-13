#ifndef POKEDIAMOND_LIST_MENU_H
#define POKEDIAMOND_LIST_MENU_H

#include "list_menu_cursor.h"
#include "list_menu_items.h"

#define LIST_HEADER         -3
#define LIST_CANCEL         -2
#define LIST_NOTHING_CHOSEN -1

#define LIST_NO_MULTIPLE_SCROLL   0
#define LIST_MULTIPLE_SCROLL_DPAD 1
#define LIST_MULTIPLE_SCROLL_L_R  2

struct ListMenu;

// TODO: Document remaining fields.
// A lot of these are named based on similar fields in gen 3.

typedef void (*LM_MoveCursorFunc_t)(struct ListMenu *list, u32 index, u8 onInit);
typedef void (*LM_ItemPrintFunc_t)(struct ListMenu *list, u32 index, u8 y);

#include "../layer/list_menu_template.h"

#include "../layer/list_menu.h"

struct ListMenu *ListMenuInit(const struct ListMenuTemplate *template, u16 cursorPos, u16 itemsAbove, u8 heapID);
s32 ListMenu_ProcessInput(struct ListMenu *list);
void DestroyListMenu(struct ListMenu *list, u16 *cursorPos, u16 *itemsAbove);
void RedrawListMenu(struct ListMenu *list);
s32 ListMenuTestInputInternal(struct ListMenu *list, const struct ListMenuTemplate *template, u16 cursorPos, u16 itemsAbove, u16 updateFlag, u16 input, u16 *newCursorPos, u16 *newItemsAbove);
s32 ListMenuTestInput(struct ListMenu *list, const struct ListMenuTemplate *template, u16 cursorPos, u16 itemsAbove, u16 input, u16 *newCursorPos, u16 *newItemsAbove);
void ListMenuOverrideSetColors(struct ListMenu *list, u8 cursorPal, u8 fillValue, u8 cursorShadowPal);
void ListMenuGetCurrentItemArrayId(struct ListMenu *list, u16 *index_p);
void ListMenuGetScrollAndRow(struct ListMenu *list, u16 *cursorPos_p, u16 *itemsAbove_p);
u8 ListMenuGetUnk33(struct ListMenu *list);
s32 ListMenuGetValueByArrayId(struct ListMenu *list, s32 index);
intptr_t ListMenuGetTemplateField(struct ListMenu *list, u32 attr);
void ListMenuSetTemplateField(struct ListMenu *list, u32 attr, intptr_t value);
void ListMenuGetItemStr(struct ListMenu *list, struct StringList *items);
void ListMenuPrint(struct ListMenu *list, struct String *str, u8 x, u8 y);
void ListMenuErasePrintedCursor(struct ListMenu *list, u16 itemsAbove);
u8 ListMenuUpdateSelectedRowIndexAndScrollOffset(struct ListMenu *list, u8 movingDown);
void ListMenuScroll(struct ListMenu *list, u8 count, u8 movingDown);
void ListMenuCopyToVram(struct ListMenu *list);

#endif // POKEDIAMOND_LIST_MENU_H
