#include "applications/pokedex/ov21_021DDD2C.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021DC9BC.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "narc.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "system.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"

typedef struct {
    PokedexScreenManager *unk_00;
    PokedexScreenManager *unk_04;
} UnkStruct_ov21_021DDDA4;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021DDE4C_sub1;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    TouchScreenActions *unk_10;
    TouchScreenHitTable *unk_14;
    UnkStruct_ov21_021DDE4C_sub1 unk_18;
    int unk_20;
    BOOL unk_24;
} UnkStruct_ov21_021DDE4C;

typedef struct {
    Sprite *unk_00;
    SpriteResource *unk_04[4];
    void *unk_14;
    int unk_18;
    int unk_1C;
    NNSG2dPaletteData *unk_20;
    int unk_24;
    int unk_28;
} UnkStruct_ov21_021DDEC8;

UnkStruct_ov21_021DDDA4 *ov21_021DDDA4(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021DDDF0(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021DDE18(enum HeapID heapID, PokedexApp *param1);
void ov21_021DDE1C(UnkStruct_ov21_021DDDA4 *param0);
void ov21_021DDE30(PokedexGraphicData **param0);
void ov21_021DDE44(UnkStruct_ov21_021D4660 *param0);
int ov21_021DDE48(void);
int ov21_021DDE4C(PokedexDataManager *dataMan, void *data);
int ov21_021DDE84(PokedexDataManager *dataMan, void *data);
int ov21_021DDEB4(PokedexDataManager *dataMan, void *data);
int ov21_021DDEC8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021DDF80(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021DDFB4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021DE040(UnkStruct_ov21_021DDEC8 *param0);
void ov21_021DE04C(UnkStruct_ov21_021DDEC8 *param0);
void ov21_021DE058(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, BOOL param3);
BOOL ov21_021DE0C4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, BOOL param3);
void ov21_021DE2EC(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1, enum HeapID heapID);
void ov21_021DE334(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);
void ov21_021DE44C(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021DE484(UnkStruct_ov21_021DDE4C *param0);
void ov21_021DE3D0(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);
void ov21_021DE5A4(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);
void ov21_021DE358(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);
void ov21_021DE630(PokedexGraphicData **param0, const UnkStruct_ov21_021DDE4C *param1, const UnkStruct_ov21_021DDDA4 *param2);
void ov21_021DE100(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021DE128(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2);
void ov21_021DE13C(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021DE1A4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2);
void ov21_021DE224(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1);
void ov21_021DE258(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2);
void ov21_021DE2E0(UnkStruct_ov21_021DDEC8 *param0);
void ov21_021DE49C(UnkStruct_ov21_021DDEC8 *param0, const UnkStruct_ov21_021DDDA4 *param1, const UnkStruct_ov21_021DDE4C *param2);
int ov21_021DE5DC(int param0);
void ov21_021DE4D4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, enum HeapID heapID);

void ov21_021DDD2C(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021DDD8C(PokedexScreenManager *param0);

UnkStruct_ov21_021DDDA4 *ov21_021DDDA4(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021DDDF0(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021DDE18(enum HeapID heapID, PokedexApp *param1);

void ov21_021DDE1C(UnkStruct_ov21_021DDDA4 *param0);

void ov21_021DDE30(PokedexGraphicData **param0);

void ov21_021DDE44(UnkStruct_ov21_021D4660 *param0);

int ov21_021DDE48(void);

int ov21_021DDE4C(PokedexDataManager *dataMan, void *data);

int ov21_021DDE84(PokedexDataManager *dataMan, void *data);

int ov21_021DDEB4(PokedexDataManager *dataMan, void *data);

int ov21_021DDEC8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021DDF80(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021DDFB4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021DE040(UnkStruct_ov21_021DDEC8 *param0);

void ov21_021DE04C(UnkStruct_ov21_021DDEC8 *param0);

void ov21_021DE058(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, BOOL param3);

BOOL ov21_021DE0C4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, BOOL param3);

void ov21_021DE100(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, enum HeapID heapID)
{
    ov21_021DE13C(param1, heapID);
    ov21_021DE1A4(param0, param1, heapID);
    ov21_021DE258(param0, param1, heapID);
}

void ov21_021DE128(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2)
{
    ov21_021DE2E0(param0);
    ov21_021DE224(param0, param1);
}

void ov21_021DE13C(PokedexGraphicData **param0, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;

    PokedexGraphics_LoadGraphicNarcCharacterData(*param0, entry_sub_NCGR_lz, (*param0)->bgConfig, 6, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, area_sub_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 6, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer((*param0)->bgConfig, 6);
}

void ov21_021DE1A4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2)
{
    PokedexGraphicData *v0 = *param1;
    NARC *v1 = PokedexGraphics_GetNARC(*param1);

    param0->unk_04[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, time_day_icons_NCGR_lz, TRUE, time_day_icons_NCGR_lz + 6000, NNS_G2D_VRAM_TYPE_2DSUB, param2);

    SpriteTransfer_RequestCharAtEnd(param0->unk_04[0]);
    SpriteResource_ReleaseData(param0->unk_04[0]);

    param0->unk_04[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, time_day_icons_cell_NCER_lz, TRUE, time_day_icons_cell_NCER_lz + 6000, 2, param2);
    param0->unk_04[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, time_day_icons_anim_NANR_lz, TRUE, time_day_icons_anim_NANR_lz + 6000, 3, param2);
}

void ov21_021DE224(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1)
{
    PokedexGraphicData *v0 = *param1;

    SpriteTransfer_ResetCharTransfer(param0->unk_04[0]);

    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_04[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_04[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_04[3]);
}

void ov21_021DE258(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = *param1;

    SpriteResourcesHeader_Init(&v0, time_day_icons_NCGR_lz + 6000, info_NCLR + 2100, time_day_icons_cell_NCER_lz + 6000, time_day_icons_anim_NANR_lz + 6000, 0xffffffff, 0xffffffff, FALSE, 1, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 31;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DSUB;
    v1.heapID = param2;
    v1.position.x = 0;
    v1.position.y = 0;
    v1.position.y += (192 << FX32_SHIFT);

    param0->unk_00 = SpriteList_Add(&v1);

    Sprite_SetAnim(param0->unk_00, 0);
}

void ov21_021DE2E0(UnkStruct_ov21_021DDEC8 *param0)
{
    Sprite_Delete(param0->unk_00);
}

void ov21_021DE2EC(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1, enum HeapID heapID)
{
    param0->unk_14 = Heap_Alloc(heapID, sizeof(TouchScreenHitTable) * 1);
    param0->unk_14[0].circle.code = TOUCHSCREEN_USE_CIRCLE;
    param0->unk_14[0].circle.x = param0->unk_00;
    param0->unk_14[0].circle.y = param0->unk_04;
    param0->unk_14[0].circle.r = 32;
    param0->unk_18.unk_00 = param1;
    param0->unk_18.unk_04 = param0;
    param0->unk_10 = TouchScreenActions_RegisterHandler(param0->unk_14, 1, ov21_021DE44C, &param0->unk_18, heapID);
}

void ov21_021DE334(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1)
{
    TouchScreenActions_HandleAction(param0->unk_10);
    ov21_021DE3D0(param0, param1);

    param0->unk_14[0].circle.x = param0->unk_00;
    param0->unk_14[0].circle.y = param0->unk_04;
}

void ov21_021DE358(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);

void ov21_021DE3D0(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);

void ov21_021DE44C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021DE484(UnkStruct_ov21_021DDE4C *param0);

void ov21_021DE49C(UnkStruct_ov21_021DDEC8 *param0, const UnkStruct_ov21_021DDDA4 *param1, const UnkStruct_ov21_021DDE4C *param2);

void ov21_021DE4D4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, enum HeapID heapID);

void ov21_021DE5A4(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);

int ov21_021DE5DC(int param0);

void ov21_021DE630(PokedexGraphicData **param0, const UnkStruct_ov21_021DDE4C *param1, const UnkStruct_ov21_021DDDA4 *param2);
