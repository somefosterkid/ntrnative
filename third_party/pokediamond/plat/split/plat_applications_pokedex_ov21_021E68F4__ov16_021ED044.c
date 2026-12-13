#include "applications/pokedex/ov21_021E68F4.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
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
    int unk_04;
    PokedexSortData *unk_08;
    PokedexScreenManager *unk_0C;
} UnkStruct_ov21_021E6A20;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E6E04;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E6E04 unk_08;
    int unk_10[2];
} UnkStruct_ov21_021E6DAC;

typedef struct {
    Sprite *unk_00[2];
    PokedexTextData *unk_08[2];
    SpriteResource *unk_10[4];
    Sprite *unk_20[4];
    int unk_30[2];
    void *unk_38[2];
} UnkStruct_ov21_021E6C60;

UnkStruct_ov21_021E6A20 *ov21_021E696C(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E69B0(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E69D8(enum HeapID heapID, PokedexApp *param1);
void ov21_021E6A20(UnkStruct_ov21_021E6A20 *param0);
void ov21_021E6A34(PokedexGraphicData **param0);
void ov21_021E6A48(UnkStruct_ov21_021D4660 *param0);
int ov21_021E6A68(void);
int ov21_021E6A6C(PokedexDataManager *dataMan, void *data);
int ov21_021E6AB8(PokedexDataManager *dataMan, void *data);
int ov21_021E6B0C(PokedexDataManager *dataMan, void *data);
int ov21_021E6B20(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E6BA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E6BD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021E6C60(UnkStruct_ov21_021E6C60 *param0);
void ov21_021E6C88(UnkStruct_ov21_021E6C60 *param0);
void ov21_021E6CB0(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);
BOOL ov21_021E6D1C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);
void ov21_021E6D58(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1, enum HeapID heapID);
void ov21_021E6DAC(UnkStruct_ov21_021E6DAC *param0);
void ov21_021E6DBC(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1);
void ov21_021E6DEC(UnkStruct_ov21_021E6DAC *param0);
void ov21_021E6E04(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021E727C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);
void ov21_021E728C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6DAC *param2, int param3);
void ov21_021E72E8(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1);
void ov21_021E732C(PokedexGraphicData **param0, const UnkStruct_ov21_021E6A20 *param1);
void ov21_021E7368(PokedexGraphicData **param0, int param1, int param2, int param3, int param4);
void ov21_021E6E64(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E6E94(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E6EF0(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021E6F58(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E6FD8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1);
void ov21_021E700C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E70BC(UnkStruct_ov21_021E6C60 *param0);
void ov21_021E70D4(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E71B8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1);

void ov21_021E68F4(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E6954(PokedexScreenManager *param0);

UnkStruct_ov21_021E6A20 *ov21_021E696C(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E69B0(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E69D8(enum HeapID heapID, PokedexApp *param1);

void ov21_021E6A20(UnkStruct_ov21_021E6A20 *param0);

void ov21_021E6A34(PokedexGraphicData **param0);

void ov21_021E6A48(UnkStruct_ov21_021D4660 *param0);

int ov21_021E6A68(void);

int ov21_021E6A6C(PokedexDataManager *dataMan, void *data);

int ov21_021E6AB8(PokedexDataManager *dataMan, void *data);

int ov21_021E6B0C(PokedexDataManager *dataMan, void *data);

int ov21_021E6B20(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E6BA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E6BD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E6C60(UnkStruct_ov21_021E6C60 *param0);

void ov21_021E6C88(UnkStruct_ov21_021E6C60 *param0);

void ov21_021E6CB0(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);

BOOL ov21_021E6D1C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);

void ov21_021E6D58(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1, enum HeapID heapID);

void ov21_021E6DAC(UnkStruct_ov21_021E6DAC *param0);

void ov21_021E6DBC(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1);

void ov21_021E6DEC(UnkStruct_ov21_021E6DAC *param0);

void ov21_021E6E04(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021E6E64(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID)
{
    ov21_021E6EF0(param1, heapID);
    ov21_021E6F58(param0, param1, heapID);
    ov21_021E700C(param0, param1, heapID);
    ov21_021E70D4(param0, param1, heapID);
}

void ov21_021E6E94(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID)
{
    int v0;

    PokedexGraphics_LoadGraphicNarcPaletteData(*param1, background_sub_2_NCLR, 4, 4 * 32, 32, heapID);
    PokedexGraphics_LoadGraphicNarcPaletteData(*param1, background_sub_2_NCLR, 4, 5 * 32, 32, heapID);
    ov21_021E70BC(param0);
    ov21_021E71B8(param0, param1);
    ov21_021E6FD8(param0, param1);

    for (v0 = 0; v0 < 2; v0++) {
        if (param0->unk_38[v0]) {
            Heap_Free(param0->unk_38[v0]);
        }
    }
}

void ov21_021E6EF0(PokedexGraphicData **param0, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;

    PokedexGraphics_LoadGraphicNarcCharacterData(*param0, entry_sub_NCGR_lz, (*param0)->bgConfig, 6, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, size_sub_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 6, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer((*param0)->bgConfig, 6);
}

void ov21_021E6F58(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2)
{
    PokedexGraphicData *v0 = *param1;
    NARC *v1 = PokedexGraphics_GetNARC(*param1);

    param0->unk_10[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, size_buttons_pressed_NCGR_lz, TRUE, size_buttons_pressed_NCGR_lz + 9000, NNS_G2D_VRAM_TYPE_2DSUB, param2);

    SpriteTransfer_RequestCharAtEnd(param0->unk_10[0]);
    SpriteResource_ReleaseData(param0->unk_10[0]);

    param0->unk_10[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, size_buttons_pressed_cell_NCER_lz, TRUE, size_buttons_pressed_cell_NCER_lz + 9000, 2, param2);
    param0->unk_10[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, size_buttons_pressed_anim_NANR_lz, TRUE, size_buttons_pressed_anim_NANR_lz + 9000, 3, param2);
}

void ov21_021E6FD8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1)
{
    PokedexGraphicData *v0 = *param1;

    SpriteTransfer_ResetCharTransfer(param0->unk_10[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_10[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_10[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_10[3]);
}

void ov21_021E700C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = *param1;
    int v3;

    SpriteResourcesHeader_Init(&v0, size_buttons_pressed_NCGR_lz + 9000, info_NCLR + 2100, size_buttons_pressed_cell_NCER_lz + 9000, size_buttons_pressed_anim_NANR_lz + 9000, 0xffffffff, 0xffffffff, FALSE, 2, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 31;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = param2;

    v1.position.x = 68 << FX32_SHIFT;
    v1.position.y = 120 << FX32_SHIFT;
    v1.position.y += (192 << FX32_SHIFT);

    param0->unk_00[0] = SpriteList_Add(&v1);

    Sprite_SetAnim(param0->unk_00[0], 1);

    v1.position.x = 188 << FX32_SHIFT;
    v1.position.y = 120 << FX32_SHIFT;
    v1.position.y += (192 << FX32_SHIFT);

    param0->unk_00[1] = SpriteList_Add(&v1);

    Sprite_SetAnim(param0->unk_00[1], 1);
}

void ov21_021E70BC(UnkStruct_ov21_021E6C60 *param0)
{
    int v0;

    for (v0 = 0; v0 < 2; v0++) {
        Sprite_Delete(param0->unk_00[v0]);
    }
}

void ov21_021E70D4(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E71B8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1);

void ov21_021E71D0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);

void ov21_021E727C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);

void ov21_021E728C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6DAC *param2, int param3);

void ov21_021E72E8(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1);

void ov21_021E732C(PokedexGraphicData **param0, const UnkStruct_ov21_021E6A20 *param1);

void ov21_021E7368(PokedexGraphicData **param0, int param1, int param2, int param3, int param4);
