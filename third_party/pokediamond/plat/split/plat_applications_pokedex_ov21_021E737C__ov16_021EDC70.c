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

void ov21_021E7AA0(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1)
{
    PokedexGraphicData *v0 = param1->unk_00;

    SpriteTransfer_ResetCharTransfer(param0->unk_14[0]);
    SpriteTransfer_ResetPlttTransfer(param0->unk_14[1]);

    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_14[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[1], param0->unk_14[1]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_14[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_14[3]);

    SpriteTransfer_ResetCharTransfer(param0->unk_24[0]);
    SpriteTransfer_ResetPlttTransfer(param0->unk_24[1]);

    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param0->unk_24[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[1], param0->unk_24[1]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param0->unk_24[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param0->unk_24[3]);

    Heap_Free(param0->unk_BC);
    Heap_Free(param0->unk_C0);
}

void ov21_021E7B34(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    PokedexGraphicData *v2 = param1->unk_00;
    VecFx32 v3;
    short v4;
    short v5;
    int species = PokedexSort_CurrentSpecies(param2->unk_00);
    int v7 = PokedexSort_DefaultForm(param2->unk_00, species);

    SpriteResourcesHeader_Init(&v0, size_check_icons_NCGR_lz + 7000, size_check_icons_NCLR + 7000, size_check_icons_cell_NCER_lz + 7000, size_check_icons_anim_NANR_lz + 7000, 0xffffffff, 0xffffffff, FALSE, 3, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 31;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    v1.heapID = heapID;
    v1.position.x = 184 << FX32_SHIFT;
    v1.position.y = 64 << FX32_SHIFT;

    param0->unk_00 = SpriteList_Add(&v1);

    if (PokedexSort_TrainerGender(param2->unk_00) == 0) {
        Sprite_SetAnim(param0->unk_00, 3);
    } else {
        Sprite_SetAnim(param0->unk_00, 4);
    }

    v1.position.x = 128 << FX32_SHIFT;
    v1.position.y = (96 + 10) << FX32_SHIFT;

    param0->unk_08 = SpriteList_Add(&v1);

    Sprite_SetAnim(param0->unk_08, 1);
    Sprite_SetExplicitPriority(param0->unk_08, 1);

    v1.position.x = 184 << FX32_SHIFT;
    v1.position.y = (64 + 24) << FX32_SHIFT;

    param0->unk_0C[0] = SpriteList_Add(&v1);
    Sprite_SetAnim(param0->unk_0C[0], 0);

    v1.position.x = 72 << FX32_SHIFT;
    v1.position.y = (64 + 24) << FX32_SHIFT;

    param0->unk_0C[1] = SpriteList_Add(&v1);

    Sprite_SetAnim(param0->unk_0C[1], 0);
    SpriteResourcesHeader_Init(&v0, SpriteResource_GetID(param0->unk_14[0]), SpriteResource_GetID(param0->unk_14[1]), SpriteResource_GetID(param0->unk_14[2]), SpriteResource_GetID(param0->unk_14[3]), 0xffffffff, 0xffffffff, FALSE, 3, v2->spriteResourceCollection[0], v2->spriteResourceCollection[1], v2->spriteResourceCollection[2], v2->spriteResourceCollection[3], NULL, NULL);

    v1.list = v2->spriteList;
    v1.resourceData = &v0;
    v1.priority = 31;
    v1.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    v1.heapID = heapID;
    v1.position.x = 72 << FX32_SHIFT;
    v1.position.y = 64 << FX32_SHIFT;

    param0->unk_04 = SpriteList_Add(&v1);
    Sprite_SetExplicitPaletteWithOffset(param0->unk_04, PokeIconPaletteIndex(species, v7, 0));
}

void ov21_021E7CCC(UnkStruct_ov21_021E7714 *param0)
{
    Sprite_Delete(param0->unk_00);
    Sprite_Delete(param0->unk_04);
    Sprite_Delete(param0->unk_08);
    Sprite_Delete(param0->unk_0C[0]);
    Sprite_Delete(param0->unk_0C[1]);
}

void ov21_021E7CF0(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID)
{
    return;
}

void ov21_021E7CF4(UnkStruct_ov21_021E7714 *param0)
{
    return;
}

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
