#include "applications/pokedex/pokedex_height_check.h"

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
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "pokedex_data_index.h"
#include "pokedex_heightweight.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "text.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    PokedexSortData *unk_04;
    PokedexScreenManager *unk_08;
} UnkStruct_ov21_021E6104;

typedef struct {
    SpriteResource *heightCheckGraphics[4];
    Sprite *trainerHeightCellActor;
} HeightCheckVisuals;

UnkStruct_ov21_021E6104 *ov21_021E608C(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E60D8(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E6100(enum HeapID heapID, PokedexApp *param1);
void ov21_021E6104(UnkStruct_ov21_021E6104 *param0);
void ov21_021E6118(PokedexGraphicData **param0);
void DummyForMatching1(UnkStruct_ov21_021D4660 *param0);
int ov21_021E6130(void);
int ov21_021E6134(PokedexDataManager *dataMan, void *data);
int ov21_021E6158(PokedexDataManager *dataMan, void *data);
int ov21_021E6168(PokedexDataManager *dataMan, void *data);
int ov21_021E617C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E6200(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E6204(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void SetTrainerHeightLarge(HeightCheckVisuals *heightCheckVisuals);
void SetTrainerHeightNormal(HeightCheckVisuals *heightCheckVisuals);
void ov21_021E628C(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, BOOL param3);
BOOL ov21_021E62F8(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, BOOL param3);
void DisplayHeightCheck(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, const int *param3, enum HeapID heapID);
void FreeVisuals(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1);
void DisplayBackground(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1, enum HeapID heapID);
void GetHeightCheckGraphics(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, enum HeapID heapID);
void FreeSprites(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1);
void DisplayTrainerHeight(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, enum HeapID heapID);
void FreeTrainerHeight(HeightCheckVisuals *heightCheckVisuals);
void DummyForMatching2(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, enum HeapID heapID);
void DummyForMatching3(HeightCheckVisuals *heightCheckVisuals);
void DisplayHeightLabels(PokedexGraphicData **param0, enum HeapID heapID);
void DisplayHeightValues(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1, enum HeapID heapID);
void DisplaySpeciesHeight(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1);
void ClearSpeciesSprite(PokedexGraphicData **param0);
void SetTrainerPosition(Sprite *trainerHeightSprite, short trainerPos);
void SetSpeciesPosition(PokemonSprite *speciesSprite, short pokemonPos);
void SetTrainerScale(Sprite *trainerHeightSprite, short trainerScale);
void SetSpeciesScale(PokemonSprite *speciesSprite, short pokemonScale);

void ov21_021E6014(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E6074(PokedexScreenManager *param0);

UnkStruct_ov21_021E6104 *ov21_021E608C(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021E6104 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021E6104));
    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021E6104));

    v0->unk_00 = ov21_021D138C(param1);
    v0->unk_04 = PokedexMain_GetSortData(param1);
    v0->unk_08 = ov21_021D1410(param1, 5);

    return v0;
}

PokedexGraphicData **ov21_021E60D8(enum HeapID heapID, PokedexApp *param1)
{
    PokedexGraphicData **v0 = Heap_Alloc(heapID, sizeof(PokedexGraphicData *));

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(PokedexGraphicData *));

    *v0 = PokedexMain_GetGraphicData(param1);

    return v0;
}

UnkStruct_ov21_021D4660 *ov21_021E6100(enum HeapID heapID, PokedexApp *param1)
{
    return NULL;
}

void ov21_021E6104(UnkStruct_ov21_021E6104 *param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void ov21_021E6118(PokedexGraphicData **param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void DummyForMatching1(UnkStruct_ov21_021D4660 *param0)
{
    return;
}

int ov21_021E6130(void)
{
    return 0;
}

int ov21_021E6134(PokedexDataManager *dataMan, void *data)
{
    int *v1 = Heap_Alloc(dataMan->heapID, sizeof(int));

    GF_ASSERT(v1);
    memset(v1, 0, sizeof(int));

    dataMan->pageData = v1;

    return 1;
}

int ov21_021E6158(PokedexDataManager *dataMan, void *data)
{
    if (dataMan->exit == TRUE) {
        return 1;
    }

    return 0;
}

int ov21_021E6168(PokedexDataManager *dataMan, void *data)
{
    int *v1 = dataMan->pageData;

    Heap_Free(v1);
    dataMan->pageData = NULL;

    return 1;
}

int ov21_021E617C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E6104 *v0 = data;
    const int *v1 = dataMan->pageData;
    PokedexGraphicData **v2 = graphics;
    HeightCheckVisuals *heightCheckVisuals = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(HeightCheckVisuals));
        memset(graphicsMan->pageGraphics, 0, sizeof(HeightCheckVisuals));
        graphicsMan->state++;
        break;
    case 1:
        DisplayHeightCheck(heightCheckVisuals, v2, v0, v1, graphicsMan->heapID);
        ov21_021E628C(heightCheckVisuals, v2, v0, 1);
        graphicsMan->state++;
        break;
    case 2:
        if (ov21_021E62F8(heightCheckVisuals, v2, v0, 1)) {
            graphicsMan->state++;
        }
        break;
    case 3:
        return 1;
    }

    return 0;
}

int ov21_021E6200(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    return 0;
}

int ov21_021E6204(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    PokedexGraphicData **v2 = graphics;
    HeightCheckVisuals *heightCheckVisuals = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        ov21_021E628C(heightCheckVisuals, v2, data, 0);
        graphicsMan->state++;
        break;
    case 1:
        if (ov21_021E62F8(heightCheckVisuals, v2, data, 0)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        FreeVisuals(heightCheckVisuals, v2);
        graphicsMan->state++;
        break;
    case 3:
        Heap_Free(graphicsMan->pageGraphics);
        graphicsMan->pageGraphics = NULL;
        graphicsMan->state++;
        break;
    case 4:
        return 1;
    }

    return 0;
}

void SetTrainerHeightLarge(HeightCheckVisuals *heightCheckVisuals)
{
    Sprite_SetExplicitOAMMode(heightCheckVisuals->trainerHeightCellActor, GX_OAM_MODE_XLU);
}

void SetTrainerHeightNormal(HeightCheckVisuals *heightCheckVisuals)
{
    Sprite_SetExplicitOAMMode(heightCheckVisuals->trainerHeightCellActor, GX_OAM_MODE_NORMAL);
}

void ov21_021E628C(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, BOOL param3)
{
    SetTrainerHeightLarge(heightCheckVisuals);

    if (ov21_021E2A54(param2->unk_08)) {
        if (param3) {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendMain, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        } else {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendMain, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        }
    }
}

BOOL ov21_021E62F8(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, BOOL param3)
{
    BOOL v0;

    if (ov21_021E2A54(param2->unk_08)) {
        v0 = PokedexGraphics_TakeBlendTransitionStep(&(*param1)->blendMain);
    } else {
        v0 = PokedexGraphics_BlendTransitionComplete(&(*param1)->blendMain);
    }

    if (v0) {
        if (param3) {
            SetTrainerHeightNormal(heightCheckVisuals);
        }

        return TRUE;
    }

    return FALSE;
}

void DisplayHeightCheck(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, const int *param3, enum HeapID heapID)
{
    DisplayBackground(param1, param2, heapID);
    DisplayHeightLabels(param1, heapID);
    DisplayHeightValues(param1, param2, heapID);
    GetHeightCheckGraphics(heightCheckVisuals, param1, heapID);
    DisplayTrainerHeight(heightCheckVisuals, param1, param2, heapID);
    DummyForMatching2(heightCheckVisuals, param1, param2, heapID);
    DisplaySpeciesHeight(param1, param2);
}

void FreeVisuals(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1)
{
    DummyForMatching3(heightCheckVisuals);
    FreeTrainerHeight(heightCheckVisuals);
    FreeSprites(heightCheckVisuals, param1);

    Window_FillTilemap(&(*param1)->window, 0);
    Bg_ClearTilemap((*param1)->bgConfig, 1);

    ClearSpeciesSprite(param1);
}

void DisplayBackground(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1, enum HeapID heapID)
{
    NNSG2dScreenData *v1;

    PokedexGraphics_LoadGraphicNarcCharacterData(*param0, entry_main_NCGR_lz, (*param0)->bgConfig, 3, 0, 0, TRUE, heapID);

    void *v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, height_check_main_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 3, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer((*param0)->bgConfig, 3);
}

void GetHeightCheckGraphics(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, enum HeapID heapID)
{
    PokedexGraphicData *v0 = *param1;
    NARC *pokedexGraphicsNarc = PokedexGraphics_GetNARC(v0);

    heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[SPRITE_RESOURCE_CHAR], pokedexGraphicsNarc, size_check_icons_NCGR_lz, TRUE, size_check_icons_NCGR_lz + 7000, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    SpriteTransfer_RequestCharAtEnd(heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_CHAR]);
    SpriteResource_ReleaseData(heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_CHAR]);

    heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPaletteFrom(v0->spriteResourceCollection[SPRITE_RESOURCE_PLTT], pokedexGraphicsNarc, size_check_icons_NCLR, FALSE, size_check_icons_NCLR + 7000, NNS_G2D_VRAM_TYPE_2DMAIN, 5, heapID);

    SpriteTransfer_RequestPlttFreeSpace(heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_PLTT]);
    SpriteResource_ReleaseData(heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_PLTT]);

    heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[SPRITE_RESOURCE_CELL], pokedexGraphicsNarc, size_check_icons_cell_NCER_lz, TRUE, size_check_icons_cell_NCER_lz + 7000, SPRITE_RESOURCE_CELL, heapID);
    heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[SPRITE_RESOURCE_ANIM], pokedexGraphicsNarc, size_check_icons_anim_NANR_lz, TRUE, size_check_icons_anim_NANR_lz + 7000, SPRITE_RESOURCE_ANIM, heapID);
}

void FreeSprites(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1)
{
    PokedexGraphicData *v0 = *param1;

    SpriteTransfer_ResetCharTransfer(heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_ResetPlttTransfer(heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[SPRITE_RESOURCE_CHAR], heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_CHAR]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[SPRITE_RESOURCE_PLTT], heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_PLTT]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[SPRITE_RESOURCE_CELL], heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_CELL]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[SPRITE_RESOURCE_ANIM], heightCheckVisuals->heightCheckGraphics[SPRITE_RESOURCE_ANIM]);
}

void DisplayTrainerHeight(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, enum HeapID heapID)
{
    SpriteResourcesHeader trainerResource;
    SpriteListTemplate trainerCellParams;
    PokedexGraphicData *v2 = *param1;
    int species = PokedexSort_CurrentSpecies(param2->unk_04);

    SpriteResourcesHeader_Init(&trainerResource, size_check_icons_NCGR_lz + 7000, size_check_icons_NCLR + 7000, size_check_icons_cell_NCER_lz + 7000, size_check_icons_anim_NANR_lz + 7000, 0xffffffff, 0xffffffff, FALSE, 1, v2->spriteResourceCollection[SPRITE_RESOURCE_CHAR], v2->spriteResourceCollection[SPRITE_RESOURCE_PLTT], v2->spriteResourceCollection[SPRITE_RESOURCE_CELL], v2->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NULL, NULL);

    trainerCellParams.list = v2->spriteList;
    trainerCellParams.resourceData = &trainerResource;
    trainerCellParams.priority = 31;
    trainerCellParams.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    trainerCellParams.heapID = heapID;

    short trainerPos = Pokedex_HeightWeightData_TrainerPos(param2->unk_04->HWData, species);
    short trainerScale = Pokedex_HeightWeightData_TrainerScale(param2->unk_04->HWData, species);

    trainerCellParams.position.x = 168 << FX32_SHIFT;
    trainerCellParams.position.y = (88 + trainerPos) << FX32_SHIFT;

    heightCheckVisuals->trainerHeightCellActor = SpriteList_Add(&trainerCellParams);

    if (PokedexSort_TrainerGender(param2->unk_04) == GENDER_MALE) {
        Sprite_SetAnim(heightCheckVisuals->trainerHeightCellActor, 5);
    } else {
        Sprite_SetAnim(heightCheckVisuals->trainerHeightCellActor, 6);
    }

    SetTrainerPosition(heightCheckVisuals->trainerHeightCellActor, trainerPos);
    SetTrainerScale(heightCheckVisuals->trainerHeightCellActor, trainerScale);
}

void FreeTrainerHeight(HeightCheckVisuals *heightCheckVisuals)
{
    Sprite_Delete(heightCheckVisuals->trainerHeightCellActor);
}

void DummyForMatching2(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, enum HeapID heapID)
{
    return;
}

void DummyForMatching3(HeightCheckVisuals *heightCheckVisuals)
{
    return;
}

void DisplayHeightLabels(PokedexGraphicData **param0, enum HeapID heapID);

void DisplayHeightValues(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1, enum HeapID heapID);

void DisplaySpeciesHeight(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1);

void ClearSpeciesSprite(PokedexGraphicData **param0);

void SetTrainerPosition(Sprite *trainerHeightSprite, short trainerPos);

void SetSpeciesPosition(PokemonSprite *speciesSprite, short pokemonPos);

void SetTrainerScale(Sprite *trainerHeightSprite, short trainerScale);

void SetSpeciesScale(PokemonSprite *speciesSprite, short pokemonScale);
