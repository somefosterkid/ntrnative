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

void ov21_021E7904(UnkStruct_ov21_021E7714 *param0, UnkStruct_ov21_021E747C *param1, const UnkStruct_ov21_021E7468 *param2, enum HeapID heapID)
{
    PokedexGraphicData *v0 = param1->unk_00;
    int v1, v2, v3, v4;
    int species = PokedexSort_CurrentSpecies(param2->unk_00);
    BOOL v6;
    NARC *v7 = PokedexGraphics_GetNARC(param1->unk_00);
    int v8;

    // D/P loads the icon resources by narc id (D/P poke_icon narc 19 == Pt NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON)
    v8 = PokedexSort_DefaultForm(param2->unk_00, species);
    v1 = PokeIconSpriteIndex(species, 0, v8);
    v2 = PokeIconPalettesFileIndex();
    v3 = PokeIconCellsFileIndex();
    v4 = PokeIconAnimationFileIndex();

    param0->unk_14[0] = SpriteResourceCollection_AddTiles(v0->spriteResourceCollection[0], NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, v1, FALSE, 8000, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    SpriteTransfer_RequestCharAtEndWithHardwareMappingType(param0->unk_14[0]);
    SpriteResource_ReleaseData(param0->unk_14[0]);

    param0->unk_14[1] = SpriteResourceCollection_AddPalette(v0->spriteResourceCollection[1], NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, v2, FALSE, 8000, NNS_G2D_VRAM_TYPE_2DMAIN, 3, heapID);
    v6 = SpriteTransfer_RequestPlttFreeSpace(param0->unk_14[1]);
    GF_ASSERT(v6);

    {
        param0->unk_BC = Heap_Alloc(heapID, 32 * 3);
    }

    param0->unk_14[2] = SpriteResourceCollection_Add(v0->spriteResourceCollection[2], NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, v3, FALSE, 8000, 2, heapID);
    param0->unk_14[3] = SpriteResourceCollection_Add(v0->spriteResourceCollection[3], NARC_INDEX_POKETOOL__ICONGRA__PL_POKE_ICON, v4, FALSE, 8000, 3, heapID);
    param0->unk_24[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v7, size_check_icons_NCGR_lz, TRUE, size_check_icons_NCGR_lz + 7000, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    SpriteTransfer_RequestCharAtEnd(param0->unk_24[0]);
    SpriteResource_ReleaseData(param0->unk_24[0]);

    param0->unk_24[1] = SpriteResourceCollection_AddPaletteFrom(v0->spriteResourceCollection[1], v7, size_check_icons_NCLR, FALSE, size_check_icons_NCLR + 7000, NNS_G2D_VRAM_TYPE_2DMAIN, 5, heapID);
    SpriteTransfer_RequestPlttFreeSpace(param0->unk_24[1]);

    {
        param0->unk_C0 = Heap_Alloc(heapID, 32 * 5);
    }

    param0->unk_24[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v7, size_check_icons_cell_NCER_lz, TRUE, size_check_icons_cell_NCER_lz + 7000, 2, heapID);
    param0->unk_24[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v7, size_check_icons_anim_NANR_lz, TRUE, size_check_icons_anim_NANR_lz + 7000, 3, heapID);
}
