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
static void ov21_021DDCF4(UnkStruct_ov21_021DCAE0 *param0, const UnkStruct_ov21_021DCACC *param1);
static void PokedexMapDisplay_OAMMode_XLU(PokedexMapDisplay *mapDisplay);
static void PokedexMapDisplay_OAMMode_Normal(PokedexMapDisplay *mapDisplay);
static void ov21_021DD490(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
static BOOL ov21_021DD508(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
static void ov21_021DD554(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
static BOOL ov21_021DD5E4(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, BOOL param3);
static void ov21_021DCDD0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, const EncounterCollection *encounterCollection, enum HeapID heapID);
static void ov21_021DCE20(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
static void ov21_021DCE40(UnkStruct_ov21_021DCAE0 *param0, const UnkStruct_ov21_021DCACC *param1, enum HeapID heapID);
static void ov21_021DD668(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);
static void ov21_021DD6C0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
static void ov21_021DCFC8(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);
static void ov21_021DD114(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
static void ov21_021DD1A8(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, enum HeapID heapID);
static void PokedexMapDisplay_DeleteCellActors(PokedexMapDisplay *mapDisplay);
static void ov21_021DD2E0(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, enum HeapID heapID);
static void ov21_021DD3FC(PokedexMapDisplay *mapDisplay);
static void ov21_021DD9E8(PokedexMapDisplay *mapDisplay, const EncounterCollection *encounterCollection);
static void ov21_021DDA48(PokedexMapDisplay *mapDisplay, int param1);
static void ov21_021DDA80(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, const EncounterCollection *encounterCollection, int param4);
static void ov21_021DD710(PokedexMapDisplay *mapDisplay, const UnkStruct_ov21_021DCACC *param1, const EncounterCollection *encounterCollection, enum HeapID heapID);
static void ov21_021DD8B4(PokedexMapDisplay *mapDisplay);
static u8 *PokedexEncounters_InvisibleFields(u32 heapID, const UnkStruct_ov21_021DCACC *param1, u32 *param2);
static u8 *PokedexEncounters_InvisibleDungeons(u32 heapID, const UnkStruct_ov21_021DCACC *param1, u32 *param2);
static void ov21_021DD964(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);
static void ov21_021DDB8C(PokedexMapDisplay *mapDisplay);
static void ov21_021DDBCC(PokedexMapDisplay *mapDisplay);
static void ov21_021DDC14(PokedexMapDisplay *mapDisplay);
static void PokedexSort_PopulateDexStatus(EncounterCollection *encounterCollection, UnkStruct_ov21_021DCACC *param1, enum HeapID heapID);
static void ov21_021DDB68(EncounterCollection *encounterCollection);

void ov21_021DC9BC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID)
{
    UnkStruct_ov21_021DCACC *v0 = ov21_021DCA5C(heapID, param1);
    UnkStruct_ov21_021DCAE0 *v1 = ov21_021DCAA0(heapID, param1);

    param0->pageData = v0;
    param0->pageGraphics = v1;
    param0->screenStates = NULL;
    param0->numStates = ov21_021DCAF4();
    param0->dataFunc[0] = PokedexEncounters_PopulateEncounterCollection;
    param0->dataFunc[1] = ov21_021DCB6C;
    param0->dataFunc[2] = ov21_021DCBA8;
    param0->graphicsFunc[0] = ov21_021DCBD8;
    param0->graphicsFunc[1] = ov21_021DCCD8;
    param0->graphicsFunc[2] = ov21_021DCD04;
}

void ov21_021DCA14(PokedexScreenManager *param0)
{
    ov21_021DCACC(param0->pageData);
    ov21_021DCAE0(param0->pageGraphics);
}

int ov21_021DCA28(const PokedexScreenManager *param0);

void ov21_021DCA30(PokedexScreenManager *param0, int encounterTime);

void ov21_021DCA44(PokedexScreenManager *param0, int param1, int param2)
{
    UnkStruct_ov21_021DCAE0 *v0 = param0->pageGraphics;

    v0->unk_04 = param1;
    v0->unk_08 = param2;
}

void ov21_021DCA4C(PokedexScreenManager *param0, int param1)
{
    UnkStruct_ov21_021DCAE0 *v0 = param0->pageGraphics;
    v0->unk_0C = param1;
}

void ov21_021DCA54(PokedexScreenManager *param0, int param1)
{
    UnkStruct_ov21_021DCAE0 *v0 = param0->pageGraphics;
    v0->unk_10 = param1;
}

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

void ov21_021DD964(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1);

void ov21_021DD9E8(PokedexMapDisplay *mapDisplay, const EncounterCollection *encounterCollection);

void ov21_021DDA48(PokedexMapDisplay *mapDisplay, int param1);

void ov21_021DDA80(PokedexMapDisplay *mapDisplay, UnkStruct_ov21_021DCAE0 *param1, const UnkStruct_ov21_021DCACC *param2, const EncounterCollection *encounterCollection, int param4);

void PokedexSort_PopulateDexStatus(EncounterCollection *encounterCollection, UnkStruct_ov21_021DCACC *param1, enum HeapID heapID);

void ov21_021DDB68(EncounterCollection *encounterCollection);

void ov21_021DDB8C(PokedexMapDisplay *mapDisplay);

void ov21_021DDBCC(PokedexMapDisplay *mapDisplay);

void ov21_021DDC14(PokedexMapDisplay *mapDisplay);

void ov21_021DDCF4(UnkStruct_ov21_021DCAE0 *param0, const UnkStruct_ov21_021DCACC *param1);
