#include "pch/global_pch.h"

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

static UnkStruct_ov21_021E6104 *ov21_021E608C(enum HeapID heapID, PokedexApp *param1);
static PokedexGraphicData **ov21_021E60D8(enum HeapID heapID, PokedexApp *param1);
static UnkStruct_ov21_021D4660 *ov21_021E6100(enum HeapID heapID, PokedexApp *param1);
static void ov21_021E6104(UnkStruct_ov21_021E6104 *param0);
static void ov21_021E6118(PokedexGraphicData **param0);
static void DummyForMatching1(UnkStruct_ov21_021D4660 *param0);
static int ov21_021E6130(void);
static int ov21_021E6134(PokedexDataManager *dataMan, void *data);
static int ov21_021E6158(PokedexDataManager *dataMan, void *data);
static int ov21_021E6168(PokedexDataManager *dataMan, void *data);
static int ov21_021E617C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E6200(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static int ov21_021E6204(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static void SetTrainerHeightLarge(HeightCheckVisuals *heightCheckVisuals);
static void SetTrainerHeightNormal(HeightCheckVisuals *heightCheckVisuals);
static void ov21_021E628C(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, BOOL param3);
static BOOL ov21_021E62F8(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, BOOL param3);
static void DisplayHeightCheck(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, const int *param3, enum HeapID heapID);
static void FreeVisuals(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1);
static void DisplayBackground(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1, enum HeapID heapID);
static void GetHeightCheckGraphics(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, enum HeapID heapID);
static void FreeSprites(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1);
static void DisplayTrainerHeight(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, enum HeapID heapID);
static void FreeTrainerHeight(HeightCheckVisuals *heightCheckVisuals);
static void DummyForMatching2(HeightCheckVisuals *heightCheckVisuals, PokedexGraphicData **param1, const UnkStruct_ov21_021E6104 *param2, enum HeapID heapID);
static void DummyForMatching3(HeightCheckVisuals *heightCheckVisuals);
void DisplayHeightLabels(PokedexGraphicData **param0, enum HeapID heapID);
void DisplayHeightValues(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1, enum HeapID heapID);
static void DisplaySpeciesHeight(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1);
static void ClearSpeciesSprite(PokedexGraphicData **param0);
static void SetTrainerPosition(Sprite *trainerHeightSprite, short trainerPos);
static void SetSpeciesPosition(PokemonSprite *speciesSprite, short pokemonPos);
static void SetTrainerScale(Sprite *trainerHeightSprite, short trainerScale);
static void SetSpeciesScale(PokemonSprite *speciesSprite, short pokemonScale);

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

void DisplaySpeciesHeight(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1);

void ClearSpeciesSprite(PokedexGraphicData **param0);

void SetTrainerPosition(Sprite *trainerHeightSprite, short trainerPos);

void SetSpeciesPosition(PokemonSprite *speciesSprite, short pokemonPos);

void SetTrainerScale(Sprite *trainerHeightSprite, short trainerScale);

void SetSpeciesScale(PokemonSprite *speciesSprite, short pokemonScale);

void DisplayHeightValues(PokedexGraphicData **param0, const UnkStruct_ov21_021E6104 *param1, enum HeapID heapID)
{
    String *string = String_Init(32, heapID);
    MessageLoader *messageBank = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x26c, heapID);
    int species = PokedexSort_CurrentSpecies(param1->unk_04);
    String *speciesName = MessageUtil_SpeciesName(species, heapID);

    Text_AddPrinterWithParamsAndColor(&(*param0)->window, FONT_SYSTEM, speciesName, 26, 152, TEXT_SPEED_INSTANT, TEXT_COLOR(2, 1, 0), NULL);
    MessageLoader_GetString(messageBank, species, string);

    {
        u32 v5 = 32 + 78 - Font_CalcStringWidth(FONT_SYSTEM, string, 0);
        Text_AddPrinterWithParamsAndColor(&(*param0)->window, FONT_SYSTEM, string, v5, 168, TEXT_SPEED_INSTANT, TEXT_COLOR(2, 1, 0), NULL);
    }

    String_Free(speciesName);
    MessageLoader_Free(messageBank);

    messageBank = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x266, heapID);

    Text_AddPrinterWithParamsAndColor(&(*param0)->window, FONT_SYSTEM, PokedexSort_TrainerName(param1->unk_04), 146, 152, TEXT_SPEED_INSTANT, TEXT_COLOR(2, 1, 0), NULL);

    if (PokedexSort_TrainerGender(param1->unk_04) == GENDER_MALE) {
        MessageLoader_GetString(messageBank, pl_msg_pokedex_lucasheight, string);
    } else {
        MessageLoader_GetString(messageBank, pl_msg_pokedex_dawnheight, string);
    }

    {
        u32 v6 = 152 + 78 - Font_CalcStringWidth(FONT_SYSTEM, string, 0);
        Text_AddPrinterWithParamsAndColor(&(*param0)->window, FONT_SYSTEM, string, v6, 168, TEXT_SPEED_INSTANT, TEXT_COLOR(2, 1, 0), NULL);
    }

    String_Free(string);
    MessageLoader_Free(messageBank);
}
