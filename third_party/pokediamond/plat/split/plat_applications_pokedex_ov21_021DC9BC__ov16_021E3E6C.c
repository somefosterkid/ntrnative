#include "applications/pokedex/ov21_021DC9BC.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_enc_data.h"
#include "applications/pokedex/pokedex_field_map.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "pokemon_sprite.h"
#include "rtc.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "unk_02012744.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

#define TERMINALVALUE      0xffff
#define POKEDEXMAPXSCALE   5
#define POKEDEXMAPYSCALE   5
#define POKEDEXMAPHEIGHT   30
#define POKEDEXMAPWIDTH    30
#define POKEDEXMAPNUMCELLS (POKEDEXMAPHEIGHT * POKEDEXMAPWIDTH)
#define NUMDUNGEONS        22

extern const u16 fullmoonIslandFields[1];

extern const u16 fullmoonIslandDungeons[1];

extern const u16 seabreakPathFields[1];

extern const u16 seabreakPathDungeons[1];

extern const u16 newmoonIslandFields[1];

extern const u16 newmoonIslandDungeons[1];

extern const u16 springPathFields[1];

extern const u16 springPathDungeons[2];

enum EncounterTime {
    ENCTIME_MORNING = 0,
    ENCTIME_DAY = 1,
    ENCTIME_NIGHT = 2,
};

typedef struct {
    PokedexSortData *unk_00;
    enum EncounterTime encounterTime;
    PokedexScreenManager *unk_08;
} UnkStruct_ov21_021DCACC;

typedef struct {
    PokedexGraphicData *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov21_021DCAE0;

typedef struct {
    int encounterTime;
    u8 *invisibleFields;
    u8 *invisibleDungeons;
    u32 numInvisibleFields;
    u32 numInvisibleDungeons;
    EncounterLocations dungeonsEncounteredOn;
    EncounterLocations fieldsEncounteredOn;
    EncounterLocations dungeonSpecialEncounters;
    EncounterLocations fieldSpecialEncounters;
} EncounterCollection;

typedef struct PokedexMapDisplay {
    int encounterTime;
    Sprite *cellActorArray[NUMDUNGEONS * 2];
    SpriteResource *unk_B4[4];
    int numDungeons;
    Sprite *AreaUnknownCellActor;
    PokedexTextData *AreaUnknownSpriteManager;
    SpriteResource *unk_D0[4];
    PokedexTextData *unk_E0[3];
    u8 pokedexFieldMap_1[POKEDEXMAPNUMCELLS];
    u8 pokedexFieldMap_2[POKEDEXMAPNUMCELLS];
    void *unk_7F4;
    NNSG2dCharacterData *unk_7F8;
    void *unk_7FC;
    NNSG2dCharacterData *unk_800;
    DungeonCoordinates *dungeonCoordinatesArray;
    FieldCoordinates *fieldCoordinatesArray;
    int unk_80C;
    int unk_810;
    SpriteTransformation unk_814;
    u32 numVisibleDungeons;
    u32 numVisibleFields;
    u32 dungeonsZero; // as far as I can tell these will always be zero
    u32 fieldsZero;
} PokedexMapDisplay;

UnkStruct_ov21_021DCACC *ov21_021DCA5C(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021DCAE0 *ov21_021DCAA0(enum HeapID heapID, PokedexApp *param1);
void ov21_021DCACC(UnkStruct_ov21_021DCACC *param0);
void ov21_021DCAE0(UnkStruct_ov21_021DCAE0 *param0);
int ov21_021DCAF4(void);
int PokedexEncounters_PopulateEncounterCollection(PokedexDataManager *dataMan, void *data);
int ov21_021DCB6C(PokedexDataManager *dataMan, void *data);
int ov21_021DCBA8(PokedexDataManager *dataMan, void *data);
int ov21_021DCBD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021DCCD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021DCD04(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021DDCF4(UnkStruct_ov21_021DCAE0 *param0, const UnkStruct_ov21_021DCACC *param1);
void PokedexMapDisplay_OAMMode_XLU(PokedexMapDisplay *mapDisplay);
void PokedexMapDisplay_OAMMode_Normal(PokedexMapDisplay *mapDisplay);
void ov21_021DD490(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
BOOL ov21_021DD508(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
void ov21_021DD554(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
BOOL ov21_021DD5E4(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
void ov21_021DCDD0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, const EncounterCollection *encounterCollection, enum HeapID heapID);
void ov21_021DCE20(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
void ov21_021DCE40(UnkStruct_ov21_021DCAE0 *param0, const UnkStruct_ov21_021DCACC *param1, enum HeapID heapID);
void ov21_021DD668(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);
void ov21_021DD6C0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
void ov21_021DCFC8(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);
void ov21_021DD114(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
void ov21_021DD1A8(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);
void PokedexMapDisplay_DeleteCellActors(PokedexMapDisplay *mapDisplay);
void ov21_021DD2E0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, enum HeapID heapID);
void ov21_021DD3FC(PokedexMapDisplay *mapDisplay);
void ov21_021DD9E8(PokedexMapDisplay *mapDisplay, const EncounterCollection *encounterCollection);
void ov21_021DDA48(PokedexMapDisplay *mapDisplay, int param1);
void ov21_021DDA80(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, const EncounterCollection *encounterCollection, int param4);
void ov21_021DD710(PokedexMapDisplay *mapDisplay, const UnkStruct_ov21_021DCACC *param1, const EncounterCollection *encounterCollection, enum HeapID heapID);
void ov21_021DD8B4(PokedexMapDisplay *mapDisplay);
u8 *PokedexEncounters_InvisibleFields(u32 heapID, const UnkStruct_ov21_021DCACC *param1, u32 *param2);
u8 *PokedexEncounters_InvisibleDungeons(u32 heapID, const UnkStruct_ov21_021DCACC *param1, u32 *param2);
void ov21_021DD964(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
void ov21_021DDB8C(PokedexMapDisplay *mapDisplay);
void ov21_021DDBCC(PokedexMapDisplay *mapDisplay);
void ov21_021DDC14(PokedexMapDisplay *mapDisplay);
void PokedexSort_PopulateDexStatus(EncounterCollection *encounterCollection, UnkStruct_ov21_021DCACC *param1, enum HeapID heapID);
void ov21_021DDB68(EncounterCollection *encounterCollection);

void ov21_021DC9BC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021DCA14(PokedexScreenManager *param0);

int ov21_021DCA28(const PokedexScreenManager *param0);

void ov21_021DCA30(PokedexScreenManager *param0, int encounterTime);

void ov21_021DCA44(PokedexScreenManager *param0, int param1, int param2);

void ov21_021DCA4C(PokedexScreenManager *param0, int param1);

void ov21_021DCA54(PokedexScreenManager *param0, int param1);

UnkStruct_ov21_021DCACC *ov21_021DCA5C(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021DCAE0 *ov21_021DCAA0(enum HeapID heapID, PokedexApp *param1);

void ov21_021DCACC(UnkStruct_ov21_021DCACC *param0);

void ov21_021DCAE0(UnkStruct_ov21_021DCAE0 *param0);

int ov21_021DCAF4(void);

int PokedexEncounters_PopulateEncounterCollection(PokedexDataManager *dataMan, void *data);

int ov21_021DCB6C(PokedexDataManager *dataMan, void *data);

int ov21_021DCBA8(PokedexDataManager *dataMan, void *data);

int ov21_021DCBD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021DCCD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021DCD04(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021DCDD0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, const EncounterCollection *encounterCollection, enum HeapID heapID);

void ov21_021DCE20(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);

void ov21_021DCE40(UnkStruct_ov21_021DCAE0 *param0, const UnkStruct_ov21_021DCACC *param1, enum HeapID heapID);

void ov21_021DCFC8(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);

void ov21_021DD114(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);

void ov21_021DD1A8(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);

void PokedexMapDisplay_DeleteCellActors(PokedexMapDisplay *mapDisplay);

void ov21_021DD2E0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, enum HeapID heapID);

void ov21_021DD3FC(PokedexMapDisplay *mapDisplay);

void PokedexMapDisplay_OAMMode_XLU(PokedexMapDisplay *mapDisplay);

void PokedexMapDisplay_OAMMode_Normal(PokedexMapDisplay *mapDisplay);

void ov21_021DD490(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);

BOOL ov21_021DD508(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);

void ov21_021DD554(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);

BOOL ov21_021DD5E4(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);

void ov21_021DD668(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);

void ov21_021DD6C0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);

void ov21_021DD710(PokedexMapDisplay *mapDisplay, const UnkStruct_ov21_021DCACC *param1, const EncounterCollection *encounterCollection, enum HeapID heapID);

void ov21_021DD8B4(PokedexMapDisplay *mapDisplay);

u8 *PokedexEncounters_InvisibleFields(u32 heapID, const UnkStruct_ov21_021DCACC *param1, u32 *numInvisibleFields);

u8 *PokedexEncounters_InvisibleDungeons(u32 heapID, const UnkStruct_ov21_021DCACC *param1, u32 *numInvisibleDungeons);

void ov21_021DD964(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1)
{
    Window_FillTilemap(&param1->unk_00->window, 0);

    PokedexFieldMap_DisplayFields(&param1->unk_00->window, mapDisplay->unk_800->pRawData, mapDisplay->unk_800->W * 8, mapDisplay->unk_800->H * 8, POKEDEXMAPXSCALE, mapDisplay->pokedexFieldMap_2, POKEDEXMAPHEIGHT, POKEDEXMAPWIDTH, 89, 30);
    PokedexFieldMap_DisplayFields(&param1->unk_00->window, mapDisplay->unk_7F8->pRawData, mapDisplay->unk_7F8->W * 8, mapDisplay->unk_7F8->H * 8, POKEDEXMAPXSCALE, mapDisplay->pokedexFieldMap_1, POKEDEXMAPHEIGHT, POKEDEXMAPWIDTH, 89, 30);

    Window_CopyToVRAM(&param1->unk_00->window);
}

void ov21_021DD9E8(PokedexMapDisplay *mapDisplay, const EncounterCollection *encounterCollection)
{
    if ((mapDisplay->numVisibleDungeons <= 0) && (mapDisplay->numVisibleFields <= 0) && (mapDisplay->dungeonsZero <= 0) && (mapDisplay->fieldsZero <= 0)) {
        Sprite_SetDrawFlag(mapDisplay->AreaUnknownCellActor, TRUE);
        sub_020129D0(mapDisplay->AreaUnknownSpriteManager->fontOAM, 1);
    } else {
        Sprite_SetDrawFlag(mapDisplay->AreaUnknownCellActor, FALSE);
        sub_020129D0(mapDisplay->AreaUnknownSpriteManager->fontOAM, 0);
    }
}

void ov21_021DDA48(PokedexMapDisplay *mapDisplay, int param1)
{
    int v0;

    for (v0 = 0; v0 < 3; v0++) {
        if (v0 == param1) {
            sub_020129D0(mapDisplay->unk_E0[v0]->fontOAM, 1);
        } else {
            sub_020129D0(mapDisplay->unk_E0[v0]->fontOAM, 0);
        }
    }
}

void ov21_021DDA80(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, const EncounterCollection *encounterCollection, int param4)
{
    if (mapDisplay->encounterTime != encounterCollection->encounterTime) {
        ov21_021DD710(mapDisplay, param2, encounterCollection, param4);
        ov21_021DD964(mapDisplay, param1);
        ov21_021DDA48(mapDisplay, param2->encounterTime);
        ov21_021DD9E8(mapDisplay, encounterCollection);
        mapDisplay->encounterTime = encounterCollection->encounterTime;
    }
}

void PokedexSort_PopulateDexStatus(EncounterCollection *encounterCollection, UnkStruct_ov21_021DCACC *param1, enum HeapID heapID)
{
    int dungeonCategory;
    int fieldCategory;
    int species = PokedexSort_CurrentSpecies(param1->unk_00);

    switch (param1->encounterTime) {
    case ENCTIME_MORNING:
        dungeonCategory = PEFC_DUNGEONMORNING;
        fieldCategory = PEFC_FIELDMORNING;
        break;
    case ENCTIME_DAY:
        dungeonCategory = PEFC_DUNGEONDAY;
        fieldCategory = PEFC_FIELDDAY;
        break;
    case ENCTIME_NIGHT:
        dungeonCategory = PEFC_DUNGEONNIGHT;
        fieldCategory = PEFC_FIELDNIGHT;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    PokedexEncData_PopulateEncounterLocations(&encounterCollection->dungeonsEncounteredOn, species, dungeonCategory, heapID);
    PokedexEncData_PopulateEncounterLocations(&encounterCollection->fieldsEncounteredOn, species, fieldCategory, heapID);

    if (PokedexSort_IsNationalUnlocked(param1->unk_00) == 0) {
        PokedexEncData_PopulateEncounterLocations(&encounterCollection->dungeonSpecialEncounters, species, PEFC_DUNGEONSPECIAL, heapID);
        PokedexEncData_PopulateEncounterLocations(&encounterCollection->fieldSpecialEncounters, species, PEFC_FIELDSPECIAL, heapID);
    } else {
        PokedexEncData_PopulateEncounterLocations(&encounterCollection->dungeonSpecialEncounters, species, PEFC_DUNGEONSPECIALNATDEX, heapID);
        PokedexEncData_PopulateEncounterLocations(&encounterCollection->fieldSpecialEncounters, species, PEFC_FIELDSPECIALNATDEX, heapID);
    }
}

void ov21_021DDB68(EncounterCollection *encounterCollection)
{
    PokedexEncData_FreeEncounterLocations(&encounterCollection->dungeonsEncounteredOn);
    PokedexEncData_FreeEncounterLocations(&encounterCollection->fieldsEncounteredOn);
    PokedexEncData_FreeEncounterLocations(&encounterCollection->dungeonSpecialEncounters);
    PokedexEncData_FreeEncounterLocations(&encounterCollection->fieldSpecialEncounters);
}

void ov21_021DDB8C(PokedexMapDisplay *mapDisplay)
{
    int dungeonIndex;

    mapDisplay->unk_80C = 0;
    mapDisplay->unk_810 = 0;

    GXLayers_EngineAToggleLayers(GX_BLEND_PLANEMASK_BG1, 0);

    for (dungeonIndex = 0; dungeonIndex < mapDisplay->numDungeons; dungeonIndex++) {
        Sprite_SetDrawFlag(mapDisplay->cellActorArray[dungeonIndex], FALSE);
    }
}

void ov21_021DDBCC(PokedexMapDisplay *mapDisplay)
{
    int dungeonIndex;

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG3, 0, 16);
    GXLayers_EngineAToggleLayers(GX_BLEND_PLANEMASK_BG1, 1);

    for (dungeonIndex = 0; dungeonIndex < mapDisplay->numDungeons; dungeonIndex++) {
        Sprite_SetDrawFlag(mapDisplay->cellActorArray[dungeonIndex], FALSE);
    }
}

void ov21_021DDC14(PokedexMapDisplay *mapDisplay)
{
    fx32 v0;
    int v1;
    int dungeonIndex;

    if (mapDisplay->unk_80C >= 32) {
        mapDisplay->unk_80C = 0;

        if (mapDisplay->unk_810 == 0) {
            for (dungeonIndex = 0; dungeonIndex < mapDisplay->numDungeons; dungeonIndex++) {
                Sprite_SetDrawFlag(mapDisplay->cellActorArray[dungeonIndex], TRUE);
            }

            mapDisplay->unk_810 = 1;
        } else {
            GXLayers_EngineAToggleLayers(GX_BLEND_PLANEMASK_BG1, 1);
            mapDisplay->unk_810 = 0;
        }
    }

    if (mapDisplay->unk_80C < 16) {
        v1 = mapDisplay->unk_80C;
    } else {
        v1 = 32 - mapDisplay->unk_80C;
    }

    v0 = FX_Mul((16 << FX32_SHIFT), (v1 << FX32_SHIFT));
    v0 = FX_Div(v0, (16 << FX32_SHIFT));

    G2_ChangeBlendAlpha(v0 >> FX32_SHIFT, 16);

    mapDisplay->unk_80C++;

    if (mapDisplay->unk_80C >= 32) {
        if (mapDisplay->unk_810 == 0) {
            GXLayers_EngineAToggleLayers(GX_BLEND_PLANEMASK_BG1, 0);
        } else {
            for (dungeonIndex = 0; dungeonIndex < mapDisplay->numDungeons; dungeonIndex++) {
                Sprite_SetDrawFlag(mapDisplay->cellActorArray[dungeonIndex], FALSE);
            }
        }
    }
}

void ov21_021DDCF4(UnkStruct_ov21_021DCAE0 *param0, const UnkStruct_ov21_021DCACC *param1)
{
    PokemonSprite *v0 = PokemonGraphics_GetPokemonChar(param0->unk_00);
    int species = PokedexSort_CurrentSpecies(param1->unk_00);

    PokedexMain_DisplayPokemonSprite(param0->unk_00, param1->unk_00, species, 2, 40, 120);
    PokemonSprite_SetAttribute(v0, MON_SPRITE_HIDE, 0);
}
