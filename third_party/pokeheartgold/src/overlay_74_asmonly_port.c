#include "global.h"

#include "constants/sndseq.h"

#include "msgdata/msg.naix"
#include "msgdata/msg/msg_0247.h"

#include "list_menu.h"
#include "list_menu_items.h"
#include "overlay_74_mystery_gift_app_data.h"
#include "overlay_74_mystery_gift_menu.h"
#include "overlay_74_mystery_gift_statics.h"
#include "overlay_manager.h"
#include "unk_02005D10.h"
#include "overlay_74_ranger_link_manager.h"
#include "overlay_74_main_menu_util.h"
#include "player_data.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_0200B150.h"
#include "pm_agb_save.h"
#include "overlay_74_wonder_cards_app_data.h"
#include "bg_window.h"
#include "filesystem_files_def.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "mystery_gift.h"
#include "sprite.h"

// Asm-only functions of overlay 74 (ov74_*.s keep the DS code); these bodies are for the port build.
#if defined(SDK_PORT) || defined(NONMATCHING)
extern u16 ov74_0223D090[6];
extern u16 ov74_0223D080[14];

u16 ov74_02228C84(u16 platinumCharcode);
void ov74_IntToWstring5(u16 *dest, int id);
void NNS_G2dInitOamManagerModule(void);
u16 ov74_02233A88(const void *data, u16 size);
u16 ov74_02233ACC(int gbaSectorID);
u16 ov74_02233C08(void *buffer, u32 *slot, u32 *counter);
void ov74_02233AB8(int gbaSectorID, void *dest);
void *ov74_02233B04(s32 gbaSectorID);
s32 ov74_02233DBC(s16 sectorID);

// Copies the player's name (8 chars) and the 5-digit visible trainer ID into the link screen's text buffers
// (ov74_0223D080 = name, ov74_0223D090 = ID string; the last word of the ID string is cleared).
void ov74_02228D20(RangerLinkManager *rangerLinkMan) {
    const u16 *name = PlayerProfile_GetNamePtr(rangerLinkMan->trainerInfo);
    s32 i;

    for (i = 0; i < 8; i++) {
        ov74_0223D080[i] = ov74_02228C84(name[i]);
    }
    ov74_IntToWstring5(ov74_0223D090, PlayerProfile_GetTrainerID_VisibleHalf(rangerLinkMan->trainerInfo));
    ov74_0223D080[13] = 0;
}

// Sets up the OAM manager, the sprite list + renderer and one resource manager per resource type.
void ov74_02235690(void) {
    MainMenuUtilManager *utilMan = &ov74_0223D454;
    s32 i;

    NNS_G2dInitOamManagerModule();
    OamManager_Create(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, utilMan->heapID);
    utilMan->spriteManager.spriteList = G2dRenderer_Init(0x80, &utilMan->spriteManager.renderer, utilMan->heapID);
    G2dRenderer_SetSubSurfaceCoords(&utilMan->spriteManager.renderer, 0, FX32_CONST(256));
    utilMan->bottomScreenTopY = FX32_CONST(192);
    for (i = 0; i < 6; i++) {
        utilMan->spriteManager.resourceCollections[i] = Create2DGfxResObjMan(0x20, i, utilMan->heapID);
    }
}

s32 ov74_02229F90(OverlayManager *man);
s32 ov74_02229FF4(OverlayManager *man);
s32 ov74_0222A2A4(OverlayManager *man);
s32 ov74_0222A2E0(OverlayManager *man);
s32 ov74_0222A35C(OverlayManager *man);
s32 ov74_0222A3CC(OverlayManager *man);
s32 ov74_0222A494(OverlayManager *man);
s32 ov74_0222A4CC(OverlayManager *man);
s32 ov74_0222A504(OverlayManager *man);
s32 ov74_0222A538(OverlayManager *man);
s32 ov74_0222A560(OverlayManager *man);
s32 ov74_0222A5AC(OverlayManager *man);
s32 ov74_0222A5CC(OverlayManager *man);
s32 ov74_0222A650(OverlayManager *man);
s32 ov74_0222A688(OverlayManager *man);
s32 ov74_0222A6C0(OverlayManager *man);

// The Mystery Gift list menus (asm tables on the DS, whose values are code addresses: see overlay_74_mystery_gift_menu.h).
MysteryGiftMenuOption ov74_0223C220[2] = { { 0x12, MG_MENU_CB_0222A560 }, { 0x13, MG_MENU_CB_0222A2A4 } };
MysteryGiftMenuOption ov74_0223C230[2] = { { 0x12, MG_MENU_CB_0222A4CC }, { 0x13, MG_MENU_CB_0222A2A4 } };
MysteryGiftMenuOption ov74_0223C240[2] = { { 0x12, MG_MENU_CB_0222A504 }, { 0x13, MG_MENU_CB_0222A538 } };
MysteryGiftMenuOption ov74_0223C250[2] = { { 0x12, MG_MENU_CB_02229F90 }, { 0x13, MG_MENU_CB_0222A2A4 } };
MysteryGiftMenuOption ov74_0223C260[2] = { { 0x12, MG_MENU_CB_02229FF4 }, { 0x13, MG_MENU_CB_0222A494 } };
MysteryGiftMenuOption ov74_0223C290[2] = { { msg_0247_00012, MG_MENU_CB_0222A5CC }, { msg_0247_00013, MG_MENU_CB_0222A650 } };
MysteryGiftMenuOption ov74_0223C2A0[2] = { { msg_0247_00021, MG_MENU_CB_0222A688 }, { msg_0247_00014, MG_MENU_CB_0222A6C0 } };
MysteryGiftMenuOption ov74_0223C2B0[4] = {
    { msg_0247_00015, MG_MENU_CB_0222A2E0 },
    { msg_0247_00020, MG_MENU_CB_0222A3CC },
    { msg_0247_00016, MG_MENU_CB_0222A35C },
    { msg_0247_00017, MG_MENU_CB_0222A5AC },
};

static const MysteryGiftMenuFunc sMenuCallbacks[MG_MENU_CB_COUNT] = {
    [MG_MENU_CB_02229F90] = ov74_02229F90,
    [MG_MENU_CB_02229FF4] = ov74_02229FF4,
    [MG_MENU_CB_0222A2A4] = ov74_0222A2A4,
    [MG_MENU_CB_0222A2E0] = ov74_0222A2E0,
    [MG_MENU_CB_0222A35C] = ov74_0222A35C,
    [MG_MENU_CB_0222A3CC] = ov74_0222A3CC,
    [MG_MENU_CB_0222A494] = ov74_0222A494,
    [MG_MENU_CB_0222A4CC] = ov74_0222A4CC,
    [MG_MENU_CB_0222A504] = ov74_0222A504,
    [MG_MENU_CB_0222A538] = ov74_0222A538,
    [MG_MENU_CB_0222A560] = ov74_0222A560,
    [MG_MENU_CB_0222A5AC] = ov74_0222A5AC,
    [MG_MENU_CB_0222A5CC] = ov74_0222A5CC,
    [MG_MENU_CB_0222A650] = ov74_0222A650,
    [MG_MENU_CB_0222A688] = ov74_0222A688,
    [MG_MENU_CB_0222A6C0] = ov74_0222A6C0,
};

// Polls the current list menu: cancel calls onCancel (if any), a chosen entry calls its callback (remembered in
// ov74_0223D0A8.selected); a callback result other than -1 becomes the next state.
void ov74_0222AB0C(OverlayManager *man, int *state, MysteryGiftMenuFunc onCancel) {
    MysteryGiftAppData *appData = OverlayManager_GetData(man);
    s32 input = ListMenu_ProcessInput(appData->listMenu);
    s32 next;

    if (input == LIST_NOTHING_CHOSEN) {
        return;
    }
    PlaySE(SEQ_SE_DP_SELECT);
    if (input == LIST_CANCEL) {
        if (onCancel == NULL) {
            return;
        }
        next = onCancel(man);
    } else {
        if (input == MG_MENU_CB_NONE) {
            return;
        }
        ov74_0223D0A8.selected = sMenuCallbacks[input];
        next = ov74_0223D0A8.selected(man);
    }
    if (next != -1) {
        *state = next;
    }
}

// Reads both save slots of the GBA cartridge; returns 0 if slot data was recovered completely, else an error code
// (5/6/7 = unreadable / incomplete slot, 4 = some sectors missing). Valid sectors are copied into the migration record.
u16 ov74_02233CE4(void) {
    u16 result = ov74_02233C08(ov74_0223D33C.buffer, &ov74_0223D33C.slot, &ov74_0223D33C.counter);
    PmAgbSector *sector;
    u32 sectorMask;
    s32 i;

    switch (result) {
    case 0xFF:
        return 5;
    case 0:
        return 7;
    case 2:
        return 6;
    }
    if (ov74_0223D33C.slot > 1) {
        return 6;
    }
    sectorMask = 0;
    sector = (PmAgbSector *)ov74_0223D33C.buffer;
    for (i = 0; i < 14; i++) {
        ov74_02233AB8(ov74_0223D33C.slot * 14 + i, sector);
        if (sector->signature == 0x08012025 && sector->checksum == ov74_02233A88(sector, ov74_02233ACC(sector->sectorID))) {
            ov74_0223D33C.counter = sector->counter;
            sectorMask |= 1 << sector->sectorID;
            MIi_CpuCopy32(sector, ov74_02233B04(sector->sectorID), ov74_02233ACC(sector->sectorID));
            if (sector->sectorID == 0) {
                ov74_0223D33C.firstSector = i;
            }
        }
    }
    return sectorMask == 0x3FFF ? 0 : 4;
}

s32 sPmAgbCartridgeBank = -1;

// Picks the flash bank to write (the one not holding the current save) once, then writes sector 0 of the new save.
BOOL ov74_02233E8C(void) {
    if (ov74_0223D33C.sectorsWritten != 0) {
        return FALSE;
    }
    sPmAgbCartridgeBank = (ov74_0223D33C.slot == 1) ? 0 : 1;
    ov74_0223D33C.counter++;
    if (sPmAgbCartridgeBank < 0) {
        return FALSE;
    }
    ov74_02233DBC(0);
    return TRUE;
}

u8 ov74_02235AC4(u32 giftType);
void ov74_02235BD0(MainMenuUtilManager *utilMan);
void ov74_02235C10(MainMenuUtilManager *utilMan, u32 giftType, WonderCard *wonderCard);
void ov74_02235CE4(MainMenuUtilManager *utilMan, u32 giftType, WonderCard *wonderCard, u32 unused);
void ov74_02235DA4(MainMenuUtilManager *utilMan);

extern StateTransitionMenuOptionTemplate ov74_0223C2F0[6];
void ov74_0222D11C(WonderCardsAppData *appData, StateTransitionMenuOptionTemplate *entries, int numEntries, Window *window, int startCursorPos);

// Rebuilds the Wonder Card actions menu (ov74_0223C2F0[2..5]: the share entry [3] only if the card can still be shared)
// as a window anchored to the bottom of the message-box template.
BOOL ov74_0222D690(WonderCardsAppData *appData, Window *window, u32 color) {
    StateTransitionMenuOptionTemplate entries[4];
    WonderCardsAppWindowTemplate *tmpl;
    int numEntries = 1;
    int yOffset;

    entries[0] = ov74_0223C2F0[2];
    if (appData->wonderCards[appData->selectedWondercardSlot]->shareMax != 0) {
        entries[numEntries++] = ov74_0223C2F0[3];
    }
    entries[numEntries++] = ov74_0223C2F0[4];
    entries[numEntries++] = ov74_0223C2F0[5];
    tmpl = appData->messageBoxTemplate;
    ClearWindowTilemapAndCopyToVram(window);
    RemoveWindow(window);
    yOffset = (4 - numEntries) * 2;
    AddWindowParameterized(appData->bgConfig, window, 2, tmpl->tilemapLeft, tmpl->tilemapTop + yOffset, tmpl->width, tmpl->height - yOffset, 15, appData->messageBoxBaseTile);
    ov74_0222D11C(appData, entries, numEntries, window, 0);
    return TRUE;
}

// Loads the gift-screen background graphics on the sub screen, then sets up the gift sprite for the gift type
// (type 7 also sets the sprite delay) and hides it again.
void ov74_02235DC4(BgConfig *bgConfig, WonderCard *wonderCard) {
    MainMenuUtilManager *utilMan = &ov74_0223D454;
    u32 giftType = wonderCard->tag;
    u8 palette = ov74_02235AC4(giftType);
    NNSG2dScreenData *screenData;
    void *screenFile;

    GfGfxLoader_LoadCharData(NARC_a_1_1_3, 0x22, bgConfig, GF_BG_LYR_SUB_1, 0, 0x1400, TRUE, utilMan->heapID);
    screenFile = GfGfxLoader_LoadFromNarc(NARC_a_1_1_3, 0x23, TRUE, utilMan->heapID, FALSE);
    NNS_G2dGetUnpackedScreenData(screenFile, &screenData);
    BG_LoadScreenTilemapData(bgConfig, GF_BG_LYR_SUB_1, screenData->rawData, 0x600);
    Heap_Free(screenFile);
    BgTilemapRectChangePalette(bgConfig, GF_BG_LYR_SUB_1, 0, 0, 0x20, 0x18, palette + 8);
    ScheduleBgTilemapBufferTransfer(bgConfig, GF_BG_LYR_SUB_1);
    utilMan->onVBlank = ov74_02235DA4;
    utilMan->bgConfig = bgConfig;
    switch (giftType) {
    case 4:
    case 5:
    case 6:
    case 11:
        ov74_02235BD0(utilMan);
        break;
    case 7:
        utilMan->giftSpriteDelay = 0x78;
        // fallthrough
    case 1:
    case 2:
    case 13:
        ov74_02235C10(utilMan, giftType, wonderCard);
        break;
    case 3:
    case 8:
    case 9:
    case 10:
    case 12:
    case 14:
    case 15:
        ov74_02235CE4(utilMan, giftType, wonderCard, 0);
        break;
    }
    Sprite_SetDrawFlag(utilMan->mysteryGiftSprite, FALSE);
}
#endif
