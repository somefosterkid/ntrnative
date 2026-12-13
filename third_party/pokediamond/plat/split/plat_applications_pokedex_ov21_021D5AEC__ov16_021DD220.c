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

void ov21_021D6CA4(Sprite *param0, int *param1, int *param2)
{
    const VecFx32 *v0 = Sprite_GetPosition(param0);

    *param1 = v0->x >> FX32_SHIFT;
    *param2 = v0->y >> FX32_SHIFT;
    *param1 -= (128 / 2);
    *param2 -= (16 / 2);
}

void ov21_021D6CC8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3)
{
    int v0;
    int v1;
    int v2;
    int v3;
    int v4;

    v0 = PokedexSort_CurrentDisplayIndex(param2->unk_04);
    v1 = PokedexSort_NumDisplayed(param2->unk_04);

    switch (param2->unk_08) {
    case 1:
        v2 = param0->unk_24 + 9 - 1;
        v3 = v0 + 4;
        break;
    case 2:
        v2 = param0->unk_24;
        v3 = v0 - 4;
        break;
    default:
        break;
    }

    if (param2->unk_08 == 0) {
        ov21_021D67EC(param0, param1, param2, param3);
    } else {
        v2 %= 9;

        if ((v3 < v1) && (v3 >= 0)) {
            v4 = PokedexSort_DisplayIndexToStatusIndex(param2->unk_04, v3);

            if (v4 != (NATIONAL_DEX_COUNT + 1)) {
                ov21_021D6D78(param0, param1, param2, param3, v2, v4);
            } else {
                ov21_021D6DF4(param0, param1, param3, v2, v3 + 1);
            }
        } else {
            if (param0->unk_28[v2]) {
                PokedexTextManager_FreeTextData(param0->unk_28[v2]);
                param0->unk_28[v2] = NULL;
            }
        }
    }
}

void ov21_021D6D78(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3, int param4, int dexIndex)
{
    PokedexDisplayBox displayBox;
    Window *v1;
    const SpeciesCaughtStatus *pokeCaughtStatus = PokedexSort_StatusIndexToCaughtStatus(param2->unk_04, dexIndex);
    GF_ASSERT(pokeCaughtStatus);

    displayBox.textMan = param1->textMan;
    displayBox.paletteProxy = param0->unk_90.paletteProxy;
    displayBox.sprite = NULL;
    displayBox.x = 0;
    displayBox.y = 0;
    displayBox.spriteResourcePriority = 2;
    displayBox.spriteListPriority = 0;
    displayBox.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    displayBox.heapID = param3;

    v1 = PokedexMain_DisplayNameNumber(param1, param2->unk_04, param3, pokeCaughtStatus->species);

    if (param0->unk_28[param4]) {
        PokedexTextManager_FreeTextData(param0->unk_28[param4]);
    }

    displayBox.window = v1;
    param0->unk_28[param4] = PokedexTextManager_NextTextDataNew(&displayBox, param0->unk_4C);

    PokedexTextManager_FreeWindow(v1);
}

void ov21_021D6DF4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3, int param4);

void ov21_021D6ED0(UnkStruct_ov21_021D71A8 *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6F20(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2);

void ov21_021D6F64(PokedexGraphicData *param0, const UnkStruct_ov21_021D5B68 *param1);

void ov21_021D6F74(const UnkStruct_ov21_021D5B68 *param0);

void ov21_021D6FB4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

BOOL ov21_021D7044(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

void ov21_021D7094(PokedexGraphicData **param0, const UnkStruct_ov21_021D5B68 *param1, BOOL param2);

int ov21_021D70C0(PokedexGraphicData *param0, enum HeapID heapID);

void ov21_021D70E8(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D7124(UnkStruct_ov21_021D71A8 *param0);

void ov21_021D7160(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, int param3);

void ov21_021D71A8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

BOOL ov21_021D71E4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

void ov21_021D7248(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

BOOL ov21_021D72D4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021D5B68 *param2, BOOL param3);

void ov21_021D7394(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

BOOL ov21_021D73C8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

void ov21_021D73F0(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

BOOL ov21_021D7424(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData **param1);

void ov21_021D744C(UnkStruct_ov21_021D5B68 *param0);

void ov21_021D7464(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);

BOOL ov21_021D747C(UnkStruct_ov21_021D5B68 *param0);

BOOL ov21_021D74B0(UnkStruct_ov21_021D5B68 *param0, int param1);

void ov21_021D7538(UnkStruct_ov21_021D5B68 *param0, int param1);

void ov21_021D7590(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);

void ov21_021D75DC(UnkStruct_ov21_021D7464 *param0, UnkStruct_ov21_021D5B68 *param1);
