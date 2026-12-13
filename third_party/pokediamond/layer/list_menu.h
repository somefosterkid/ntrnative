#ifndef LAYER_LIST_MENU_H
#define LAYER_LIST_MENU_H

#include <nitro/types.h>
#include "list_menu_template.h"

struct ListMenu {
    /* 0x00 */ struct ListMenuTemplate template;
    /* 0x20 */ u8 cursorPal : 4;
    /* 0x20 */ u8 fillValue : 4;
    /* 0x21 */ u8 cursorShadowPal : 4;
    /* 0x21 */ u8 unk_21_4 : 4;
    /* 0x22 */ u8 lettersSpacing : 6;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 fontId : 7;
    /* 0x24 */ u8 overrideEnabled : 1;
    /* 0x28 */ struct ListMenuCursor *cursor;
    /* 0x2C */ u16 cursorPos;
    /* 0x2E */ u16 itemsAbove;
    /* 0x30 */ u8 unk_30;
    /* 0x31 */ u8 unk_31;
    /* 0x32 */ u8 taskId;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 heapID;
};

#endif // LAYER_LIST_MENU_H
