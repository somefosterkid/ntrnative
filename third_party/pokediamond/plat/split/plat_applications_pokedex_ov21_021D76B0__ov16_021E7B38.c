#include "applications/pokedex/ov21_021D76B0.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021D5AEC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "math_util.h"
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
    int unk_00[7];
    UnkStruct_ov21_021D5B68 *unk_1C;
    int *unk_20;
    enum HeapID heapID;
} UnkStruct_ov21_021D77D4;

typedef struct {
    PokedexGraphicData *unk_00;
} UnkStruct_ov21_021D77E8;

typedef struct {
    TouchScreenActions *unk_00;
    void *unk_04;
    TouchScreenHitTable *unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    fx32 unk_1C;
    BOOL unk_20;
} UnkStruct_ov21_021D7A64;

typedef struct {
    UnkStruct_ov21_021D7A64 *unk_00;
    UnkStruct_ov21_021D77D4 *unk_04;
} UnkStruct_ov21_021D7B8C;

typedef struct {
    Sprite *unk_00[3];
    PokedexTextData *unk_0C[3];
    Sprite *unk_18;
    Sprite *unk_1C;
    Sprite *unk_20;
    PokedexTextData *unk_24;
    u16 unk_28;
    u16 unk_2A;
    SpriteResource *unk_2C[4];
} UnkStruct_ov21_021D7C64;

UnkStruct_ov21_021D77D4 *ov21_021D7728(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021D7770(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021D7798(enum HeapID heapID, PokedexApp *param1);
void ov21_021D77D4(UnkStruct_ov21_021D77D4 *param0);
void ov21_021D77E8(PokedexGraphicData **param0);
void ov21_021D77FC(UnkStruct_ov21_021D4660 *param0);
int ov21_021D7814(void);
int ov21_021D7818(PokedexDataManager *dataMan, void *data);
int ov21_021D7860(PokedexDataManager *dataMan, void *data);
int ov21_021D78AC(PokedexDataManager *dataMan, void *data);
int ov21_021D78C0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D7950(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D79E4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
static void ov21_021D84A8(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);
static void ov21_021D7A64(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);
static void ov21_021D7B20(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);
static void ov21_021D7B70(UnkStruct_ov21_021D7A64 *param0);
static void ov21_021D7B8C(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov21_021D84B8(UnkStruct_ov21_021D77D4 *param0);
static void ov21_021D7C64(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, enum HeapID heapID);
static void ov21_021D7CAC(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, enum HeapID heapID);
static void ov21_021D7CD8(PokedexGraphicData **param0, const UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);
static void ov21_021D7D8C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2);
static void ov21_021D7E3C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1);
static void ov21_021D7E80(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);
static void ov21_021D7FEC(UnkStruct_ov21_021D7C64 *param0);
static void ov21_021D8018(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);
static void ov21_021D81EC(UnkStruct_ov21_021D7C64 *param0);
static void ov21_021D820C(PokedexGraphicData **param0, enum HeapID heapID);
static void ov21_021D828C(PokedexGraphicData **param0, enum HeapID heapID);
static void ov21_021D853C(UnkStruct_ov21_021D77D4 *param0, int param1);
static void ov21_021D82A8(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);
static void ov21_021D8324(UnkStruct_ov21_021D7A64 *param0);
static void ov21_021D8354(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2, fx32 param3);
static void ov21_021D83C0(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2);
static void ov21_021D8434(UnkStruct_ov21_021D7A64 *param0, int param1, int param2);
static BOOL ov21_021D84E0(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1);
static BOOL ov21_021D8508(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1);
static void ov21_021D8530(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);
static fx32 ov21_021D8580(fx32 param0, s32 param1);

void ov21_021D76B0(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID)
{
    UnkStruct_ov21_021D77D4 *v0;
    PokedexGraphicData **v1;
    UnkStruct_ov21_021D4660 *v2;

    v0 = ov21_021D7728(heapID, param1);
    v1 = ov21_021D7770(heapID, param1);
    v2 = ov21_021D7798(heapID, param1);

    param0->pageData = v0;
    param0->pageGraphics = v1;
    param0->screenStates = v2;
    param0->numStates = ov21_021D7814();

    param0->dataFunc[0] = ov21_021D7818;
    param0->dataFunc[1] = ov21_021D7860;
    param0->dataFunc[2] = ov21_021D78AC;
    param0->graphicsFunc[0] = ov21_021D78C0;
    param0->graphicsFunc[1] = ov21_021D7950;
    param0->graphicsFunc[2] = ov21_021D79E4;
}

void ov21_021D7710(PokedexScreenManager *param0)
{
    ov21_021D77D4(param0->pageData);
    ov21_021D77E8(param0->pageData); // should be pageGraphics?
    ov21_021D77FC(param0->screenStates);
}

UnkStruct_ov21_021D77D4 *ov21_021D7728(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021D7770(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021D7798(enum HeapID heapID, PokedexApp *param1);

void ov21_021D77D4(UnkStruct_ov21_021D77D4 *param0);

void ov21_021D77E8(PokedexGraphicData **param0);

void ov21_021D77FC(UnkStruct_ov21_021D4660 *param0);

int ov21_021D7814(void);

int ov21_021D7818(PokedexDataManager *dataMan, void *data);

int ov21_021D7860(PokedexDataManager *dataMan, void *data);

int ov21_021D78AC(PokedexDataManager *dataMan, void *data);

int ov21_021D78C0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D7950(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D79E4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021D7A64(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);

void ov21_021D7B20(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);

void ov21_021D7B70(UnkStruct_ov21_021D7A64 *param0);

void ov21_021D7B8C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021D7C64(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, enum HeapID heapID);

void ov21_021D7CAC(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021D7CD8(PokedexGraphicData **param0, const UnkStruct_ov21_021D77D4 *param1, enum HeapID heapID);

void ov21_021D7D8C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2);

void ov21_021D7E3C(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1);

void ov21_021D7E80(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);

void ov21_021D7FEC(UnkStruct_ov21_021D7C64 *param0);

void ov21_021D8018(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2, int param3);

void ov21_021D81EC(UnkStruct_ov21_021D7C64 *param0);

void ov21_021D820C(PokedexGraphicData **param0, enum HeapID heapID);

void ov21_021D828C(PokedexGraphicData **param0, enum HeapID heapID);

void ov21_021D82A8(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);

void ov21_021D8324(UnkStruct_ov21_021D7A64 *param0);

void ov21_021D8354(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, int param2, fx32 param3);

void ov21_021D83C0(UnkStruct_ov21_021D7C64 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D77D4 *param2);

void ov21_021D8434(UnkStruct_ov21_021D7A64 *param0, int param1, int param2);

void ov21_021D84A8(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);

void ov21_021D84B8(UnkStruct_ov21_021D77D4 *param0);

BOOL ov21_021D84E0(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1);

BOOL ov21_021D8508(UnkStruct_ov21_021D7A64 *param0, PokedexSortData *param1);

void ov21_021D8530(UnkStruct_ov21_021D7A64 *param0, UnkStruct_ov21_021D77D4 *param1);

void ov21_021D853C(UnkStruct_ov21_021D77D4 *param0, int param1);

fx32 ov21_021D8580(fx32 param0, s32 param1);
