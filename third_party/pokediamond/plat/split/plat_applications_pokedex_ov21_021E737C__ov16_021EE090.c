#include "applications/pokedex/ov21_021E737C.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "palette.h"
#include "pokedex_data_index.h"
#include "pokedex_heightweight.h"
#include "pokemon_icon.h"
#include "software_sprite.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int unk_00;
    BOOL unk_04;
    u16 unk_08;
    u16 unk_0A;
    BOOL unk_0C;
    int unk_10;
} UnkStruct_ov21_021E9DB0;

typedef struct {
    PokedexSortData *unk_00;
    PokedexScreenManager *unk_04;
} UnkStruct_ov21_021E7468;

typedef struct {
    PokedexGraphicData *unk_00;
    SoftwareSpriteChars *unk_04;
    SoftwareSpritePalette *unk_08;
    SoftwareSprite *unk_0C;
    void *unk_10;
    void *unk_14;
    NNSG2dCharacterData *unk_18;
    NNSG2dPaletteData *unk_1C;
} UnkStruct_ov21_021E747C;

typedef struct {
    int unk_00;
    int unk_04;
} UnkStruct_ov21_021E74A0;

typedef struct {
    SoftwareSprite *unk_00;
    Sprite *unk_04;
    Sprite *unk_08;
    Sprite *unk_0C;
    Sprite *unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2C;
    BOOL *unk_30;
} UnkStruct_ov21_021E8084;

typedef struct {
    SoftwareSprite *unk_00;
    Sprite *unk_04;
    Sprite *unk_08;
    Sprite *unk_0C;
    Sprite *unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    BOOL *unk_20;
} UnkStruct_ov21_021E81F8;

typedef struct {
    Sprite *unk_00;
    fx32 unk_04;
    fx32 unk_08;
    s16 unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    BOOL *unk_1C;
} UnkStruct_ov21_021E82C8;

typedef struct {
    Sprite *unk_00;
    Sprite *unk_04;
    Sprite *unk_08;
    Sprite *unk_0C[2];
    SpriteResource *unk_14[4];
    SpriteResource *unk_24[4];
    const UnkStruct_ov21_021E9DB0 *unk_34;
    int unk_38;
    SysTask *unk_3C;
    UnkStruct_ov21_021E8084 unk_40;
    UnkStruct_ov21_021E81F8 unk_74;
    UnkStruct_ov21_021E82C8 unk_98;
    BOOL unk_B8;
    u16 *unk_BC;
    u16 *unk_C0;
} UnkStruct_ov21_021E7714;

UnkStruct_ov21_021E7468 *ov21_021E73E8(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021E747C *ov21_021E7424(enum HeapID heapID, PokedexApp *param1);
void ov21_021E7468(UnkStruct_ov21_021E7468 *param0);
void ov21_021E747C(UnkStruct_ov21_021E747C *param0);
int ov21_021E749C(void);
int ov21_021E74A0(PokedexDataManager *dataMan, void *data);
int ov21_021E750C(PokedexDataManager *dataMan, void *data);
int ov21_021E751C(PokedexDataManager *dataMan, void *data);
int ov21_021E7530(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E75D4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E7694(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021E7714(UnkStruct_ov21_021E7714 *param0);
void ov21_021E7718(UnkStruct_ov21_021E7714 *param0);
void ov21_021E771C(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, BOOL param3);
BOOL ov21_021E77A4(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, BOOL param3);
void ov21_021E7800(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, const UnkStruct_ov21_021E74A0 *param3, enum HeapID heapID);
void ov21_021E785C(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1);
void ov21_021E789C(UnkStruct_ov21_021E747C *param0, const UnkStruct_ov21_021E7468 *param1, enum HeapID heapID);
void ov21_021E7904(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID);
void ov21_021E7AA0(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1);
void ov21_021E7B34(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID);
void ov21_021E7CCC(UnkStruct_ov21_021E7714 *param0);
void ov21_021E7CF0(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID);
void ov21_021E7CF4(UnkStruct_ov21_021E7714 *param0);
void ov21_021E7CF8(UnkStruct_ov21_021E747C *param0, enum HeapID heapID);
void ov21_021E7DA8(UnkStruct_ov21_021E747C *param0, const UnkStruct_ov21_021E7468 *param1, enum HeapID heapID);
void ov21_021E7EC0(UnkStruct_ov21_021E747C *param0, enum HeapID heapID);
void ov21_021E7F20(UnkStruct_ov21_021E747C *param0);
void ov21_021E7F40(UnkStruct_ov21_021E747C *param0, int param1);
void ov21_021E7F7C(UnkStruct_ov21_021E747C *param0);
const UnkStruct_ov21_021E9DB0 *ov21_021E83D8(const UnkStruct_ov21_021E9DB0 *param0, int param1, int param2);
void ov21_021E80D4(SoftwareSprite *param0, Sprite *param1, Sprite *param2, Sprite *param3, Sprite *param4, u16 param5);
void ov21_021E7F88(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, int param2);
void ov21_021E7FD0(SysTask *param0, void *param1);
void ov21_021E8084(UnkStruct_ov21_021E8084 *param0);
void ov21_021E8188(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, u16 param2, u16 param3, int param4);
void ov21_021E81F8(SysTask *param0, void *param1);
void ov21_021E8258(UnkStruct_ov21_021E7714 *param0, s16 param1, int param2);
void ov21_021E82C8(SysTask *param0, void *param1);
void ov21_021E8400(UnkStruct_ov21_021E7714 *param0, u8 param1, u16 param2);

extern const UnkStruct_ov21_021E9DB0 Unk_ov21_021E9DB0[17];

void ov21_021E737C(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E73D4(PokedexScreenManager *param0);

UnkStruct_ov21_021E7468 *ov21_021E73E8(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021E747C *ov21_021E7424(enum HeapID heapID, PokedexApp *param1);

void ov21_021E7468(UnkStruct_ov21_021E7468 *param0);

void ov21_021E747C(UnkStruct_ov21_021E747C *param0);

int ov21_021E749C(void);

int ov21_021E74A0(PokedexDataManager *dataMan, void *data);

int ov21_021E750C(PokedexDataManager *dataMan, void *data);

int ov21_021E751C(PokedexDataManager *dataMan, void *data);

int ov21_021E7530(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E75D4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E7694(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E7714(UnkStruct_ov21_021E7714 *param0);

void ov21_021E7718(UnkStruct_ov21_021E7714 *param0);

void ov21_021E771C(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, BOOL param3);

BOOL ov21_021E77A4(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, BOOL param3);

void ov21_021E7800(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, const UnkStruct_ov21_021E74A0 *param3, enum HeapID heapID);

void ov21_021E785C(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1);

void ov21_021E789C(UnkStruct_ov21_021E747C *param0, const UnkStruct_ov21_021E7468 *param1, enum HeapID heapID);

void ov21_021E7904(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID);

void ov21_021E7AA0(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1);

void ov21_021E7B34(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID);

void ov21_021E7CCC(UnkStruct_ov21_021E7714 *param0);

void ov21_021E7CF0(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID);

void ov21_021E7CF4(UnkStruct_ov21_021E7714 *param0);

void ov21_021E7CF8(UnkStruct_ov21_021E747C *param0, enum HeapID heapID);

void ov21_021E7DA8(UnkStruct_ov21_021E747C *param0, const UnkStruct_ov21_021E7468 *param1, enum HeapID heapID);

void ov21_021E7EC0(UnkStruct_ov21_021E747C *param0, enum HeapID heapID)
{
    SoftwareSpriteCharsTemplate v0;
    SoftwareSpritePaletteTemplate v1;

    param0->unk_10 = PokedexGraphics_GetGraphicNarcCharacterData(param0->unk_00, weight_scale_NCGR_lz, TRUE, &param0->unk_18, heapID);
    param0->unk_14 = PokedexGraphics_GetGraphicNarcPaletteData(param0->unk_00, banner_sinnoh_NCLR, &param0->unk_1C, heapID);

    v0.softSpriteMan = param0->unk_00->unk_164;
    v0.charsData = param0->unk_18;

    param0->unk_04 = SoftwareSprite_LoadChars(&v0);

    v1.softSpriteMan = param0->unk_00->unk_164;
    v1.paletteData = param0->unk_1C;
    v1.paletteSlot = 16;

    param0->unk_08 = SoftwareSprite_LoadPalette(&v1);
}

void ov21_021E7F20(UnkStruct_ov21_021E747C *param0)
{
    SoftwareSprite_FreeChars(param0->unk_04);
    SoftwareSprite_FreePalette(param0->unk_08);
    Heap_Free(param0->unk_10);
    Heap_Free(param0->unk_14);
}

void ov21_021E7F40(UnkStruct_ov21_021E747C *param0, int param1)
{
    SoftwareSpriteTemplate v0;

    v0.softSpriteMan = param0->unk_00->unk_164;
    v0.chars = param0->unk_04;
    v0.palette = param0->unk_08;

    v0.xPos = 128 - (128 / 2);
    v0.yPos = 96 - (16 / 2);
    v0.rotation = 0;
    v0.alpha = 31;
    v0.priority = 0;
    v0.paletteSlot = 0;

    param0->unk_0C = SoftwareSprite_Load(&v0);
}

void ov21_021E7F7C(UnkStruct_ov21_021E747C *param0)
{
    SoftwareSprite_Reset(param0->unk_0C);
}

void ov21_021E7F88(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, int param2)
{
    param0->unk_40.unk_00 = param1->unk_0C;
    param0->unk_40.unk_04 = param0->unk_0C[0];
    param0->unk_40.unk_08 = param0->unk_0C[1];
    param0->unk_40.unk_0C = param0->unk_00;
    param0->unk_40.unk_10 = param0->unk_04;
    param0->unk_40.unk_2C = 0;
    param0->unk_40.unk_30 = &param0->unk_B8;
    param0->unk_B8 = 0;

    if (param2 == 0) {
        param0->unk_40.unk_14 = -1;
    } else {
        param0->unk_40.unk_14 = 1;
    }

    param0->unk_3C = SysTask_Start(ov21_021E7FD0, &param0->unk_40, 0);
}

void ov21_021E7FD0(SysTask *param0, void *param1)
{
    UnkStruct_ov21_021E8084 *v0 = (UnkStruct_ov21_021E8084 *)param1;

    switch (v0->unk_2C) {
    case 0:
        v0->unk_18 = 2;
        v0->unk_2C = 2;
        break;
    case 1:
        ov21_021E8084(v0);
        break;
    case 2:
        v0->unk_24 = (-((3 * 0xffff) / 360)) * v0->unk_14;
        v0->unk_20 = -((1 * 0xffff) / 360) * v0->unk_14;
        v0->unk_28 = 3;
        v0->unk_2C = 1;
        ov21_021E8084(v0);
        break;
    case 3:
        v0->unk_24 = ((3 * 0xffff) / 360) * v0->unk_14;
        v0->unk_20 = ((1 * 0xffff) / 360) * v0->unk_14;
        v0->unk_28 = 4;
        v0->unk_2C = 1;
        ov21_021E8084(v0);
        break;
    case 4:
        v0->unk_24 = ((0 * 0xffff) / 360) * v0->unk_14;
        v0->unk_20 = -((1 * 0xffff) / 360) * v0->unk_14;
        v0->unk_2C = 1;

        v0->unk_18--;

        if (v0->unk_18 > 0) {
            v0->unk_28 = 2;
        } else {
            v0->unk_28 = 5;
        }

        ov21_021E8084(v0);
        break;
    case 5:
        SysTask_Done(param0);
        *v0->unk_30 = 1;
        break;
    }
}

void ov21_021E8084(UnkStruct_ov21_021E8084 *param0)
{
    if (param0->unk_20 < 0) {
        if ((param0->unk_1C + param0->unk_20) >= param0->unk_24) {
            param0->unk_1C += param0->unk_20;
        } else {
            param0->unk_1C = param0->unk_24;
            param0->unk_2C = param0->unk_28;
        }
    } else {
        if ((param0->unk_1C + param0->unk_20) <= param0->unk_24) {
            param0->unk_1C += param0->unk_20;
        } else {
            param0->unk_1C = param0->unk_24;
            param0->unk_2C = param0->unk_28;
        }
    }

    ov21_021E80D4(param0->unk_00, param0->unk_04, param0->unk_08, param0->unk_0C, param0->unk_10, param0->unk_1C);
}

void ov21_021E80D4(SoftwareSprite *param0, Sprite *param1, Sprite *param2, Sprite *param3, Sprite *param4, u16 param5)
{
    fx32 v0, v1;
    VecFx32 v2;

    SoftwareSprite_SetRotation(param0, param5);

    v0 = FX_Mul(FX_CosIdx(param5), 56 << FX32_SHIFT);
    v1 = FX_Mul(FX_SinIdx(param5), 56 << FX32_SHIFT);

    v2.x = (128 << FX32_SHIFT) + v0;
    v2.y = (64 << FX32_SHIFT) + v1;

    Sprite_SetPosition(param3, &v2);
    v2.y += 24 << FX32_SHIFT;
    Sprite_SetPosition(param1, &v2);

    v2.x = (128 << FX32_SHIFT) - v0;
    v2.y = (64 << FX32_SHIFT) - v1;

    Sprite_SetPosition(param4, &v2);
    v2.y += 24 << FX32_SHIFT;
    Sprite_SetPosition(param2, &v2);
}

void ov21_021E8188(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, u16 param2, u16 param3, int param4)
{
    param0->unk_74.unk_00 = param1->unk_0C;
    param0->unk_74.unk_04 = param0->unk_0C[0];
    param0->unk_74.unk_08 = param0->unk_0C[1];
    param0->unk_74.unk_0C = param0->unk_00;
    param0->unk_74.unk_10 = param0->unk_04;
    param0->unk_74.unk_14 = 0;
    param0->unk_74.unk_20 = &param0->unk_B8;
    param0->unk_B8 = 0;

    if (param4 == 0) {
        param0->unk_74.unk_18 = param2;
        param0->unk_74.unk_1C = param3;
    } else {
        param0->unk_74.unk_18 = -param2;
        param0->unk_74.unk_1C = -param3;
    }

    param0->unk_3C = SysTask_Start(ov21_021E81F8, &param0->unk_74, 0);
}

void ov21_021E81F8(SysTask *param0, void *param1)
{
    UnkStruct_ov21_021E81F8 *v0 = (UnkStruct_ov21_021E81F8 *)param1;
    BOOL v1 = 0;

    if (v0->unk_18 < 0) {
        if ((v0->unk_14 + v0->unk_18) >= v0->unk_1C) {
            v0->unk_14 += v0->unk_18;
        } else {
            v0->unk_14 = v0->unk_1C;
            v1 = 1;
        }
    } else {
        if ((v0->unk_14 + v0->unk_18) <= v0->unk_1C) {
            v0->unk_14 += v0->unk_18;
        } else {
            v0->unk_14 = v0->unk_1C;
            v1 = 1;
        }
    }

    ov21_021E80D4(v0->unk_00, v0->unk_04, v0->unk_08, v0->unk_0C, v0->unk_10, v0->unk_14);

    if (v1 == 1) {
        SysTask_Done(param0);
        *v0->unk_20 = 1;
    }
}

void ov21_021E8258(UnkStruct_ov21_021E7714 *param0, s16 param1, int param2)
{
    const VecFx32 *v0;

    if (param2 == 0) {
        param0->unk_98.unk_00 = param0->unk_04;
    } else {
        param0->unk_98.unk_00 = param0->unk_00;
    }

    param0->unk_98.unk_10 = (-param1 / 1) * 2;

    v0 = Sprite_GetPosition(param0->unk_98.unk_00);

    param0->unk_98.unk_04 = v0->x;
    param0->unk_98.unk_08 = v0->y;
    param0->unk_98.unk_14 = 0;
    param0->unk_98.unk_0C = param1;
    param0->unk_98.unk_18 = 0;
    param0->unk_98.unk_1C = &param0->unk_B8;
    param0->unk_B8 = 0;
    param0->unk_3C = SysTask_Start(ov21_021E82C8, &param0->unk_98, 0);
}

void ov21_021E82C8(SysTask *param0, void *param1)
{
    UnkStruct_ov21_021E82C8 *v0 = (UnkStruct_ov21_021E82C8 *)param1;
    int v1;
    VecFx32 v2;

    switch (v0->unk_18) {
    case 0:
        v0->unk_14++;
        v1 = (v0->unk_0C * v0->unk_14) + ((1 * (v0->unk_14 * v0->unk_14)) / 2);

        v2.x = v0->unk_04;
        v2.y = v0->unk_08 + (v1 << FX32_SHIFT);

        Sprite_SetPosition(v0->unk_00, &v2);

        if (v0->unk_14 >= v0->unk_10) {
            v0->unk_14 = 0;
            v0->unk_10 = 1 + (v0->unk_0C / 2);
            v0->unk_18++;
        }
        break;
    case 1:
        if (v0->unk_14 == 0) {
            v2.x = v0->unk_04 + (2 * FX32_ONE);
            v2.y = v0->unk_08;
            Sprite_SetPosition(v0->unk_00, &v2);
        }

        v0->unk_14++;

        if (v0->unk_14 > 1) {
            v0->unk_14 = 0;
            v0->unk_18++;
        }
        break;
    case 2:
        if (v0->unk_14 == 0) {
            v2.x = v0->unk_04 - (2 * FX32_ONE);
            v2.y = v0->unk_08;
            Sprite_SetPosition(v0->unk_00, &v2);
        }

        v0->unk_14++;

        if (v0->unk_14 > 1) {
            v0->unk_10--;

            if (v0->unk_10 > 0) {
                v0->unk_14 = 0;
                v0->unk_18 = 1;
            } else {
                v0->unk_18++;
            }
        }
        break;
    case 3:
        v2.x = v0->unk_04;
        v2.y = v0->unk_08;
        Sprite_SetPosition(v0->unk_00, &v2);
        SysTask_Done(param0);
        *v0->unk_1C = 1;
        break;
    }
}

const UnkStruct_ov21_021E9DB0 *ov21_021E83D8(const UnkStruct_ov21_021E9DB0 *param0, int param1, int param2)
{
    int v0;

    for (v0 = 0; v0 < param1; v0++) {
        if (param0[v0].unk_00 >= param2) {
            return &param0[v0];
        }
    }

    return NULL;
}

void ov21_021E8400(UnkStruct_ov21_021E7714 *param0, u8 param1, u16 param2)
{
    NNSG2dPaletteData *v0 = SpriteResource_GetPaletteFade(param0->unk_14[1]);
    const NNSG2dImagePaletteProxy *v1 = SpriteTransfer_GetPaletteProxy(param0->unk_14[1], NULL);

    BlendPalette(v0->pRawData, param0->unk_BC, 3 * 16, param1, param2);
    VramTransfer_Request(NNS_GFD_DST_2D_OBJ_PLTT_MAIN, NNS_G2dGetImagePaletteLocation(v1, NNS_G2D_VRAM_TYPE_2DMAIN), param0->unk_BC, 3 * 32);

    v0 = SpriteResource_GetPaletteFade(param0->unk_24[1]);
    v1 = SpriteTransfer_GetPaletteProxy(param0->unk_24[1], NULL);

    BlendPalette(v0->pRawData, param0->unk_C0, 5 * 16, param1, param2);
    VramTransfer_Request(NNS_GFD_DST_2D_OBJ_PLTT_MAIN, NNS_G2dGetImagePaletteLocation(v1, NNS_G2D_VRAM_TYPE_2DMAIN), param0->unk_C0, 5 * 32);
}
