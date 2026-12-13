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

void DisplaySpeciesHeight(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1)
{
    PokemonSprite *speciesSprite = PokemonGraphics_GetPokemonChar(*param0);
    int species = PokedexSort_CurrentSpecies(param1->unk_04);

    short pokemonPos = Pokedex_HeightWeightData_PokemonPos(param1->unk_04->HWData, species);
    short pokemonScale = Pokedex_HeightWeightData_PokemonScale(param1->unk_04->HWData, species);

    PokedexMain_DisplayPokemonSprite(*param0, param1->unk_04, species, 2, 88, 88 + pokemonPos);

    PokemonSprite_SetAttribute(speciesSprite, MON_SPRITE_HIDE, FALSE);
    PokemonSprite_StartFade(speciesSprite, 15, 15, 0, 0);

    SetSpeciesPosition(speciesSprite, pokemonPos);
    SetSpeciesScale(speciesSprite, pokemonScale);
}

void ClearSpeciesSprite(PokedexGraphicData **param0)
{
    PokemonSprite *speciesSprite = PokemonGraphics_GetPokemonChar(*param0);

    PokemonSprite_SetAttribute(speciesSprite, MON_SPRITE_HIDE, TRUE);
    PokemonSprite_ClearFade(speciesSprite);
}

void SetTrainerPosition(Sprite *trainerHeightSprite, short trainerPos)
{
    VecFx32 position;

    position.x = 168 << FX32_SHIFT;
    position.y = (88 + trainerPos) << FX32_SHIFT;

    Sprite_SetPosition(trainerHeightSprite, &position);
}

void SetSpeciesPosition(PokemonSprite *speciesSprite, short pokemonPos)
{
    PokemonSprite_SetAttribute(speciesSprite, MON_SPRITE_Y_CENTER, 88 + pokemonPos);
}

void SetTrainerScale(Sprite *trainerHeightSprite, short trainerScale)
{
    VecFx32 scale;

    scale.x = FX_Div(0x100 << FX32_SHIFT, trainerScale << FX32_SHIFT);
    scale.y = scale.x;

    Sprite_SetAffineScaleEx(trainerHeightSprite, &scale, 2);
}

void SetSpeciesScale(PokemonSprite *speciesSprite, short pokemonScale)
{
    fx32 scale = FX_Div(0x100 << FX32_SHIFT, pokemonScale << FX32_SHIFT);
    pokemonScale = FX_Mul(scale, 0x100 << FX32_SHIFT) >> FX32_SHIFT;

    PokemonSprite_SetAttribute(speciesSprite, MON_SPRITE_SCALE_X, pokemonScale);
    PokemonSprite_SetAttribute(speciesSprite, MON_SPRITE_SCALE_Y, pokemonScale);
}
