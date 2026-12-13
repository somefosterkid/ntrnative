#include "applications/pokedex/ov21_021D5AEC.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/species_caught_status.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
#include "applications/pokedex/struct_ov21_021E68F4.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "unk_02012744.h"

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    BOOL unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
} UnkStruct_ov21_021D7464;

typedef struct {
    Sprite *unk_00[9];
    int unk_24;
    PokedexTextData *unk_28[9];
    int unk_4C;
    Sprite *unk_50[9];
    Sprite *unk_74;
    fx32 unk_78;
    Sprite *unk_7C;
    SpriteResourceCollection *unk_80[4];
    SpriteResourcesHeader unk_90;
    SpriteResourcesHeader unk_B4;
    void *unk_D8;
    NNSG2dScreenData *unk_DC;
    PokedexLoadingScreen loadingScreen;
    SpriteTransformation unk_104;
    SpriteTransformation unk_124;
    int unk_144;
} UnkStruct_ov21_021D71A8;

UnkStruct_ov21_021D5B68 *ov21_021D5B90(enum HeapID heapID, PokedexApp *param1);
void ov21_021D5BCC(UnkStruct_ov21_021D5B68 *param0);
PokedexGraphicData **ov21_021D5BE0(enum HeapID heapID, PokedexApp *param1);
void ov21_021D5C08(PokedexGraphicData **param0);
UnkStruct_ov21_021D4660 *ov21_021D5C1C(enum HeapID heapID, PokedexScreenManager *param1, PokedexApp *param2);
void ov21_021D5C7C(UnkStruct_ov21_021D4660 *param0);
int ov21_021D5CB4(void);
int ov21_021D5CB8(PokedexDataManager *dataMan, void *data);
int ov21_021D5D04(PokedexDataManager *dataMan, void *data);
int ov21_021D5D34(PokedexDataManager *dataMan, void *data);
int ov21_021D5D48(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D5E2C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021D5EA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021D71A8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
BOOL ov21_021D71E4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
void ov21_021D7248(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
BOOL ov21_021D72D4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
void ov21_021D6FB4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);
BOOL ov21_021D7044(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
void ov21_021D7094(PokedexGraphicData **param0, const UnkStruct_ov21_021D5B68 *param1, BOOL param2);
void ov21_021D7394(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
BOOL ov21_021D73C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
void ov21_021D73F0(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
BOOL ov21_021D7424(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);
void ov21_021D5F7C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);
BOOL ov21_021D601C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);
void ov21_021D5FC4(UnkStruct_ov21_021D5B68 *param0);
void ov21_021D5FD4(UnkStruct_ov21_021D5B68 *param0);
void ov21_021D5F58(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);
void ov21_021D60A4(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);
void ov21_021D60FC(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);
BOOL ov21_021D6108(UnkStruct_ov21_021D5B68 *param0, int param1);
void ov21_021D5F6C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);
void ov21_021D744C(UnkStruct_ov21_021D5B68 *param0);
void ov21_021D7464(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
BOOL ov21_021D747C(UnkStruct_ov21_021D5B68 *param0);
BOOL ov21_021D74B0(UnkStruct_ov21_021D5B68 *param0, int param1);
void ov21_021D7538(UnkStruct_ov21_021D5B68 *param0, int param1);
void ov21_021D7590(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
void ov21_021D75DC(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6C24(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6114(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);
void ov21_021D61D8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1);
void ov21_021D61F4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);
void ov21_021D62E4(PokedexGraphicData *param0, enum HeapID heapID);
void ov21_021D637C(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3);
void ov21_021D63C0(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D63DC(PokedexGraphicData *param0, enum HeapID heapID, int param2, int param3);
void ov21_021D64B0(PokedexGraphicData *param0, enum HeapID heapID, int param2);
void ov21_021D6538(UnkStruct_ov21_021D71A8 *param0, enum HeapID heapID);
void ov21_021D6580(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D65DC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2);
void ov21_021D6744(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2);
void ov21_021D695C(UnkStruct_ov21_021D71A8 *param0);
int ov21_021D70C0(PokedexGraphicData *param0, enum HeapID heapID);
void ov21_021D67EC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);
void ov21_021D6940(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D68C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2);
void ov21_021D70E8(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D7124(UnkStruct_ov21_021D71A8 *param0);
void ov21_021D6994(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D69A0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6ED0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6A58(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6AE4(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6B94(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6BB0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D6C44(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);
void ov21_021D6CC8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);
void ov21_021D6D78(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3, int param4, int dexIndex);
void ov21_021D6DF4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3, int param4);
void ov21_021D6CA4(Sprite *param0, int *param1, int *param2);
fx32 ov21_021D6BF8(fx32 param0, fx32 param1, int param2, int param3);
void ov21_021D6F20(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2);
void ov21_021D6F74(const UnkStruct_ov21_021D5B68 *param0);
void ov21_021D6F64(PokedexGraphicData *param0, const UnkStruct_ov21_021D5B68 *param1);
void ov21_021D7160(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

extern const int Unk_ov21_021E9D14[11];

extern const int Unk_ov21_021E9D40[11];

void ov21_021D5AEC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021D5B50(PokedexScreenManager *param0);

BOOL ov21_021D5B68(const UnkStruct_ov21_021D5B68 *param0);

UnkStruct_ov21_021D5B68 *ov21_021D5B90(enum HeapID heapID, PokedexApp *param1);

void ov21_021D5BCC(UnkStruct_ov21_021D5B68 *param0);

PokedexGraphicData **ov21_021D5BE0(enum HeapID heapID, PokedexApp *param1);

void ov21_021D5C08(PokedexGraphicData **param0);

UnkStruct_ov21_021D4660 *ov21_021D5C1C(enum HeapID heapID, PokedexScreenManager *param1, PokedexApp *param2);

void ov21_021D5C7C(UnkStruct_ov21_021D4660 *param0);

int ov21_021D5CB4(void);

int ov21_021D5CB8(PokedexDataManager *dataMan, void *data);

int ov21_021D5D04(PokedexDataManager *dataMan, void *data);

int ov21_021D5D34(PokedexDataManager *dataMan, void *data);

int ov21_021D5D48(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D5E2C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021D5EA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021D5F58(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);

void ov21_021D5F6C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);

void ov21_021D5F7C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);

void ov21_021D5FC4(UnkStruct_ov21_021D5B68 *param0);

void ov21_021D5FD4(UnkStruct_ov21_021D5B68 *param0);

BOOL ov21_021D601C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);

void ov21_021D60A4(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1);

void ov21_021D60FC(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2);

BOOL ov21_021D6108(UnkStruct_ov21_021D5B68 *param0, int param1);

void ov21_021D6114(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);

void ov21_021D61D8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1);

void ov21_021D61F4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID);

void ov21_021D62E4(PokedexGraphicData *param0, enum HeapID heapID);

void ov21_021D637C(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3);

void ov21_021D63C0(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D63DC(PokedexGraphicData *param0, enum HeapID heapID, int param2, int param3);

void ov21_021D64B0(PokedexGraphicData *param0, enum HeapID heapID, int param2);

void ov21_021D6538(UnkStruct_ov21_021D71A8 *param0, enum HeapID heapID);

void ov21_021D6580(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D65DC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2);

void ov21_021D6744(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, int param2);

void ov21_021D67EC(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

void ov21_021D68C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2);

void ov21_021D6940(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D695C(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D6994(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D69A0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6A58(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6AE4(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6B94(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6BB0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

fx32 ov21_021D6BF8(fx32 param0, fx32 param1, int param2, int param3);

void ov21_021D6C24(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6C44(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

void ov21_021D6CA4(Sprite *param0, int *param1, int *param2);

void ov21_021D6CC8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

void ov21_021D6D78(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3, int param4, int dexIndex);

void ov21_021D6DF4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3, int param4);

void ov21_021D6ED0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    int v0;
    int v1;
    int v2;
    int v3;
    int v4;

    v3 = PokedexSort_CurrentDisplayIndex(param1->unk_04);
    v4 = PokedexSort_NumDisplayed(param1->unk_04);
    v0 = v3 - 4;
    v1 = param0->unk_24;

    for (v2 = 0; v2 < 9; v2++) {
        if ((v0 >= 0) && (v0 < v4)) {
            Sprite_SetDrawFlag(param0->unk_00[v1], TRUE);
        } else {
            Sprite_SetDrawFlag(param0->unk_00[v1], FALSE);
        }

        v1 = (v1 + 1) % 9;
        v0++;
    }
}

void ov21_021D6F20(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2)
{
    fx32 v0;
    int v1;
    PokemonSprite *v2;

    v0 = FX_Mul(31 << FX32_SHIFT, ((64 * 10) - param2->unk_0C) << FX32_SHIFT);
    v0 = FX_Div(v0, (64 * 10) << FX32_SHIFT);
    v1 = v0 >> FX32_SHIFT;
    v2 = PokemonGraphics_GetPokemonChar(param1);

    PokemonSprite_SetAttribute(v2, MON_SPRITE_ALPHA, v1);
}

void ov21_021D6F64(PokedexGraphicData *param0, const UnkStruct_ov21_021D5B68 *param1)
{
    PokemonSprite *v0 = PokemonGraphics_GetPokemonChar(param0);
    PokemonSprite_SetAttribute(v0, MON_SPRITE_ALPHA, 31);
}

void ov21_021D6F74(const UnkStruct_ov21_021D5B68 *param0)
{
    fx32 v0;
    int v1;

    v0 = FX_Mul(16 << FX32_SHIFT, ((64 * 10) - param0->unk_0C) << FX32_SHIFT);
    v0 = FX_Div(v0, (64 * 10) << FX32_SHIFT);
    v1 = v0 >> FX32_SHIFT;

    G2_ChangeBlendAlpha(v1, 16 - v1);
}

void ov21_021D6FB4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3)
{
    int v0, v1;
    int v2, v3;
    int v4;

    Sound_PlayEffect(SEQ_SE_DP_BUTTON01_sseq);

    if (param2->unk_10 == 0) {
        if (param3) {
            v0 = 0;
            v2 = 0;
            v1 = 3;
            v3 = 14;
            v4 = 4;

            Bg_SetOffset((*param1)->bgConfig, 1, 3, 192);
        } else {
            v0 = 3;
            v2 = 14;
            v1 = 0;
            v3 = 0;
            v4 = 4;
        }
    } else {
        if (param3) {
            v0 = 12;
            v2 = 20;
            v1 = 3;
            v3 = 14;
            v4 = 4;
        } else {
            v0 = 3;
            v2 = 14;
            v1 = 12;
            v3 = 20;
            v4 = 4;
        }
    }

    PokedexMain_SetLoadingScreenParams(&param0->loadingScreen, (*param1)->bgConfig, 2, param0->unk_DC, v0, v1, v2, v3, v4);
}

BOOL ov21_021D7044(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1)
{
    BOOL moveComplete = PokedexMain_LoadingScreenMove(&param0->loadingScreen);

    if (moveComplete == FALSE) {
        int bottomPos = (param0->loadingScreen.bottomDist * (param0->loadingScreen.counter - 1)) / param0->loadingScreen.duration;
        bottomPos += param0->loadingScreen.bottomStart;
        bottomPos *= 8;
        bottomPos = bottomPos - (14 * 8);

        if (bottomPos < -48) {
            bottomPos = -48;
        }

        Bg_ScheduleScroll((*param1)->bgConfig, 1, 3, bottomPos);
    }

    return moveComplete;
}

void ov21_021D7094(PokedexGraphicData **param0, const UnkStruct_ov21_021D5B68 *param1, BOOL param2)
{
    if (param1->unk_10 == 0) {
        if (param2 == 0) {
            Bg_SetOffset((*param0)->bgConfig, 1, 3, 0);
        }
    }

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
}

int ov21_021D70C0(PokedexGraphicData *param0, enum HeapID heapID)
{
    Window *v0;
    int v1;

    v0 = PokedexTextManager_NewWindow(param0->textMan, 15, 2);
    v1 = sub_02012898(v0, NNS_G2D_VRAM_TYPE_2DMAIN, heapID);

    PokedexTextManager_FreeWindow(v0);

    return v1;
}

void ov21_021D70E8(UnkStruct_ov21_021D71A8 *param0)
{
    int v0;

    Sprite_SetExplicitOAMMode(param0->unk_74, GX_OAM_MODE_XLU);

    for (v0 = 0; v0 < 9; v0++) {
        Sprite_SetExplicitOAMMode(param0->unk_00[v0], GX_OAM_MODE_XLU);
        Sprite_SetExplicitOAMMode(param0->unk_50[v0], GX_OAM_MODE_XLU);

        if (param0->unk_28[v0]) {
            sub_02012AF0(param0->unk_28[v0]->fontOAM, GX_OAM_MODE_XLU);
        }
    }
}

void ov21_021D7124(UnkStruct_ov21_021D71A8 *param0)
{
    int v0;

    Sprite_SetExplicitOAMMode(param0->unk_74, GX_OAM_MODE_NORMAL);

    for (v0 = 0; v0 < 9; v0++) {
        Sprite_SetExplicitOAMMode(param0->unk_00[v0], GX_OAM_MODE_NORMAL);
        Sprite_SetExplicitOAMMode(param0->unk_50[v0], GX_OAM_MODE_NORMAL);

        if (param0->unk_28[v0]) {
            sub_02012AF0(param0->unk_28[v0]->fontOAM, GX_OAM_MODE_NORMAL);
        }
    }
}

void ov21_021D7160(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3)
{
    const VecFx32 *v0;
    int v1 = (param0->unk_24 + 4) % 9;
    v0 = Sprite_GetPosition(param0->unk_00[v1]);

    PokedexMain_EntryNameNumber(param1, param2->unk_04, param3, PokedexSort_CurrentStatusIndex(param2->unk_04), v0->x, v0->y);
    PokedexGraphics_SetSpeciesLabelPriority(param1, 0);
}

void ov21_021D71A8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3)
{
    ov21_021D6FB4(param0, param1, param2, param3);

    if (param2->unk_10 != 1) {
        if (param3) {
            BrightnessController_StartTransition(4, 0, -16, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD), BRIGHTNESS_MAIN_SCREEN);
        } else {
            BrightnessController_StartTransition(4, -16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD), BRIGHTNESS_MAIN_SCREEN);
        }
    }
}

BOOL ov21_021D71E4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3)
{
    BOOL v0[2];

    v0[0] = ov21_021D7044(param0, param1);

    if (param2->unk_10 != 1) {
        v0[1] = BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN);
    } else {
        v0[1] = 1;
    }

    if ((v0[0] == 1) && (v0[1] == 1)) {
        if (param2->unk_10 != 1) {
            if (param3 == 0) {
                BrightnessController_SetScreenBrightness(-16, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD), BRIGHTNESS_MAIN_SCREEN);
                Window_FillTilemap(&(*param1)->window, 0);
                Bg_ClearTilemap((*param1)->bgConfig, 1);
            }
        }

        ov21_021D7094(param1, param2, param3);

        return 1;
    }

    return 0;
}

void ov21_021D7248(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3)
{
    ov21_021D70E8(param0);
    ov21_021D6FB4(param0, param1, param2, param3);

    if (param3 == 0) {
        ov21_021D7394(param0, param1);
        ov21_021D73F0(param0, param1);
    }

    if (param2->unk_10 != 1) {
        if (param3) {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendMain, 4, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), GX_BLEND_PLANEMASK_BG3, 0);
        } else {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendMain, 4, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), GX_BLEND_PLANEMASK_BG3, 0);
        }
    }
}

BOOL ov21_021D72D4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3)
{
    BOOL v0[4];
    int v1;

    v0[0] = ov21_021D7044(param0, param1);

    if (param2->unk_10 != 1) {
        v0[1] = PokedexGraphics_TakeBlendTransitionStep(&(*param1)->blendMain);
    }

    if (param3 == 0) {
        v0[2] = ov21_021D73C8(param0, param1);
        v0[3] = ov21_021D7424(param0, param1);
    } else {
        v0[2] = 1;
        v0[3] = 1;
    }

    for (v1 = 0; v1 < 4; v1++) {
        if (v0[v1] == 0) {
            break;
        }
    }

    if (v1 == 4) {
        if (param3 == 0) {
            if (param2->unk_10 != 1) {
                G2_SetBlendBrightnessExt((GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), GX_BLEND_PLANEMASK_BG3, 0, 0, -16);
                Window_FillTilemap(&(*param1)->window, 0);
                Bg_ClearTilemap((*param1)->bgConfig, 1);
            }
        } else {
            ov21_021D7124(param0);
            PokedexGraphics_SetPokedexSpeciesLabelDraw(*param1, 0);
            PokedexGraphics_SetSpeciesLabelGXOamMode(*param1, GX_OAM_MODE_NORMAL);
        }

        ov21_021D7094(param1, param2, param3);

        return 1;
    }

    return 0;
}

void ov21_021D7394(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1)
{
    PokedexGraphics_InitTransformation(&param0->unk_104, 56, 48, 80, 72, 4);
    PokemonGraphics_SetCharCenterXY(*param1, param0->unk_104.currentX, param0->unk_104.currentY);
}

BOOL ov21_021D73C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1)
{
    BOOL v0 = PokedexGraphics_TakeTransformStep(&param0->unk_104);
    PokemonGraphics_SetCharCenterXY(*param1, param0->unk_104.currentX, param0->unk_104.currentY);

    return v0;
}

void ov21_021D73F0(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1)
{
    PokedexGraphics_InitTransformation(&param0->unk_124, 170, 172, 82, 32, 4);
    ov21_021D1848(*param1, param0->unk_124.currentX, param0->unk_124.currentY);
}

BOOL ov21_021D7424(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1)
{
    BOOL v0 = PokedexGraphics_TakeTransformStep(&param0->unk_124);
    ov21_021D1848(*param1, param0->unk_124.currentX, param0->unk_124.currentY);

    return v0;
}

void ov21_021D744C(UnkStruct_ov21_021D5B68 *param0)
{
    *param0->unk_00 |= (1 << 2);
    param0->unk_10 = 0;
    param0->unk_14 = 0;
    param0->unk_20 = 2;
}

void ov21_021D7464(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1)
{
    *param1->unk_00 |= (1 << 1);
    param1->unk_10 = 0;
    param1->unk_14 = 1;
    param1->unk_0C = 0;
    param1->unk_20 = 2;
}

BOOL ov21_021D747C(UnkStruct_ov21_021D5B68 *param0)
{
    if (param0->unk_04->unk_1740 == 0) {
        *param0->unk_00 |= (1 << 0);
        param0->unk_10 = 0;
        param0->unk_14 = 0;
        param0->unk_20 = 2;
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return 1;
    }

    return 0;
}

BOOL ov21_021D74B0(UnkStruct_ov21_021D5B68 *param0, int param1)
{
    int v0;

    if (param0->unk_04->unk_1740 == 1) {
        return 0;
    }

    v0 = PokedexSort_IsNationalDex(param0->unk_04);

    if (v0 == 0) {
        v0 = 1;
    } else {
        v0 = 0;
    }

    if (ov21_021D36A4(param0->unk_04, v0)) {
        ov21_021D36C0(param0->unk_04, v0);
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        PokedexSort_SortUnfiltered(param0->unk_04, 0, 0, 0, 0, 0, v0, param1);
        PokedexSort_SetCurrentStatusIndex(param0->unk_04, 0);

        param0->unk_0C = 0;
        *param0->unk_00 |= (1 << 4);
        param0->unk_10 = 0;
        param0->unk_14 = 0;
        param0->unk_20 = 2;
        param0->unk_1C = 0;

        return 1;
    }

    return 0;
}

void ov21_021D7538(UnkStruct_ov21_021D5B68 *param0, int param1)
{
    u32 species = PokedexSort_CurrentSpecies(param0->unk_04);

    PokedexSort_SortUnfiltered(param0->unk_04, 0, 0, 0, 0, 0, PokedexSort_IsNationalDex(param0->unk_04), param1);
    (*param0->unk_00) |= (1 << 4);

    PokedexSort_SetCurrentStatusIndexWithSpecies(param0->unk_04, species);

    param0->unk_0C = 0;
    param0->unk_04->unk_1740 = 0;
    param0->unk_10 = 0;
    param0->unk_14 = 0;
    param0->unk_08 = 0;
    param0->unk_20 = 2;
    param0->unk_1C = 0;
}

void ov21_021D7590(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1)
{
    param0->unk_18--;

    if (param0->unk_18 >= 0) {
        if (ov21_021D6108(param1, param0->unk_1C)) {
            ov21_021D60FC(param1, param0, param0->unk_20);
            param1->unk_20 = 1;
            Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
        } else {
            param0->unk_18 = 0;
        }
    } else {
        ov21_021D5F58(param1, param0);
        param0->unk_14 = 0;
        param1->unk_20 = 0;
    }
}

void ov21_021D75DC(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1)
{
    if (gSystem.heldKeys & PAD_KEY_UP) {
        if (ov21_021D6108(param1, -1)) {
            ov21_021D60FC(param1, param0, 2);
            param1->unk_20 = 1;
            Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
        } else {
            ov21_021D5F58(param1, param0);
            param1->unk_20 = 0;
        }

        return;
    }

    if (gSystem.heldKeys & PAD_KEY_DOWN) {
        if (ov21_021D6108(param1, 1)) {
            ov21_021D60FC(param1, param0, 1);
            param1->unk_20 = 1;
            Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
        } else {
            ov21_021D5F58(param1, param0);
            param1->unk_20 = 0;
        }

        return;
    }

    if (gSystem.pressedKeys & PAD_KEY_LEFT) {
        param0->unk_14 = 1;
        param0->unk_18 = 5;
        param0->unk_1C = -1;
        param0->unk_20 = 2;
        ov21_021D5F6C(param1, param0);
        return;
    }

    if (gSystem.pressedKeys & PAD_KEY_RIGHT) {
        param0->unk_14 = 1;
        param0->unk_18 = 5;
        param0->unk_1C = 1;
        param0->unk_20 = 1;
        ov21_021D5F6C(param1, param0);
        return;
    }

    if (param1->unk_20 == 1) {
        ov21_021D5F58(param1, param0);
        param1->unk_20 = 0;
    }
}
