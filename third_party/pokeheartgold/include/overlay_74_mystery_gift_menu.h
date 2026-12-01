#ifndef POKEHEARTGOLD_OVERLAY_74_MYSTERY_GIFT_MENU_H
#define POKEHEARTGOLD_OVERLAY_74_MYSTERY_GIFT_MENU_H

#include "global.h"

struct OverlayManager;

// A Mystery Gift state callback: returns the next state (-1: stay).
typedef s32 (*MysteryGiftMenuFunc)(struct OverlayManager *man);

// One option of the Mystery Gift app's list menus: an entry of msg_0247 and the menu value ov74_0222AB0C acts on.
// On the DS the value is the (32-bit) address of the MysteryGiftMenuFunc to call; a code pointer does not fit a u32 on a
// 64-bit host, so there it is an enum MysteryGiftMenuCallback (ov74_0222AB0C looks it up in a table).
typedef struct MysteryGiftMenuOption {
    int textEntryId;
    u32 value;
} MysteryGiftMenuOption;

#if defined(SDK_PORT) || defined(NONMATCHING)
enum MysteryGiftMenuCallback {
    MG_MENU_CB_NONE = 0, // ListMenu_ProcessInput treats 0 as "nothing chosen"
    MG_MENU_CB_02229F90,
    MG_MENU_CB_02229FF4,
    MG_MENU_CB_0222A2A4,
    MG_MENU_CB_0222A2E0,
    MG_MENU_CB_0222A35C,
    MG_MENU_CB_0222A3CC,
    MG_MENU_CB_0222A494,
    MG_MENU_CB_0222A4CC,
    MG_MENU_CB_0222A504,
    MG_MENU_CB_0222A538,
    MG_MENU_CB_0222A560,
    MG_MENU_CB_0222A5AC,
    MG_MENU_CB_0222A5CC,
    MG_MENU_CB_0222A650,
    MG_MENU_CB_0222A688,
    MG_MENU_CB_0222A6C0,
    MG_MENU_CB_COUNT,
};
#endif

extern MysteryGiftMenuOption ov74_0223C220[]; // the 0x70 bytes after it hold two more options on the DS (see ov74_0223C290)
extern MysteryGiftMenuOption ov74_0223C230[2];
extern MysteryGiftMenuOption ov74_0223C240[2];
extern MysteryGiftMenuOption ov74_0223C250[2];
extern MysteryGiftMenuOption ov74_0223C260[2];
#if defined(SDK_PORT) || defined(NONMATCHING)
extern MysteryGiftMenuOption ov74_0223C290[2]; // asm: unlabelled, 0x70 bytes after ov74_0223C220
#endif
extern MysteryGiftMenuOption ov74_0223C2A0[2];
extern MysteryGiftMenuOption ov74_0223C2B0[4];

void ov74_0222AB0C(struct OverlayManager *man, int *state, MysteryGiftMenuFunc onCancel);

#endif // POKEHEARTGOLD_OVERLAY_74_MYSTERY_GIFT_MENU_H
