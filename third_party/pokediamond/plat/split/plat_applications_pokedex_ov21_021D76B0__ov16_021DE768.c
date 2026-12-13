#include "applications/pokedex/ov21_021D76B0.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021D5AEC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "math_util.h"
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

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int unk_00[7];
    UnkStruct_ov21_021D5B68 *unk_1C;
    int *unk_20;
    enum HeapID heapID;
} UnkStruct_ov21_021D77D4;

typedef struct {
    PokedexGraphicData *unk_00;
} UnkStruct_ov21_021D77E8;

typedef struct {
    TouchScreenActions *unk_00;
    void *unk_04;
    TouchScreenHitTable *unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    fx32 unk_1C;
    BOOL unk_20;
} UnkStruct_ov21_021D7A64;

typedef struct {
    UnkStruct_ov21_021D7A64 *unk_00;
    UnkStruct_ov21_021D77D4 *unk_04;
} UnkStruct_ov21_021D7B8C;

typedef struct {
    Sprite *unk_00[3];
    PokedexTextData *unk_0C[3];
    Sprite *unk_18;
    Sprite *unk_1C;
    Sprite *unk_20;
    PokedexTextData *unk_24;
    u16 unk_28;
    u16 unk_2A;
    SpriteResource *unk_2C[4];
} UnkStruct_ov21_021D7C64;

UnkStruct_ov21_021D77D4 *ov21_021D7728(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021D7770(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021D7798(enum HeapID heapID, PokedexApp *param1);
void ov21_021D77D4(UnkStruct_ov21_021D77D4 *param0);
void ov21_021D77E8(PokedexGraphicData **param0);
void ov21_021D77FC(UnkStruct_ov21_021D4660 *param0);
int ov21_021D7814(void);
int ov21_021D7818(PokedexDataManager *dataMan, void *data);
int ov21_021D7860(PokedexDataManager *dataMan, void *data);
int ov21_021D78AC(PokedexDataManager *dataMan, void *data);
int ov21_021D78C0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D7950(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D79E4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021D84A8(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);
void ov21_021D7A64(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);
void ov21_021D7B20(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);
void ov21_021D7B70(UnkStruct_ov21_021D7A64 *param0);
void ov21_021D7B8C(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021D84B8(UnkStruct_ov21_021D77D4 *param0);
void ov21_021D7C64(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, enum HeapID heapID);
void ov21_021D7CAC(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021D7CD8(PokedexGraphicData **param0, const UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);
void ov21_021D7D8C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2);
void ov21_021D7E3C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1);
void ov21_021D7E80(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);
void ov21_021D7FEC(UnkStruct_ov21_021D7C64 *param0);
void ov21_021D8018(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);
void ov21_021D81EC(UnkStruct_ov21_021D7C64 *param0);
void ov21_021D820C(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021D828C(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021D853C(UnkStruct_ov21_021D77D4 *param0, int param1);
void ov21_021D82A8(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);
void ov21_021D8324(UnkStruct_ov21_021D7A64 *param0);
void ov21_021D8354(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2, fx32 param3);
void ov21_021D83C0(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2);
void ov21_021D8434(UnkStruct_ov21_021D7A64 *param0, int param1, int param2);
BOOL ov21_021D84E0(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1);
BOOL ov21_021D8508(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1);
void ov21_021D8530(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);
fx32 ov21_021D8580(fx32 param0, s32 param1);

void ov21_021D76B0(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021D7710(PokedexScreenManager *param0);

UnkStruct_ov21_021D77D4 *ov21_021D7728(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021D7770(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021D7798(enum HeapID heapID, PokedexApp *param1);

void ov21_021D77D4(UnkStruct_ov21_021D77D4 *param0);

void ov21_021D77E8(PokedexGraphicData **param0);

void ov21_021D77FC(UnkStruct_ov21_021D4660 *param0);

int ov21_021D7814(void);

int ov21_021D7818(PokedexDataManager *dataMan, void *data);

int ov21_021D7860(PokedexDataManager *dataMan, void *data);

int ov21_021D78AC(PokedexDataManager *dataMan, void *data);

int ov21_021D78C0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D7950(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D79E4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021D7A64(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);

void ov21_021D7B20(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);

void ov21_021D7B70(UnkStruct_ov21_021D7A64 *param0);

void ov21_021D7B8C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021D7C64(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, enum HeapID heapID);

void ov21_021D7CAC(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021D7CD8(PokedexGraphicData **param0, const UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);

void ov21_021D7D8C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2);

void ov21_021D7E3C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1);

void ov21_021D7E80(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);

void ov21_021D7FEC(UnkStruct_ov21_021D7C64 *param0);

void ov21_021D8018(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);

void ov21_021D81EC(UnkStruct_ov21_021D7C64 *param0)
{
    PokedexTextManager_FreeTextData(param0->unk_0C[0]);
    PokedexTextManager_FreeTextData(param0->unk_0C[1]);
    PokedexTextManager_FreeTextData(param0->unk_0C[2]);
    PokedexTextManager_FreeTextData(param0->unk_24);
}

void ov21_021D820C(PokedexGraphicData **param0, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;
    BgConfig *v2 = (*param0)->bgConfig;

    PokedexGraphics_LoadGraphicNarcCharacterData(*param0, scroll_wheel_NCGR_lz, v2, 7, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, scroll_wheel_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect(v2, 7, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer(v2, 7);
    Bg_SetOffset(v2, BG_LAYER_SUB_3, 0, -120);
    Bg_SetOffset(v2, BG_LAYER_SUB_3, 3, 0);
}

void ov21_021D828C(PokedexGraphicData **param0, enum HeapID heapID)
{
    BgConfig *v0 = (*param0)->bgConfig;

    Bg_ClearTilesRange(7, 64, 0, heapID);
    Bg_ClearTilemap(v0, BG_LAYER_SUB_3);
}

void ov21_021D82A8(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1)
{
    int v0;
    PokedexSortData *v1 = param1->unk_1C->unk_04;

    if (param1->unk_1C->unk_0C <= 0) {
        if (param0->unk_10 != 0) {
            if (ov21_021D8508(param0, v1) == 0) {
                ov21_021D8530(param0, param1);
            } else {
                param1->unk_1C->unk_0C = (64 * 10);
                Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            }
        } else {
            param1->unk_1C->unk_08 = 0;
        }
    }

    if (param0->unk_10 < 0) {
        param1->unk_1C->unk_08 = 1;
    } else {
        if (param0->unk_10 > 0) {
            param1->unk_1C->unk_08 = 2;
        }
    }

    if (param1->unk_1C->unk_08 != 0) {
        if (param0->unk_10 < 0) {
            v0 = -param0->unk_10;
        } else {
            v0 = param0->unk_10;
        }

        v0 /= (1024 / (64 * 10));
        param1->unk_1C->unk_0C -= v0;

        if (param1->unk_1C->unk_0C < 0) {
            param1->unk_1C->unk_0C = 0;
        }
    }
}

void ov21_021D8324(UnkStruct_ov21_021D7A64 *param0)
{
    int v0, v1;
    int v2, v3;

    v1 = param0->unk_14 - (128 + 120);
    v0 = param0->unk_18 - (104 + -0);
    v3 = gSystem.touchX - (128 + 120);
    v2 = gSystem.touchY - (104 + -0);

    param0->unk_0C = ApproximateArcLength(v1, v0, v3, v2, 524);
    param0->unk_0C *= 10;
}

void ov21_021D8354(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2, fx32 param3)
{
    int v0 = FX_Mul(param2 * FX32_ONE, param3) >> FX32_SHIFT;

    param0->unk_28 += v0;
    param0->unk_28 &= 0xffff;

    Bg_ScheduleAffineRotation((*param1)->bgConfig, 7, 0, param0->unk_28 / 182);
    Bg_ScheduleAffineRotationCenter((*param1)->bgConfig, 7, 9, 128);
    Bg_ScheduleAffineRotationCenter((*param1)->bgConfig, 7, 12, 104);

    param0->unk_2A = param0->unk_28;
}

void ov21_021D83C0(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2)
{
    int v0;
    int v1;
    int v2 = (64 * 10) - param2->unk_1C->unk_0C;

    v1 = ((25 * 0xffff) / 360) * v2;
    v0 = v1 / (64 * 10);

    if (param2->unk_1C->unk_08 == 1) {
        v0 = -v0;
    }

    param0->unk_28 = param0->unk_2A + v0;
    param0->unk_28 &= 0xffff;

    Bg_ScheduleAffineRotation((*param1)->bgConfig, 7, 0, param0->unk_28 / 182);
    Bg_ScheduleAffineRotationCenter((*param1)->bgConfig, 7, 9, 128);
    Bg_ScheduleAffineRotationCenter((*param1)->bgConfig, 7, 12, 104);

    if (param2->unk_1C->unk_0C == 0) {
        param0->unk_2A = param0->unk_28;
    }
}

void ov21_021D8434(UnkStruct_ov21_021D7A64 *param0, int param1, int param2)
{
    if (param0->unk_0C > 0) {
        if (param0->unk_0C - 2 >= 4) {
            param0->unk_0C -= 2;
        } else {
            param0->unk_0C = 4;
        }
    } else {
        if (param0->unk_0C + 2 <= -4) {
            param0->unk_0C += 2;
        } else {
            param0->unk_0C = -4;
        }
    }

    param0->unk_10 = param0->unk_0C;

    if ((param0->unk_0C <= ((1024 / (64 * 10)) + 32)) && (param0->unk_0C >= -((1024 / (64 * 10)) + 32))) {
        if (param1 == 0) {
            param0->unk_10 = 0;

            if ((param0->unk_0C <= 4) && (param0->unk_0C >= -4)) {
                param0->unk_0C = 0;
                param0->unk_1C = (FX32_CONST(0.30f));
            }
        } else {
            if (param2 == 1) {
                param0->unk_10 = -((1024 / (64 * 10)) + 32);
                param0->unk_0C = -((1024 / (64 * 10)) + 32);
            } else {
                param0->unk_10 = ((1024 / (64 * 10)) + 32);
                param0->unk_0C = ((1024 / (64 * 10)) + 32);
            }
        }
    }
}

void ov21_021D84A8(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4)
{
    ov21_021D1524(param0, textData, param2, param3, param4);
}

void ov21_021D84B8(UnkStruct_ov21_021D77D4 *param0)
{
    UnkStruct_ov21_021D5B68 *v0 = param0->unk_1C;

    if (v0->unk_2C) {
        param0->unk_00[2] = 2;
        return;
    }

    if (v0->unk_34) {
        param0->unk_00[0] = 2;
        return;
    }

    if (v0->unk_30) {
        param0->unk_00[1] = 2;
        return;
    }
}

BOOL ov21_021D84E0(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1)
{
    int v0;

    if (param0->unk_0C != 0) {
        if (param0->unk_0C < 0) {
            v0 = 1;
        } else {
            v0 = -1;
        }

        if (PokedexSort_IsValidStep(param1, v0) == 0) {
            return 0;
        }
    }

    return 1;
}

BOOL ov21_021D8508(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1)
{
    int v0;

    if (param0->unk_10 != 0) {
        if (param0->unk_10 < 0) {
            v0 = 1;
        } else {
            v0 = -1;
        }

        if (PokedexSort_TakeStep(param1, v0) == 0) {
            return 0;
        }
    }

    return 1;
}

void ov21_021D8530(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1)
{
    param0->unk_10 = 0;
    param0->unk_0C = 0;
    param1->unk_1C->unk_08 = 0;
}

void ov21_021D853C(UnkStruct_ov21_021D77D4 *param0, int param1)
{
    if (ov21_021D5B68(param0->unk_1C) == 0) {
        return;
    }

    PokedexSort_SetCurrentStatusIndex(param0->unk_1C->unk_04, param1);

    (*param0->unk_20) |= (0x1 << 0);

    param0->unk_1C->unk_0C = 0;
    param0->unk_1C->unk_20 = 2;
    param0->unk_1C->unk_10 = 1;
    param0->unk_1C->unk_14 = 0;
    param0->unk_1C->unk_08 = 0;
    param0->unk_1C->unk_1C = 0;
}

fx32 ov21_021D8580(fx32 param0, s32 param1)
{
    int v0 = MATH_ABS(param1);

    if (v0 < 64) {
        if ((param0 - (FX32_CONST(0.01f))) >= (FX32_CONST(0.30f))) {
            param0 -= (FX32_CONST(0.01f));
        }
    } else {
        if ((param0 + (FX32_CONST(0.20f))) <= (FX32_CONST(1.0f))) {
            param0 += (FX32_CONST(0.20f));
        }
    }

    return param0;
}
