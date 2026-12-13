#ifndef LAYER_LIST_MENU_TEMPLATE_H
#define LAYER_LIST_MENU_TEMPLATE_H

#include <nitro/types.h>

struct ListMenuTemplate {
    /* 0x00 */ const struct StringList *choices;
    /* 0x04 */ void (*cursorCallback)(struct ListMenu *, u32, u8);
    /* 0x08 */ void (*printCallback)(struct ListMenu *, u32, u8);
    /* 0x0C */ struct Window *window;
    /* 0x10 */ u16 count;
    /* 0x12 */ u16 maxDisplay;
    /* 0x14 */ u8 headerXOffset;
    /* 0x15 */ u8 textXOffset;
    /* 0x16 */ u8 cursorXOffset;
    /* 0x17 */ u8 yOffset : 4;
    /* 0x17 */ u8 textColorFg : 4;
    /* 0x18 */ u8 textColorBg : 4;
    /* 0x18 */ u8 textColorShadow : 4;
    /* 0x19 */ u16 letterSpacing : 3;
    /* 0x19 */ u16 lineSpacing : 4;
    /* 0x19 */ u16 pagerMode : 2;
    /* 0x1A */ u16 fontID : 6;
    /* 0x1A */ u16 cursorType : 1;
    /* 0x1C */ void *parent;
};

#endif // LAYER_LIST_MENU_TEMPLATE_H
