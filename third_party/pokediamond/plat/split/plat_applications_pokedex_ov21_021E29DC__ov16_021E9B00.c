#include "applications/pokedex/ov21_021E29DC.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/infomain.h"
#include "applications/pokedex/infomain_foreign.h"
#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021DC9BC.h"
#include "applications/pokedex/ov21_021E3FFC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_panel.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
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

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    PokedexSortData *unk_04;
    int unk_08;
    UnkStruct_ov21_021D5B68 *unk_0C;
    InfoMainState *unk_10;
    PokedexScreenManager *unk_14;
    PokedexScreenManager *unk_18;
    PokedexScreenManager *unk_1C;
    PokedexScreenManager *unk_20;
    PokedexScreenManager *unk_24;
    BOOL unk_28;
    BOOL unk_2C;
    BOOL unk_30;
} UnkStruct_ov21_021E2BA8;

typedef struct {
    int unk_00;
    PokedexTextData *unk_04[5];
    SpriteResource *unk_18[4];
} UnkStruct_ov21_021E326C;

typedef struct {
    int *unk_00;
    UnkStruct_ov21_021E2BA8 *unk_04;
    PokedexSortData *unk_08;
    int unk_0C[6];
    BOOL unk_24;
    int unk_28;
    BOOL unk_2C;
    BOOL unk_30;
} UnkStruct_ov21_021E342C;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E37CC;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E37CC unk_08;
    int unk_10;
    PokedexPanelData *unk_14;
    PokedexCursorData *unk_18;
} UnkStruct_ov21_021E37B4;

typedef struct {
    Sprite *unk_00[6];
    SpriteResource *unk_18[4];
} UnkStruct_ov21_021E3900;

UnkStruct_ov21_021E2BA8 *ov21_021E2A5C(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E2AE0(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E2B08(enum HeapID heapID, PokedexApp *param1);
void ov21_021E2BA8(UnkStruct_ov21_021E2BA8 *param0);
void ov21_021E2BBC(PokedexGraphicData **param0);
void ov21_021E2BD0(UnkStruct_ov21_021D4660 *param0);
int ov21_021E2C20(void);
int ov21_021E2C24(PokedexDataManager *dataMan, void *data);
int ov21_021E2C2C(PokedexDataManager *dataMan, void *data);
int ov21_021E2C5C(PokedexDataManager *dataMan, void *data);
int ov21_021E2C64(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E2D10(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E2D38(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021E3320(UnkStruct_ov21_021E2BA8 *param0);
BOOL ov21_021E2EC0(int param0);
BOOL ov21_021E2EC4(UnkStruct_ov21_021E2BA8 *param0, int param1, int param2);
void ov21_021E2E10(UnkStruct_ov21_021E2BA8 *param0);
void ov21_021E2E00(UnkStruct_ov21_021E2BA8 *param0);
void ov21_021E3080(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, const UnkStruct_ov21_021E2BA8 *param2, enum HeapID heapID);
void ov21_021E30BC(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);
void ov21_021E30E4(PokedexGraphicData **param0, const UnkStruct_ov21_021E2BA8 *param1, enum HeapID heapID);
void ov21_021E3178(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
void ov21_021E3224(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);
void ov21_021E3268(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
void ov21_021E326C(UnkStruct_ov21_021E326C *param0);
void ov21_021E331C(UnkStruct_ov21_021E326C *param0, int param1);
void ov21_021E3270(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
void ov21_021E3304(UnkStruct_ov21_021E326C *param0);
void ov21_021E3FC0(UnkStruct_ov21_021E326C *param0, int param1, int param2);
void ov21_021E3BE0(UnkStruct_ov21_021E326C *param0);
void ov21_021E3BFC(UnkStruct_ov21_021E326C *param0);
UnkStruct_ov21_021E342C *ov21_021E33C4(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E3400(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E3428(enum HeapID heapID, PokedexApp *param1);
void ov21_021E342C(UnkStruct_ov21_021E342C *param0);
void ov21_021E3440(PokedexGraphicData **param0);
void ov21_021E3454(UnkStruct_ov21_021D4660 *param0);
int ov21_021E3458(void);
int ov21_021E345C(PokedexDataManager *dataMan, void *data);
int ov21_021E34AC(PokedexDataManager *dataMan, void *data);
int ov21_021E3520(PokedexDataManager *dataMan, void *data);
int ov21_021E3540(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E35D0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E3604(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL ov21_021E3C18(UnkStruct_ov21_021E342C *param0, int param1, int param2);
void ov21_021E3688(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
void ov21_021E3724(UnkStruct_ov21_021E342C *param0);
void ov21_021E3734(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E37B4(UnkStruct_ov21_021E37B4 *param0);
void ov21_021E37CC(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021E3C6C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
void ov21_021E3D48(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E3E74(UnkStruct_ov21_021E37B4 *param0);
void ov21_021E3E8C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E3EEC(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E3F2C(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);
void ov21_021E3F48(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);
void ov21_021E3F88(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1);
BOOL ov21_021E3F98(PokedexGraphicData **param0, BOOL param1);
void ov21_021E3C2C(UnkStruct_ov21_021E342C *param0);
void ov21_021E3C34(UnkStruct_ov21_021E342C *param0);
void ov21_021E3C64(UnkStruct_ov21_021E342C *param0);
void ov21_021E3900(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E342C *param2, enum HeapID heapID);
void ov21_021E393C(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);
void ov21_021E3960(PokedexGraphicData **param0, const UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
void ov21_021E39FC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E3AAC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);
void ov21_021E3AF0(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E3BC0(UnkStruct_ov21_021E3900 *param0);
void ov21_021E3FE4(UnkStruct_ov21_021E3900 *param0, const UnkStruct_ov21_021E342C *param1);
void ov21_021E3BD8(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E3BDC(UnkStruct_ov21_021E3900 *param0);

void ov21_021E29DC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E2A3C(PokedexScreenManager *param0);

BOOL ov21_021E2A54(const PokedexScreenManager *param0);

UnkStruct_ov21_021E2BA8 *ov21_021E2A5C(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E2AE0(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E2B08(enum HeapID heapID, PokedexApp *param1);

void ov21_021E2BA8(UnkStruct_ov21_021E2BA8 *param0);

void ov21_021E2BBC(PokedexGraphicData **param0);

void ov21_021E2BD0(UnkStruct_ov21_021D4660 *param0);

int ov21_021E2C20(void);

int ov21_021E2C24(PokedexDataManager *dataMan, void *data);

int ov21_021E2C2C(PokedexDataManager *dataMan, void *data);

int ov21_021E2C5C(PokedexDataManager *dataMan, void *data);

int ov21_021E2C64(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E2D10(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E2D38(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E2E00(UnkStruct_ov21_021E2BA8 *param0);

void ov21_021E2E10(UnkStruct_ov21_021E2BA8 *param0);

BOOL ov21_021E2EC0(int param0);

BOOL ov21_021E2EC4(UnkStruct_ov21_021E2BA8 *param0, int param1, int param2);

void ov21_021E3080(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, const UnkStruct_ov21_021E2BA8 *param2, enum HeapID heapID);

void ov21_021E30BC(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);

void ov21_021E30E4(PokedexGraphicData **param0, const UnkStruct_ov21_021E2BA8 *param1, enum HeapID heapID);

void ov21_021E3178(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);

void ov21_021E3224(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);

void ov21_021E3268(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);

void ov21_021E326C(UnkStruct_ov21_021E326C *param0);

void ov21_021E3270(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);

void ov21_021E3304(UnkStruct_ov21_021E326C *param0);

void ov21_021E331C(UnkStruct_ov21_021E326C *param0, int param1);

void ov21_021E3320(UnkStruct_ov21_021E2BA8 *param0);

void ov21_021E332C(PokedexScreenManager *screenMan, PokedexApp *param1, enum HeapID heapID);

void ov21_021E338C(PokedexScreenManager *screenMan);

BOOL ov21_021E33A4(const PokedexScreenManager *screenMan);

BOOL ov21_021E33AC(const PokedexScreenManager *screenMan);

void ov21_021E33B4(PokedexScreenManager *screenMan, BOOL param1);

BOOL ov21_021E33BC(const PokedexScreenManager *screenMan);

UnkStruct_ov21_021E342C *ov21_021E33C4(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E3400(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E3428(enum HeapID heapID, PokedexApp *param1);

void ov21_021E342C(UnkStruct_ov21_021E342C *param0);

void ov21_021E3440(PokedexGraphicData **param0);

void ov21_021E3454(UnkStruct_ov21_021D4660 *param0);

int ov21_021E3458(void);

int ov21_021E345C(PokedexDataManager *dataMan, void *data);

int ov21_021E34AC(PokedexDataManager *dataMan, void *data);

int ov21_021E3520(PokedexDataManager *dataMan, void *data);

int ov21_021E3540(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E35D0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E3604(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E3688(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);

void ov21_021E3724(UnkStruct_ov21_021E342C *param0);

void ov21_021E3734(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E37B4(UnkStruct_ov21_021E37B4 *param0);

void ov21_021E37CC(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021E3900(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E342C *param2, enum HeapID heapID)
{
    ov21_021E3960(param1, param2, heapID);
    ov21_021E39FC(param0, param1, heapID);
    ov21_021E3AF0(param0, param1, heapID);
    ov21_021E3BD8(param0, param1, heapID);
    ov21_021E3FE4(param0, param2);
}

void ov21_021E393C(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1)
{
    ov21_021E3BDC(param0);
    ov21_021E3BC0(param0);
    ov21_021E3AAC(param0, param1);
    Bg_ClearTilemap((*param1)->bgConfig, 5);
}

void ov21_021E3960(PokedexGraphicData **param0, const UnkStruct_ov21_021E342C *param1, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;

    if (param1->unk_04->unk_30) {
        PokedexGraphics_LoadGraphicNarcPaletteData(*param0, banner_sinnoh_NCLR, 4, 0, 0, heapID);

        if (PokedexSort_IsNationalDex(param1->unk_08) == 1) {
            PokedexGraphics_LoadGraphicNarcPaletteData(*param0, banner_national_NCLR, 4, 0, 32, heapID);
        }
    }

    PokedexGraphics_LoadGraphicNarcCharacterData(*param0, entry_sub_NCGR_lz, (*param0)->bgConfig, 5, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, page_panel_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 5, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer((*param0)->bgConfig, 5);
}

void ov21_021E39FC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2)
{
    PokedexGraphicData *v0 = *param1;
    NARC *v1 = PokedexGraphics_GetNARC(*param1);

    param0->unk_18[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, page_buttons_NCGR_lz, TRUE, page_buttons_NCGR_lz + 2100, NNS_G2D_VRAM_TYPE_2DSUB, param2);

    SpriteTransfer_RequestCharAtEnd(param0->unk_18[0]);
    SpriteResource_ReleaseData(param0->unk_18[0]);

    param0->unk_18[1] = SpriteResourceCollection_AddPaletteFrom(v0->spriteResourceCollection[1], v1, info_NCLR, FALSE, info_NCLR + 2100, NNS_G2D_VRAM_TYPE_2DSUB, 6, param2);

    SpriteTransfer_RequestPlttFreeSpace(param0->unk_18[1]);
    SpriteResource_ReleaseData(param0->unk_18[1]);

    param0->unk_18[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, page_buttons_cell_NCER_lz, TRUE, page_buttons_cell_NCER_lz + 2100, 2, param2);
    param0->unk_18[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, page_buttons_anim_NANR_lz, TRUE, page_buttons_anim_NANR_lz + 2100, 3, param2);
}

void ov21_021E3AAC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1)
{
    PokedexGraphicData *v0 = *param1;

    SpriteTransfer_ResetCharTransfer(param0->unk_18[0]);
    SpriteTransfer_ResetPlttTransfer(param0->unk_18[1]);

    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_18[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[1], param0->unk_18[1]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_18[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_18[3]);
}

void ov21_021E3AF0(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = *param1;
    int v3;

    SpriteResourcesHeader_Init(&v0, page_buttons_NCGR_lz + 2100, info_NCLR + 2100, page_buttons_cell_NCER_lz + 2100, page_buttons_anim_NANR_lz + 2100, 0xffffffff, 0xffffffff, FALSE, 0, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 32;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = param2;
    v1.position.y = (24 * FX32_ONE) + (192 << FX32_SHIFT);

    for (v3 = 0; v3 < 6; v3++) {
        switch (v3) {
        case 5:
            v1.position.x = 228 * FX32_ONE;
            break;
        case 0:
            v1.position.x = 28 * FX32_ONE;
            break;
        case 1:
            v1.position.x = 68 * FX32_ONE;
            break;
        case 2:
            v1.position.x = 108 * FX32_ONE;
            break;
        case 3:
            v1.position.x = 148 * FX32_ONE;
            break;
        case 4:
            v1.position.x = 188 * FX32_ONE;
            break;
        }

        param0->unk_00[v3] = SpriteList_Add(&v1);
        Sprite_SetAnim(param0->unk_00[v3], v3);
    }
}

void ov21_021E3BC0(UnkStruct_ov21_021E3900 *param0)
{
    int v0;

    for (v0 = 0; v0 < 6; v0++) {
        Sprite_Delete(param0->unk_00[v0]);
    }
}

void ov21_021E3BD8(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2)
{
    return;
}

void ov21_021E3BDC(UnkStruct_ov21_021E3900 *param0)
{
    return;
}

void ov21_021E3BE0(UnkStruct_ov21_021E326C *param0)
{
    int v0;

    for (v0 = 0; v0 < 5; v0++) {
        sub_02012AF0(param0->unk_04[v0]->fontOAM, GX_OAM_MODE_XLU);
    }
}

void ov21_021E3BFC(UnkStruct_ov21_021E326C *param0)
{
    int v0;

    for (v0 = 0; v0 < 5; v0++) {
        sub_02012AF0(param0->unk_04[v0]->fontOAM, GX_OAM_MODE_NORMAL);
    }
}

BOOL ov21_021E3C18(UnkStruct_ov21_021E342C *param0, int param1, int param2)
{
    UnkStruct_ov21_021E2BA8 *v0 = param0->unk_04;
    BOOL v1 = ov21_021E2EC4(v0, param1, param2);

    if (v1 == 1) {
        param0->unk_28 = 0;
    }

    return v1;
}

void ov21_021E3C2C(UnkStruct_ov21_021E342C *param0)
{
    UnkStruct_ov21_021E2BA8 *v0 = param0->unk_04;
    ov21_021E3C34(param0);
}

void ov21_021E3C34(UnkStruct_ov21_021E342C *param0)
{
    UnkStruct_ov21_021E2BA8 *v0 = param0->unk_04;
    int v1;
    int v2;

    ov21_021E3C64(param0);

    if (gSystem.pressedKeys & PAD_BUTTON_B) {
        ov21_021E2E00(v0);
        param0->unk_2C = 1;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return;
    }
}

void ov21_021E3C64(UnkStruct_ov21_021E342C *param0)
{
    param0->unk_2C = 0;
}

void ov21_021E3C6C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID)
{
    int v0;

    param0->unk_18 = Heap_Alloc(heapID, sizeof(PokedexCursorData) * 6);

    PokedexPanel_InitCursorData(&param0->unk_18[0], 28, 24, 24, 16, 0, 0, 0);
    PokedexPanel_InitCursorData(&param0->unk_18[1], 68, 24, 24, 16, 0, 0, 1);
    PokedexPanel_InitCursorData(&param0->unk_18[2], 108, 24, 24, 16, 0, 0, 2);
    PokedexPanel_InitCursorData(&param0->unk_18[3], 148, 24, 24, 16, 0, 0, 3);

    if (PokedexSort_CanDetectForms(param1->unk_08) == 1) {
        v0 = 0;
    } else {
        v0 = 2;
    }

    PokedexPanel_InitCursorData(&param0->unk_18[4], 188, 24, 24, 16, v0, v0, 4);
    PokedexPanel_InitCursorData(&param0->unk_18[5], 228, 24, 24, 16, 0, 0, 5);

    param0->unk_14 = PokedexPanel_Alloc(heapID);
    PokedexPanel_New(param0->unk_14, param0->unk_18, 6, 1);
}

void ov21_021E3D48(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1)
{
    UnkStruct_ov21_021E2BA8 *v0 = param1->unk_04;

    if (param1->unk_2C) {
        return;
    }

    if (gSystem.pressedKeys & PAD_KEY_RIGHT) {
        PokedexPanel_Move(param0->unk_14, 0, 1);
    }

    if (gSystem.pressedKeys & PAD_KEY_LEFT) {
        PokedexPanel_Move(param0->unk_14, 0, -1);
    }

    if (gSystem.pressedKeys & PAD_BUTTON_A) {
        switch (PokedexPanel_GetCurrentButton(param0->unk_14)) {
        case 0:
            if (v0->unk_08 != 0) {
                ov21_021E3C18(param1, 0, v0->unk_08);
                param1->unk_0C[0] = 2;
                Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            }
            break;
        case 1:
            if (v0->unk_08 != 1) {
                ov21_021E3C18(param1, 1, v0->unk_08);
                param1->unk_0C[1] = 2;
                Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            }
            break;
        case 2:
            if (v0->unk_08 != 2) {
                ov21_021E3C18(param1, 2, v0->unk_08);
                param1->unk_0C[2] = 2;
                Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
            }
            break;
        case 3:
            if (v0->unk_08 != 3) {
                if (ov21_021E3C18(param1, 3, v0->unk_08)) {
                    param1->unk_0C[3] = 2;
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                } else {
                    if (v0->unk_08 != 2) {
                        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                    }
                }
            }
            break;
        case 4:
            if (v0->unk_08 != 4) {
                if (ov21_021E3C18(param1, 4, v0->unk_08)) {
                    param1->unk_0C[4] = 2;
                    Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
                } else {
                    if (v0->unk_08 != 2) {
                        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                    }
                }
            }
            break;
        case 5:
            ov21_021E2E00(v0);
            param1->unk_2C = 1;
            param1->unk_0C[5] = 2;
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            break;
        }
    }
}

void ov21_021E3E74(UnkStruct_ov21_021E37B4 *param0)
{
    Heap_Free(param0->unk_18);
    PokedexPanel_Free(param0->unk_14);
    param0->unk_14 = NULL;
    param0->unk_18 = NULL;
}

void ov21_021E3E8C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1)
{
    UnkStruct_ov21_021E2BA8 *v0 = param1->unk_04;

    param1->unk_30 = 0;

    switch (v0->unk_08) {
    case 0:
        PokedexPanel_Move(param0->unk_14, 4, 0);
        break;
    case 1:
        PokedexPanel_Move(param0->unk_14, 4, 1);
        break;
    case 2:
        PokedexPanel_Move(param0->unk_14, 4, 2);
        break;
    case 3:
        PokedexPanel_Move(param0->unk_14, 4, 3);
        break;
    case 4:
        PokedexPanel_Move(param0->unk_14, 4, 4);
        break;
    default:
        break;
    }
}

void ov21_021E3EEC(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E3F2C(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);

void ov21_021E3F48(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);

void ov21_021E3F88(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1);

BOOL ov21_021E3F98(PokedexGraphicData **param0, BOOL param1);

void ov21_021E3FC0(UnkStruct_ov21_021E326C *param0, int param1, int param2);

void ov21_021E3FE4(UnkStruct_ov21_021E3900 *param0, const UnkStruct_ov21_021E342C *param1);
