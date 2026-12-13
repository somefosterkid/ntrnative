/* ov56_0221257C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "savedata.h"

#include "../notwin/ov56_0221257C.h"

struct Options;
void GfGfxLoader_GXLoadPal(enum NarcID narcID, u32 narcMemberIdx, enum PaletteLoadLocation loadLocation, u32 palOffset, u32 size, enum HeapID heapID);
u32 GfGfxLoader_LoadCharData(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, enum HeapID heapID);
void GfGfxLoader_LoadScrnData(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, enum HeapID heapID);
void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);
void GfGfx_EngineBTogglePlanes(u8 layerMask, u8 enable);
void LoadFontPal1(enum PaletteLoadLocation palLocation, u32 palSlotOffset, enum HeapID heapID);
void LoadUserFrameGfx1(BgConfig *bgConfig, u8 bgLayer, u16 tileOffset, u8 palOffset, u8 standardWindowType, u32 heapID);
u16 Options_GetFrame(struct Options *options);
struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);
void sub_0200CD68(BgConfig *bgConfig, u32 bgLayer, u32 tileOffset, u32 palOffset, u8 messageBoxFrame, enum HeapID heapID);

void ov56_0221257C(UnkStruct_ov56_0221257C *arg0) {
    BgConfig *temp_r4;

    temp_r4 = arg0->unk_C0;
    GfGfx_EngineATogglePlanes(1U, 1U);
    GfGfx_EngineATogglePlanes(2U, 1U);
    GfGfx_EngineATogglePlanes(4U, 1U);
    GfGfx_EngineATogglePlanes(8U, 1U);
    GfGfx_EngineBTogglePlanes(1U, 1U);
    GfGfxLoader_GXLoadPal(NARC_INDEX_DATA__WIFIP2PMATCH, 3U, PAL_LOAD_MAIN_BG, 0U, 0U, HEAP_ID_54);
    GfGfxLoader_GXLoadPal(NARC_INDEX_DATA__WIFIP2PMATCH, 3U, PAL_LOAD_SUB_BG, 0U, 0U, HEAP_ID_54);
    LoadFontPal1(PAL_LOAD_MAIN_BG, 0x1A0U, HEAP_ID_54);
    LoadFontPal1(PAL_LOAD_MAIN_BG, 0x180U, HEAP_ID_54);
    GfGfxLoader_LoadCharData(NARC_INDEX_DATA__WIFIP2PMATCH, 2U, temp_r4, 0U, 0U, 0U, 0, HEAP_ID_54);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__WIFIP2PMATCH, 4U, temp_r4, 0U, 0U, 0U, 0, HEAP_ID_54);
    GfGfxLoader_LoadCharData(NARC_INDEX_DATA__WIFIP2PMATCH, 9U, temp_r4, 4U, 0U, 0U, 0, HEAP_ID_54);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__WIFIP2PMATCH, 0xAU, temp_r4, 4U, 0U, 0U, 0, HEAP_ID_54);
    sub_0200CD68(temp_r4, 2U, 0x1E2U, 0xAU, Options_GetFrame(Save_PlayerData_GetOptionsAddr(arg0->unk_C4)), 0x36U);
    LoadUserFrameGfx1(temp_r4, 2U, 0x1D9U, 0xBU, 0U, 0x36U);
    LoadUserFrameGfx1(temp_r4, 1U, 0x1D9U, 0xBU, 0U, 0x36U);
}
