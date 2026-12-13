#include "applications/pokedex/ov21_021E68F4.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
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
#include "vram_transfer.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    int unk_04;
    PokedexSortData *unk_08;
    PokedexScreenManager *unk_0C;
} UnkStruct_ov21_021E6A20;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E6E04;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E6E04 unk_08;
    int unk_10[2];
} UnkStruct_ov21_021E6DAC;

typedef struct {
    Sprite *unk_00[2];
    PokedexTextData *unk_08[2];
    SpriteResource *unk_10[4];
    Sprite *unk_20[4];
    int unk_30[2];
    void *unk_38[2];
} UnkStruct_ov21_021E6C60;

UnkStruct_ov21_021E6A20 *ov21_021E696C(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E69B0(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E69D8(enum HeapID heapID, PokedexApp *param1);
void ov21_021E6A20(UnkStruct_ov21_021E6A20 *param0);
void ov21_021E6A34(PokedexGraphicData **param0);
void ov21_021E6A48(UnkStruct_ov21_021D4660 *param0);
int ov21_021E6A68(void);
int ov21_021E6A6C(PokedexDataManager *dataMan, void *data);
int ov21_021E6AB8(PokedexDataManager *dataMan, void *data);
int ov21_021E6B0C(PokedexDataManager *dataMan, void *data);
int ov21_021E6B20(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E6BA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E6BD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021E6C60(UnkStruct_ov21_021E6C60 *param0);
void ov21_021E6C88(UnkStruct_ov21_021E6C60 *param0);
void ov21_021E6CB0(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);
BOOL ov21_021E6D1C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);
void ov21_021E6D58(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1, enum HeapID heapID);
void ov21_021E6DAC(UnkStruct_ov21_021E6DAC *param0);
void ov21_021E6DBC(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1);
void ov21_021E6DEC(UnkStruct_ov21_021E6DAC *param0);
void ov21_021E6E04(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021E727C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);
void ov21_021E728C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6DAC *param2, int param3);
void ov21_021E72E8(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1);
void ov21_021E732C(PokedexGraphicData **param0, const UnkStruct_ov21_021E6A20 *param1);
void ov21_021E7368(PokedexGraphicData **param0, int param1, int param2, int param3, int param4);
void ov21_021E6E64(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E6E94(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E6EF0(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021E6F58(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E6FD8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1);
void ov21_021E700C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E70BC(UnkStruct_ov21_021E6C60 *param0);
void ov21_021E70D4(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E71B8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1);

void ov21_021E68F4(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E6954(PokedexScreenManager *param0);

UnkStruct_ov21_021E6A20 *ov21_021E696C(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E69B0(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E69D8(enum HeapID heapID, PokedexApp *param1);

void ov21_021E6A20(UnkStruct_ov21_021E6A20 *param0);

void ov21_021E6A34(PokedexGraphicData **param0);

void ov21_021E6A48(UnkStruct_ov21_021D4660 *param0);

int ov21_021E6A68(void);

int ov21_021E6A6C(PokedexDataManager *dataMan, void *data);

int ov21_021E6AB8(PokedexDataManager *dataMan, void *data);

int ov21_021E6B0C(PokedexDataManager *dataMan, void *data);

int ov21_021E6B20(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E6BA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E6BD8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E6C60(UnkStruct_ov21_021E6C60 *param0);

void ov21_021E6C88(UnkStruct_ov21_021E6C60 *param0);

void ov21_021E6CB0(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);

BOOL ov21_021E6D1C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6A20 *param2, BOOL param3);

void ov21_021E6D58(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1, enum HeapID heapID);

void ov21_021E6DAC(UnkStruct_ov21_021E6DAC *param0);

void ov21_021E6DBC(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1);

void ov21_021E6DEC(UnkStruct_ov21_021E6DAC *param0);

void ov21_021E6E04(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021E6E64(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021E6E94(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021E6EF0(PokedexGraphicData **param0, enum HeapID heapID);

void ov21_021E6F58(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E6FD8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1);

void ov21_021E700C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E70BC(UnkStruct_ov21_021E6C60 *param0);

void ov21_021E70D4(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E71B8(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1);

void ov21_021E71D0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);

void ov21_021E727C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);

void ov21_021E728C(UnkStruct_ov21_021E6C60 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E6DAC *param2, int param3);

void ov21_021E72E8(UnkStruct_ov21_021E6DAC *param0, UnkStruct_ov21_021E6A20 *param1)
{
    if (gSystem.pressedKeys & PAD_BUTTON_A) {
        if (param1->unk_04 == 1) {
            param1->unk_04 = 0;
            *param1->unk_00 |= (1 << 0);
            param0->unk_10[0] = 2;
        } else {
            param1->unk_04 = 1;
            *param1->unk_00 |= (1 << 1);
            param0->unk_10[1] = 2;
        }

        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
    }
}

void ov21_021E732C(PokedexGraphicData **param0, const UnkStruct_ov21_021E6A20 *param1)
{
    if (ov21_021E33BC(param1->unk_0C) == 1) {
        if (param1->unk_04 == 0) {
            ov21_021E7368(param0, 188, 120, 104, 96);
        } else {
            ov21_021E7368(param0, 68, 120, 104, 96);
        }
    }
}

void ov21_021E7368(PokedexGraphicData **param0, int param1, int param2, int param3, int param4);
