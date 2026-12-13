#include "applications/pokedex/ov21_021E1924.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/infomain.h"
#include "applications/pokedex/infomain_foreign.h"
#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    PokedexSortData *unk_04;
    InfoMainState *unk_08;
    PokedexScreenManager *unk_0C;
    PokedexScreenManager *unk_10;
    const PokedexScreenManager *unk_14;
} UnkStruct_ov21_021E1A7C;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E1E8C;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E1E8C unk_08;
    int unk_10;
    int unk_14[8];
    int unk_34;
    u32 unk_38;
} UnkStruct_ov21_021E1E74;

typedef struct {
    Sprite *unk_00[8];
    PokedexTextData *unk_20[8];
    SpriteResource *unk_40[4];
    Sprite *unk_50[8];
    SpriteResource *unk_70[4];
    int unk_80[8];
    void *unk_A0[8];
    u32 unk_C0;
} UnkStruct_ov21_021E2588;

UnkStruct_ov21_021E1A7C *ov21_021E199C(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E19FC(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E1A24(enum HeapID heapID, PokedexApp *param1);
void ov21_021E1A7C(UnkStruct_ov21_021E1A7C *param0);
void ov21_021E1A90(PokedexGraphicData **param0);
void ov21_021E1AA4(UnkStruct_ov21_021D4660 *param0);
int ov21_021E1ACC(void);
int ov21_021E1AD0(PokedexDataManager *dataMan, void *data);
int ov21_021E1B14(PokedexDataManager *dataMan, void *data);
int ov21_021E1B54(PokedexDataManager *dataMan, void *data);
int ov21_021E1B68(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E1BFC(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E1CB8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021E2588(UnkStruct_ov21_021E2588 *param0);
void ov21_021E25C0(UnkStruct_ov21_021E2588 *param0);
void ov21_021E25F8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);
BOOL ov21_021E2664(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);
void ov21_021E1D40(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, enum HeapID heapID);
void ov21_021E1E00(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
void ov21_021E1E74(UnkStruct_ov21_021E1E74 *param0);
void ov21_021E1E8C(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021E26A0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);
void ov21_021E274C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);
void ov21_021E28D0(UnkStruct_ov21_021E2588 *param0, const UnkStruct_ov21_021E1E74 *param1);
void ov21_021E29A4(Sprite *param0, int param1, int param2);
void ov21_021E2968(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
void ov21_021E2014(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E2044(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E20A4(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021E2180(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E226C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);
void ov21_021E22C8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E2458(UnkStruct_ov21_021E2588 *param0);
void ov21_021E2478(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E256C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);
void ov21_021E275C(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2);
void ov21_021E27C0(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2, int param3);
void ov21_021E2864(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
void ov21_021E28A8(UnkStruct_ov21_021E1E74 *param0);

extern u32 const Unk_ov21_021E9D80[(7 - 2 + 1)];

extern u32 const Unk_ov21_021E9D98[(7 - 2 + 1)];

void ov21_021E1924(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E1984(PokedexScreenManager *param0);

UnkStruct_ov21_021E1A7C *ov21_021E199C(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E19FC(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E1A24(enum HeapID heapID, PokedexApp *param1);

void ov21_021E1A7C(UnkStruct_ov21_021E1A7C *param0);

void ov21_021E1A90(PokedexGraphicData **param0);

void ov21_021E1AA4(UnkStruct_ov21_021D4660 *param0);

int ov21_021E1ACC(void);

int ov21_021E1AD0(PokedexDataManager *dataMan, void *data);

int ov21_021E1B14(PokedexDataManager *dataMan, void *data);

int ov21_021E1B54(PokedexDataManager *dataMan, void *data);

int ov21_021E1B68(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E1BFC(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E1CB8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E1A7C *v0 = data;
    const UnkStruct_ov21_021E1E74 *v1 = dataMan->pageData;
    PokedexGraphicData **v2 = graphics;
    UnkStruct_ov21_021E2588 *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        PokedexGraphics_SetStaticCursorSize(&(*v2)->cursorGraphics, 1);
        ov21_021E25F8(v3, v2, v0, 0);
        graphicsMan->state++;
        break;
    case 1:
        if (ov21_021E2664(v3, v2, v0, 0)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        ov21_021E2044(v3, v2, graphicsMan->heapID);
        graphicsMan->state++;
        break;
    case 3:
        Heap_Free(graphicsMan->pageGraphics);
        graphicsMan->state++;
        break;
    case 4:
        return 1;
    default:
        break;
    }

    return 0;
}

void ov21_021E1D40(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, enum HeapID heapID)
{
    param0->unk_04 = Heap_Alloc(heapID, sizeof(TouchScreenHitTable) * 8);

    PokedexMain_SetHitTableRect(&param0->unk_04[0], 132 - (40 / 2), 132 + (40 / 2), 128 - (160 / 2), 128 + (160 / 2));
    PokedexMain_SetHitTableRect(&param0->unk_04[1], 76 - (40 / 2), 76 + (40 / 2), 128 - (160 / 2), 128 + (160 / 2));
    PokedexMain_SetHitTableRect(&param0->unk_04[2], 176 - (32 / 2), 176 + (32 / 2), 28 - (40 / 2), 28 + (40 / 2));
    PokedexMain_SetHitTableRect(&param0->unk_04[3], 176 - (32 / 2), 176 + (32 / 2), 68 - (40 / 2), 68 + (40 / 2));
    PokedexMain_SetHitTableRect(&param0->unk_04[4], 176 - (32 / 2), 176 + (32 / 2), 108 - (40 / 2), 108 + (40 / 2));
    PokedexMain_SetHitTableRect(&param0->unk_04[5], 176 - (32 / 2), 176 + (32 / 2), 148 - (40 / 2), 148 + (40 / 2));
    PokedexMain_SetHitTableRect(&param0->unk_04[6], 176 - (32 / 2), 176 + (32 / 2), 188 - (40 / 2), 188 + (40 / 2));
    PokedexMain_SetHitTableRect(&param0->unk_04[7], 176 - (32 / 2), 176 + (32 / 2), 228 - (40 / 2), 228 + (40 / 2));

    param0->unk_08.unk_00 = param1;
    param0->unk_08.unk_04 = param0;
    param0->unk_00 = TouchScreenActions_RegisterHandler(param0->unk_04, 8, ov21_021E1E8C, &param0->unk_08, heapID);
}

void ov21_021E1E00(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1)
{
    int v0;

    for (v0 = 0; v0 < 8; v0++) {
        param0->unk_14[v0] = 3;
    }

    TouchScreenActions_HandleAction(param0->unk_00);

    switch (param0->unk_10) {
    case 0:
        param0->unk_14[2] = 1;
        break;
    case 1:
        param0->unk_14[3] = 1;
        break;
    case 2:
        param0->unk_14[4] = 1;
        break;
    case 3:
        param0->unk_14[5] = 1;
        break;
    case 4:
        param0->unk_14[6] = 1;
        break;
    case 5:
        param0->unk_14[7] = 1;
        break;
    default:
        break;
    }

    switch (param0->unk_34) {
    case 0:
        param0->unk_14[0] = 2;
        break;
    case 1:
        param0->unk_14[1] = 2;
        break;
    default:
        break;
    }
}

void ov21_021E1E74(UnkStruct_ov21_021E1E74 *param0)
{
    TouchScreenActions_Free(param0->unk_00);
    Heap_Free(param0->unk_04);

    param0->unk_04 = NULL;
}

void ov21_021E1E8C(u32 param0, enum TouchScreenButtonState param1, void *param2)
{
    UnkStruct_ov21_021E1E8C *v0 = param2;
    UnkStruct_ov21_021E1A7C *v1 = v0->unk_00;
    UnkStruct_ov21_021E1E74 *v2 = v0->unk_04;
    BOOL v3;

    v2->unk_14[param0] = param1;

    switch (param1) {
    case TOUCH_BUTTON_HELD:
        switch (param0) {
        case 0:
            v2->unk_34 = 0;
            break;
        case 1:
            v2->unk_34 = 1;
            break;
        case 2:
            if (v2->unk_38 & 1) {
                if (v2->unk_10 == 0) {
                    v3 = InfoMain_SetDisplayPosition(v1->unk_08, 1);
                } else {
                    InfoMain_SetEntryOffset(v1->unk_08, 0);
                    v3 = 1;
                }

                if (v3) {
                    ov21_021E27C0(v2, v1, v2->unk_10, 0);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                }
            }
            break;
        case 3:
            if (v2->unk_38 & 2) {
                if (v2->unk_10 == 1) {
                    v3 = InfoMainForeign_GetScreenStateCount(v1->unk_10);
                } else {
                    InfoMainForeign_SetEntryOffset(v1->unk_10, 0);
                    v3 = 1;
                }

                if (v3) {
                    ov21_021E27C0(v2, v1, v2->unk_10, 1);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                }
            }
            break;
        case 4:
            if (v2->unk_38 & 4) {
                if (v2->unk_10 == 2) {
                    v3 = InfoMainForeign_GetScreenStateCount(v1->unk_10);
                } else {
                    InfoMainForeign_SetEntryOffset(v1->unk_10, 0);
                    v3 = 1;
                }

                if (v3) {
                    ov21_021E27C0(v2, v1, v2->unk_10, 2);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                }
            }
            break;
        case 5:
            if (v2->unk_38 & 8) {
                if (v2->unk_10 == 3) {
                    v3 = InfoMainForeign_GetScreenStateCount(v1->unk_10);
                } else {
                    InfoMainForeign_SetEntryOffset(v1->unk_10, 0);
                    v3 = 1;
                }

                if (v3) {
                    ov21_021E27C0(v2, v1, v2->unk_10, 3);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                }
            }
            break;
        case 6:
            if (v2->unk_38 & 16) {
                if (v2->unk_10 == 4) {
                    v3 = InfoMainForeign_GetScreenStateCount(v1->unk_10);
                } else {
                    InfoMainForeign_SetEntryOffset(v1->unk_10, 0);
                    v3 = 1;
                }

                if (v3) {
                    ov21_021E27C0(v2, v1, v2->unk_10, 4);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                }
            }
            break;
        case 7:
            if (v2->unk_38 & 32) {
                if (v2->unk_10 == 5) {
                    v3 = InfoMainForeign_GetScreenStateCount(v1->unk_10);
                } else {
                    InfoMainForeign_SetEntryOffset(v1->unk_10, 0);
                    v3 = 1;
                }

                if (v3) {
                    ov21_021E27C0(v2, v1, v2->unk_10, 5);
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                }
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

void ov21_021E2014(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID)
{
    ov21_021E20A4(param1, heapID);
    ov21_021E2180(param0, param1, heapID);
    ov21_021E22C8(param0, param1, heapID);
    ov21_021E2478(param0, param1, heapID);
}

void ov21_021E2044(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID)
{
    int v0;

    PokedexGraphics_LoadGraphicNarcPaletteData(*param1, background_sub_2_NCLR, 4, 4 * 32, 32, heapID);
    PokedexGraphics_LoadGraphicNarcPaletteData(*param1, background_sub_2_NCLR, 4, 5 * 32, 32, heapID);
    ov21_021E2458(param0);
    ov21_021E256C(param0, param1);
    ov21_021E226C(param0, param1);

    for (v0 = 0; v0 < 8; v0++) {
        if (param0->unk_A0[v0]) {
            Heap_Free(param0->unk_A0[v0]);
        }
    }
}

void ov21_021E20A4(PokedexGraphicData **param0, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;

    PokedexGraphics_LoadGraphicNarcCharacterData(*param0, entry_sub_NCGR_lz, (*param0)->bgConfig, 6, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, info_sub_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 6, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, info_sub_unpressed_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 6, v1->rawData, ((128 - (160 / 2)) / 8), ((132 - (40 / 2)) / 8), v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, info_sub_pressed_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 6, v1->rawData, ((128 - (160 / 2)) / 8), ((76 - (40 / 2)) / 8), v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer((*param0)->bgConfig, 6);
}

void ov21_021E2180(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2)
{
    PokedexGraphicData *v0 = *param1;
    NARC *v1 = PokedexGraphics_GetNARC(v0);

    param0->unk_40[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, size_buttons_pressed_NCGR_lz, TRUE, size_buttons_pressed_NCGR_lz + 5000, NNS_G2D_VRAM_TYPE_2DSUB, param2);

    SpriteTransfer_RequestCharAtEnd(param0->unk_40[0]);
    SpriteResource_ReleaseData(param0->unk_40[0]);

    param0->unk_40[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, size_buttons_pressed_cell_NCER_lz, TRUE, size_buttons_pressed_cell_NCER_lz + 5000, 2, param2);
    param0->unk_40[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, size_buttons_pressed_anim_NANR_lz, TRUE, size_buttons_pressed_anim_NANR_lz + 5000, 3, param2);
    param0->unk_70[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, info_language_buttons_NCGR_lz, TRUE, info_language_buttons_NCGR_lz + 5000, NNS_G2D_VRAM_TYPE_2DSUB, param2);

    SpriteTransfer_RequestCharAtEnd(param0->unk_70[0]);
    SpriteResource_ReleaseData(param0->unk_70[0]);

    param0->unk_70[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, info_language_buttons_cell_NCER_lz, TRUE, info_language_buttons_cell_NCER_lz + 5000, 2, param2);
    param0->unk_70[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, info_language_buttons_anim_NANR_lz, TRUE, info_language_buttons_anim_NANR_lz + 5000, 3, param2);
}

void ov21_021E226C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1)
{
    PokedexGraphicData *v0 = *param1;

    SpriteTransfer_ResetCharTransfer(param0->unk_40[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_40[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_40[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_40[3]);

    SpriteTransfer_ResetCharTransfer(param0->unk_70[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_70[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_70[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_70[3]);
}

void ov21_021E22C8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = *param1;
    int v3;

    SpriteResourcesHeader_Init(&v0, size_buttons_pressed_NCGR_lz + 5000, info_NCLR + 2100, size_buttons_pressed_cell_NCER_lz + 5000, size_buttons_pressed_anim_NANR_lz + 5000, 0xffffffff, 0xffffffff, FALSE, 2, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 31;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = param2;

    v1.position.x = 128 << FX32_SHIFT;
    v1.position.y = 132 << FX32_SHIFT;
    v1.position.y += (192 << FX32_SHIFT);

    param0->unk_00[0] = SpriteList_Add(&v1);
    Sprite_SetAnim(param0->unk_00[0], 0);

    v1.position.x = 128 << FX32_SHIFT;
    v1.position.y = 76 << FX32_SHIFT;
    v1.position.y += (192 << FX32_SHIFT);

    param0->unk_00[1] = SpriteList_Add(&v1);

    Sprite_SetAnim(param0->unk_00[1], 0);
    SpriteResourcesHeader_Init(&v0, info_language_buttons_NCGR_lz + 5000, info_NCLR + 2100, info_language_buttons_cell_NCER_lz + 5000, info_language_buttons_anim_NANR_lz + 5000, 0xffffffff, 0xffffffff, FALSE, 2, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.resourceData = &v0;
    v1.position.y = 176 << FX32_SHIFT;
    v1.position.y += (192 << FX32_SHIFT);

    for (v3 = 0; v3 < (7 - 2 + 1); ++v3) {
        v1.position.x = Unk_ov21_021E9D80[v3];
        param0->unk_00[v3 + 2] = SpriteList_Add(&v1);

        Sprite_SetAnim(param0->unk_00[v3 + 2], Unk_ov21_021E9D98[v3]);
    }

    v1.priority = 31 - 1;

    v1.position.x = (128 + (+32)) << FX32_SHIFT;
    v1.position.y = (132 + 2) << FX32_SHIFT;
    v1.position.y += (192 << FX32_SHIFT);

    param0->unk_50[0] = SpriteList_Add(&v1);
    Sprite_SetAnim(param0->unk_50[0], 13);

    v1.position.x = (128 + -32) << FX32_SHIFT;
    v1.position.y = (76 + 2) << FX32_SHIFT;
    v1.position.y += (192 << FX32_SHIFT);

    param0->unk_50[1] = SpriteList_Add(&v1);
    Sprite_SetAnim(param0->unk_50[1], 12);

    for (v3 = 1 + 1; v3 < 8; v3++) {
        param0->unk_50[v3] = NULL;
    }
}

void ov21_021E2458(UnkStruct_ov21_021E2588 *param0)
{
    int v0;

    for (v0 = 0; v0 < 8; v0++) {
        Sprite_Delete(param0->unk_00[v0]);

        if (param0->unk_50[v0]) {
            Sprite_Delete(param0->unk_50[v0]);
        }
    }
}

void ov21_021E2478(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E256C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);

void ov21_021E2588(UnkStruct_ov21_021E2588 *param0);

void ov21_021E25C0(UnkStruct_ov21_021E2588 *param0);

void ov21_021E25F8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);

BOOL ov21_021E2664(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);

void ov21_021E26A0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);

void ov21_021E274C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);

void ov21_021E275C(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2);

void ov21_021E27C0(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2, int param3);

void ov21_021E2864(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E28A8(UnkStruct_ov21_021E1E74 *param0);

void ov21_021E28D0(UnkStruct_ov21_021E2588 *param0, const UnkStruct_ov21_021E1E74 *param1);

void ov21_021E2968(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E29A4(Sprite *param0, int param1, int param2);
