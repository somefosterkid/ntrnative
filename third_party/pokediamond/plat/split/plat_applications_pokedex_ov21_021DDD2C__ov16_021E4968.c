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

void ov21_021DE484(UnkStruct_ov21_021DDE4C *param0)
{
    TouchScreenActions_Free(param0->unk_10);
    Heap_Free(param0->unk_14);
    param0->unk_14 = NULL;
}

void ov21_021DE49C(UnkStruct_ov21_021DDEC8 *param0, const UnkStruct_ov21_021DDDA4 *param1, const UnkStruct_ov21_021DDE4C *param2)
{
    VecFx32 v0;

    v0.x = param2->unk_00 << FX32_SHIFT;
    v0.y = param2->unk_04 << FX32_SHIFT;
    v0.y += (192 << FX32_SHIFT);

    Sprite_SetPosition(param0->unk_00, &v0);
    Sprite_SetAnim(param0->unk_00, ov21_021DCA28(param1->unk_00));
}

void ov21_021DE4D4(UnkStruct_ov21_021DDEC8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021DDDA4 *param2, enum HeapID heapID)
{
    int v0;
    int v1 = 0;
    BOOL v2;

    v0 = ov21_021DCA28(param2->unk_00);

    if ((param0->unk_18 != v0) || (param0->unk_14 == NULL) || (param0->unk_1C != param0->unk_18)) {
        if (param0->unk_1C != v0) {
            param0->unk_18 = param0->unk_1C;
            param0->unk_24 = 0;
        }

        switch (param0->unk_24) {
        case 0:
            param0->unk_1C = v0;

            if (param0->unk_14) {
                Heap_Free(param0->unk_14);
            }

            param0->unk_14 = PokedexGraphics_GetGraphicNarcPaletteData(*param1, area_morning_NCLR + param0->unk_18, &param0->unk_20, heapID);
            param0->unk_28 = 0;

            if (param0->unk_18 > v0) {
                v1 = 1;
            } else {
                v1 = 2;
            }

            param0->unk_24++;
            break;
        case 1:
            if (param0->unk_14) {
                Heap_Free(param0->unk_14);
            }

            param0->unk_14 = PokedexGraphics_GetGraphicNarcPaletteData(*param1, area_morning_NCLR + param0->unk_1C, &param0->unk_20, heapID);
            param0->unk_28 = 0;

            if (param0->unk_18 < param0->unk_1C) {
                v1 = 1;
            } else {
                v1 = 2;
            }

            param0->unk_24++;
            break;
        case 2:
            v1 = 0;
            param0->unk_24 = 0;
            param0->unk_18 = param0->unk_1C;
            break;
        }

        v2 = VramTransfer_Request(NNS_GFD_DST_2D_BG_PLTT_SUB, 2 * 32, &((u8 *)(param0->unk_20->pRawData))[(v1 * 32)], 32);
        GF_ASSERT(v2);
    }
}

void ov21_021DE5A4(UnkStruct_ov21_021DDE4C *param0, UnkStruct_ov21_021DDDA4 *param1)
{
    int v0 = ov21_021DCA28(param1->unk_00);

    switch (v0) {
    case 0:
        param0->unk_00 = 32;
        param0->unk_04 = 128;
        break;
    case 1:
        param0->unk_00 = 128;
        param0->unk_04 = 96;
        break;
    case 2:
        param0->unk_00 = 224;
        param0->unk_04 = 128;
        break;
    }
}

int ov21_021DE5DC(int param0)
{
    int v0;
    int v1;

    if ((param0 < 40) || ((256 - 40) < param0)) {
        return 48;
    }

    param0 -= 40;

    v0 = ((180 * 0xffff) / 360) * param0;
    v0 = v0 / (256 - (40 * 2));
    v1 = FX_Mul(FX_SinIdx((u16)v0), 48 << FX32_SHIFT);
    v1 >>= FX32_SHIFT;
    v1 = 48 - v1;

    return v1;
}

void ov21_021DE630(PokedexGraphicData **param0, const UnkStruct_ov21_021DDE4C *param1, const UnkStruct_ov21_021DDDA4 *param2);
