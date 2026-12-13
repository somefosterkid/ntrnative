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

UnkStruct_ov21_021E7468 *ov21_021E73E8(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021E7468 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021E7468));
    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021E7468));

    v0->unk_00 = PokedexMain_GetSortData(param1);
    v0->unk_04 = ov21_021D1410(param1, 5);

    return v0;
}

UnkStruct_ov21_021E747C *ov21_021E7424(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021E747C *v0;
    PokedexScreenManager *v1;

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021E747C));

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021E747C));

    v0->unk_00 = PokedexMain_GetGraphicData(param1);

    ov21_021E7EC0(v0, heapID);
    ov21_021E7F40(v0, heapID);
    SoftwareSprite_SetVisible(v0->unk_0C, 0);

    return v0;
}

void ov21_021E7468(UnkStruct_ov21_021E7468 *param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void ov21_021E747C(UnkStruct_ov21_021E747C *param0)
{
    GF_ASSERT(param0);

    ov21_021E7F20(param0);
    ov21_021E7F7C(param0);
    Heap_Free(param0);
}

int ov21_021E749C(void)
{
    return 0;
}

int ov21_021E74A0(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E7468 *v0 = data;
    UnkStruct_ov21_021E74A0 *v1;
    int v2;
    int v3;
    int species;

    v1 = Heap_Alloc(dataMan->heapID, sizeof(UnkStruct_ov21_021E74A0));

    GF_ASSERT(v1);
    memset(v1, 0, sizeof(UnkStruct_ov21_021E74A0));
    dataMan->pageData = v1;

    species = PokedexSort_CurrentSpecies(v0->unk_00);
    v2 = Pokedex_HeightWeightData_Weight(v0->unk_00->HWData, species);

    if (PokedexSort_TrainerGender(v0->unk_00) == 0) {
        v3 = 380;
    } else {
        v3 = 340;
    }

    if (v2 >= v3) {
        v1->unk_00 = v2 - v3;
        v1->unk_04 = 1;
    } else {
        v1->unk_00 = v3 - v2;
        v1->unk_04 = 0;
    }

    return 1;
}

int ov21_021E750C(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E7468 *v0 = data;
    UnkStruct_ov21_021E74A0 *v1 = dataMan->pageData;

    if (dataMan->exit == 1) {
        return 1;
    }

    if (dataMan->unchanged == 1) {
        return 0;
    }

    return 0;
}

int ov21_021E751C(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E7468 *v0 = data;
    UnkStruct_ov21_021E74A0 *v1 = dataMan->pageData;

    Heap_Free(v1);
    dataMan->pageData = NULL;

    return 1;
}

int ov21_021E7530(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E7468 *v0 = data;
    const UnkStruct_ov21_021E74A0 *v1 = dataMan->pageData;
    UnkStruct_ov21_021E747C *v2 = graphics;
    UnkStruct_ov21_021E7714 *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(UnkStruct_ov21_021E7714));
        memset(graphicsMan->pageGraphics, 0, sizeof(UnkStruct_ov21_021E7714));
        v3 = graphicsMan->pageGraphics;
        v3->unk_B8 = 1;
        graphicsMan->state++;
        break;
    case 1:
        ov21_021E7800(v3, v2, v0, v1, graphicsMan->heapID);
        ov21_021E771C(v3, v2, v0, 1);
        graphicsMan->state++;
        break;
    case 2:
        if (ov21_021E77A4(v3, v2, v0, 1)) {
            graphicsMan->state++;
        }
        break;
    case 3:
        v3->unk_34 = ov21_021E83D8(Unk_ov21_021E9DB0, 17, v1->unk_00);
        v3->unk_38 = v1->unk_04;
        return 1;
    }

    return 0;
}

int ov21_021E75D4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E7468 *v0 = data;
    const UnkStruct_ov21_021E74A0 *v1 = dataMan->pageData;
    UnkStruct_ov21_021E747C *v2 = graphics;
    UnkStruct_ov21_021E7714 *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        v3->unk_B8 = 1;

        if (v3->unk_34->unk_04) {
            graphicsMan->state = 1;
        } else {
            graphicsMan->state = 3;
        }
        break;
    case 1:
        ov21_021E7F88(v3, v2, v3->unk_38);
        graphicsMan->state++;
        break;
    case 2:
        if (v3->unk_B8 == 1) {
            graphicsMan->state++;
        }
        break;
    case 3:
        ov21_021E8188(v3, v2, v3->unk_34->unk_08, v3->unk_34->unk_0A, v3->unk_38);
        graphicsMan->state++;
        break;
    case 4:
        if (v3->unk_B8 == 1) {
            graphicsMan->state++;
        }
        break;
    case 5:
        if (v3->unk_34->unk_0C) {
            ov21_021E8258(v3, v3->unk_34->unk_10, v3->unk_38);
            graphicsMan->state++;
        } else {
            graphicsMan->state = 7;
        }
        break;
    case 6:
        if (v3->unk_B8 == 1) {
            graphicsMan->state++;
        }
        break;
    case 7:
        break;
    }

    return 0;
}

int ov21_021E7694(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E7468 *v0 = data;
    const UnkStruct_ov21_021E74A0 *v1 = dataMan->pageData;
    UnkStruct_ov21_021E747C *v2 = graphics;
    UnkStruct_ov21_021E7714 *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        ov21_021E771C(v3, v2, data, 0);
        graphicsMan->state++;
        break;
    case 1:
        if (ov21_021E77A4(v3, v2, data, 0)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        ov21_021E785C(v3, v2);
        graphicsMan->state++;
        break;
    case 3:
        if (v3->unk_B8 == 0) {
            SysTask_Done(v3->unk_3C);
        }

        Heap_Free(graphicsMan->pageGraphics);
        graphicsMan->pageGraphics = NULL;
        graphicsMan->state++;
        break;
    case 4:
        return 1;
    }

    return 0;
}

void ov21_021E7714(UnkStruct_ov21_021E7714 *param0)
{
    return;
}

void ov21_021E7718(UnkStruct_ov21_021E7714 *param0)
{
    return;
}

void ov21_021E771C(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, BOOL param3)
{
    ov21_021E7714(param0);

    if (ov21_021E2A54(param2->unk_04)) {
        if (param3) {
            PokedexGraphics_InitBlendTransition(&param1->unk_00->blendMain, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0, 0);
            ov21_021E8400(param0, -PokedexGraphics_BlendScreen(&param1->unk_00->blendMain), 0);
        } else {
            PokedexGraphics_InitBlendTransition(&param1->unk_00->blendMain, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0, 0);
        }
    }
}

BOOL ov21_021E77A4(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, BOOL param3)
{
    BOOL v0;

    if (ov21_021E2A54(param2->unk_04)) {
        v0 = PokedexGraphics_TakeBlendTransitionStep(&param1->unk_00->blendMain);
    } else {
        v0 = PokedexGraphics_BlendTransitionComplete(&param1->unk_00->blendMain);
    }

    if (v0) {
        if (param3) {
            ov21_021E7718(param0);
        }

        return 1;
    } else {
        ov21_021E8400(param0, -PokedexGraphics_BlendScreen(&param1->unk_00->blendMain), 0);
    }

    return 0;
}

void ov21_021E7800(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, const UnkStruct_ov21_021E74A0 *param3, enum HeapID heapID)
{
    ov21_021E789C(param1, param2, heapID);
    ov21_021E7CF8(param1, heapID);
    ov21_021E7DA8(param1, param2, heapID);
    ov21_021E7904(param0, param1, param2, heapID);
    ov21_021E7B34(param0, param1, param2, heapID);
    ov21_021E7CF0(param0, param1, param2, heapID);

    SoftwareSprite_SetRotation(param1->unk_0C, 0);
    SoftwareSprite_SetVisible(param1->unk_0C, 1);
}

void ov21_021E785C(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1)
{
    ov21_021E7CF4(param0);
    ov21_021E7CCC(param0);
    ov21_021E7AA0(param0, param1);

    Window_FillTilemap(&param1->unk_00->window, 0);
    Bg_ClearTilemap(param1->unk_00->bgConfig, 1);

    SoftwareSprite_SetVisible(param1->unk_0C, 0);
    SoftwareSprite_SetRotation(param1->unk_0C, 0);
}

void ov21_021E789C(UnkStruct_ov21_021E747C *param0, const UnkStruct_ov21_021E7468 *param1, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;

    PokedexGraphics_LoadGraphicNarcCharacterData(param0->unk_00, entry_main_NCGR_lz, param0->unk_00->bgConfig, 3, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(param0->unk_00, weight_check_main_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect(param0->unk_00->bgConfig, 3, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer(param0->unk_00->bgConfig, 3);
}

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

void ov21_021E7F88(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, int param2);

void ov21_021E7FD0(SysTask *param0, void *param1);

void ov21_021E8084(UnkStruct_ov21_021E8084 *param0);

void ov21_021E80D4(SoftwareSprite *param0, Sprite *param1, Sprite *param2, Sprite *param3, Sprite *param4, u16 param5);

void ov21_021E8188(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, u16 param2, u16 param3, int param4);

void ov21_021E81F8(SysTask *param0, void *param1);

void ov21_021E8258(UnkStruct_ov21_021E7714 *param0, s16 param1, int param2);

void ov21_021E82C8(SysTask *param0, void *param1);

const UnkStruct_ov21_021E9DB0 *ov21_021E83D8(const UnkStruct_ov21_021E9DB0 *param0, int param1, int param2);

void ov21_021E8400(UnkStruct_ov21_021E7714 *param0, u8 param1, u16 param2);
