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

int ov21_021DDEB4(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021DDDA4 *v0 = data;
    UnkStruct_ov21_021DDE4C *v1 = dataMan->pageData;

    ov21_021DE484(v1);
    Heap_Free(v1);

    return 1;
}

int ov21_021DDEC8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021DDDA4 *v0 = data;
    const UnkStruct_ov21_021DDE4C *v1 = dataMan->pageData;
    PokedexGraphicData **v2 = graphics;
    UnkStruct_ov21_021DDEC8 *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(UnkStruct_ov21_021DDEC8));
        memset(graphicsMan->pageGraphics, 0, sizeof(UnkStruct_ov21_021DDEC8));
        graphicsMan->state++;
        break;
    case 1:
        ov21_021DE100(v3, v2, graphicsMan->heapID);
        ov21_021DE49C(v3, v0, v1);
        ov21_021DE4D4(v3, v2, v0, graphicsMan->heapID);
        ov21_021DE058(v3, v2, v0, 1);
        graphicsMan->state++;
        break;
    case 2:
        ov21_021DE4D4(v3, v2, v0, graphicsMan->heapID);

        if (ov21_021DE0C4(v3, v2, v0, 1)) {
            graphicsMan->state++;
        }
        break;
    case 3:
        ov21_021DE4D4(v3, v2, v0, graphicsMan->heapID);
        PokedexGraphics_SetStaticCursorSize(&(*v2)->cursorGraphics, 0);
        return 1;
    default:
        break;
    }

    return 0;
}

int ov21_021DDF80(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021DDDA4 *v0 = data;
    const UnkStruct_ov21_021DDE4C *v1 = dataMan->pageData;
    PokedexGraphicData **v2 = graphics;
    UnkStruct_ov21_021DDEC8 *v3 = graphicsMan->pageGraphics;

    ov21_021DE49C(v3, v0, v1);
    ov21_021DE630(v2, v1, v0);
    ov21_021DE4D4(v3, v2, v0, graphicsMan->heapID);

    return 0;
}

int ov21_021DDFB4(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021DDDA4 *v0 = data;
    const UnkStruct_ov21_021DDE4C *v1 = dataMan->pageData;
    PokedexGraphicData **v2 = graphics;
    UnkStruct_ov21_021DDEC8 *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        PokedexGraphics_SetStaticCursorSize(&(*v2)->cursorGraphics, 1);
        ov21_021DE058(v3, v2, v0, 0);
        graphicsMan->state++;
        break;
    case 1:
        if (ov21_021DE0C4(v3, v2, v0, 0)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        ov21_021DE128(v3, v2, graphicsMan->heapID);
        graphicsMan->state++;
        break;
    case 3:
        Heap_Free(v3->unk_14);
        Heap_Free(graphicsMan->pageGraphics);
        graphicsMan->state++;
        break;
    case 4:
        return 1;
    default:
        break;
    }

    return 0;
}

void ov21_021DE040(UnkStruct_ov21_021DDEC8 *param0)
{
    Sprite_SetExplicitOAMMode(param0->unk_00, GX_OAM_MODE_XLU);
}

void ov21_021DE04C(UnkStruct_ov21_021DDEC8 *param0)
{
    Sprite_SetExplicitOAMMode(param0->unk_00, GX_OAM_MODE_NORMAL);
}

void ov21_021DE058(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, BOOL param3);

BOOL ov21_021DE0C4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, BOOL param3);

void ov21_021DE100(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021DE128(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2);

void ov21_021DE13C(PokedexGraphicData **param0, enum HeapID heapID);

void ov21_021DE1A4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2);

void ov21_021DE224(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1);

void ov21_021DE258(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, int param2);

void ov21_021DE2E0(UnkStruct_ov21_021DDEC8 *param0);

void ov21_021DE2EC(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1, enum HeapID heapID);

void ov21_021DE334(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);

void ov21_021DE358(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);

void ov21_021DE3D0(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);

void ov21_021DE44C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021DE484(UnkStruct_ov21_021DDE4C *param0);

void ov21_021DE49C(UnkStruct_ov21_021DDEC8 *param0, const UnkStruct_ov21_021DDDA4 *param1, const UnkStruct_ov21_021DDE4C *param2);

void ov21_021DE4D4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, enum HeapID heapID);

void ov21_021DE5A4(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1);

int ov21_021DE5DC(int param0);

void ov21_021DE630(PokedexGraphicData **param0, const UnkStruct_ov21_021DDE4C *param1, const UnkStruct_ov21_021DDDA4 *param2);
