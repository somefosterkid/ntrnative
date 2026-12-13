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

void ov21_021D5AEC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID)
{
    UnkStruct_ov21_021D5B68 *v0;
    PokedexGraphicData **v1;
    UnkStruct_ov21_021D4660 *v2;

    v0 = ov21_021D5B90(heapID, param1);
    v1 = ov21_021D5BE0(heapID, param1);
    v2 = ov21_021D5C1C(heapID, param0, param1);

    param0->pageData = v0;
    param0->pageGraphics = v1;
    param0->screenStates = v2;
    param0->numStates = ov21_021D5CB4();

    param0->dataFunc[0] = ov21_021D5CB8;
    param0->dataFunc[1] = ov21_021D5D04;
    param0->dataFunc[2] = ov21_021D5D34;
    param0->graphicsFunc[0] = ov21_021D5D48;
    param0->graphicsFunc[1] = ov21_021D5E2C;
    param0->graphicsFunc[2] = ov21_021D5EA8;
}

void ov21_021D5B50(PokedexScreenManager *param0)
{
    ov21_021D5BCC(param0->pageData);
    ov21_021D5C08(param0->pageGraphics);
    ov21_021D5C7C(param0->screenStates);
}

BOOL ov21_021D5B68(const UnkStruct_ov21_021D5B68 *param0)
{
    if ((param0->unk_24 == 1) || (param0->unk_28 == 1) || (param0->unk_2C == 1) || (param0->unk_30 == 1) || (param0->unk_34 == 1)) {
        return 0;
    }

    return 1;
}

UnkStruct_ov21_021D5B68 *ov21_021D5B90(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021D5B68 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021D5B68));
    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021D5B68));

    v0->unk_00 = ov21_021D138C(param1);
    v0->unk_04 = PokedexMain_GetSortData(param1);
    v0->unk_10 = 0;
    v0->unk_14 = 0;
    v0->unk_1C = 1;

    return v0;
}

void ov21_021D5BCC(UnkStruct_ov21_021D5B68 *param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

PokedexGraphicData **ov21_021D5BE0(enum HeapID heapID, PokedexApp *param1)
{
    PokedexGraphicData **v0 = Heap_Alloc(heapID, sizeof(PokedexGraphicData **));

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(PokedexGraphicData **));

    *v0 = PokedexMain_GetGraphicData(param1);

    return v0;
}

void ov21_021D5C08(PokedexGraphicData **param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

UnkStruct_ov21_021D4660 *ov21_021D5C1C(enum HeapID heapID, PokedexScreenManager *param1, PokedexApp *param2)
{
    UnkStruct_ov21_021D4660 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021D4660) * ov21_021D5CB4());
    ov21_021D467C(heapID, &v0[0], param2, (1 << 0));
    ov21_021D475C(heapID, &v0[1], param2, (1 << 1));
    ov21_021D4704(heapID, &v0[2], param2, (1 << 2));
    ov21_021D4878(&v0[3], param2, heapID, (1 << 3));
    ov21_021D47F0(heapID, &v0[4], param2, (1 << 4));

    return v0;
}

void ov21_021D5C7C(UnkStruct_ov21_021D4660 *param0)
{
    GF_ASSERT(param0);

    ov21_021D4660(&param0[0]);
    ov21_021D4660(&param0[1]);
    ov21_021D4660(&param0[2]);
    ov21_021D4660(&param0[3]);
    ov21_021D4660(&param0[4]);

    Heap_Free(param0);
}

int ov21_021D5CB4(void)
{
    return 5;
}

int ov21_021D5CB8(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021D5B68 *v0 = data;

    dataMan->pageData = Heap_Alloc(dataMan->heapID, sizeof(UnkStruct_ov21_021D7464));

    GF_ASSERT(dataMan->pageData);
    memset(dataMan->pageData, 0, sizeof(UnkStruct_ov21_021D7464));

    ov21_021D5F58(v0, dataMan->pageData);
    PokedexSort_UpdateCurrentValues(v0->unk_04);

    v0->unk_1C = 1;
    v0->unk_20 = 0;

    if (v0->unk_18 == 1) {
        v0->unk_10 = 1;
    }

    ov21_021D5FC4(v0);

    return 1;
}

int ov21_021D5D04(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021D5B68 *v0 = data;
    UnkStruct_ov21_021D7464 *v1 = dataMan->pageData;

    if (dataMan->exit == 1) {
        return 1;
    }

    if (dataMan->state == 0) {
        v0->unk_18 = 0;
        dataMan->state = 1;
    } else {
        ov21_021D5F7C(v0, v1, dataMan->heapID);
    }

    return 0;
}

int ov21_021D5D34(PokedexDataManager *dataMan, void *data)
{
    Heap_Free(dataMan->pageData);
    dataMan->pageData = NULL;

    return 1;
}

int ov21_021D5D48(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    PokedexGraphicData **v0 = graphics;
    const UnkStruct_ov21_021D5B68 *v1 = data;
    const UnkStruct_ov21_021D7464 *v2 = dataMan->pageData;
    UnkStruct_ov21_021D71A8 *v3 = graphicsMan->pageGraphics;
    BOOL v4;

    switch (graphicsMan->state) {
    case 0:
        v3 = Heap_Alloc(graphicsMan->heapID, sizeof(UnkStruct_ov21_021D71A8));
        GF_ASSERT(v3);
        graphicsMan->pageGraphics = v3;
        ov21_021D6C24(v3, v1);
        ov21_021D68C8(v3, *v0, v1);
        graphicsMan->state++;
        break;
    case 1:
        if (v1->unk_04->unk_1740 == 0) {
            ov21_021D6114(v3, *v0, v1, graphicsMan->heapID);
        } else {
            ov21_021D61F4(v3, *v0, v1, graphicsMan->heapID);
        }

        if (v1->unk_14) {
            ov21_021D7248(v3, v0, v1, 1);
        } else {
            ov21_021D71A8(v3, v0, v1, 1);
        }

        graphicsMan->state++;
        break;
    case 2:
        if (v1->unk_14) {
            v4 = ov21_021D72D4(v3, v0, v1, 1);
        } else {
            v4 = ov21_021D71E4(v3, v0, v1, 1);
        }

        if (v4) {
            graphicsMan->state++;
        }
        break;
    case 3:
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0, GX_BLEND_PLANEMASK_BG3, 0, 16);
        return 1;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return 0;
}

int ov21_021D5E2C(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    PokedexGraphicData **v0 = graphics;
    const UnkStruct_ov21_021D5B68 *v1 = data;
    const UnkStruct_ov21_021D7464 *v2 = dataMan->pageData;
    UnkStruct_ov21_021D71A8 *v3 = graphicsMan->pageGraphics;
    int v4;

    if (v1->unk_1C == 0) {
        return 0;
    }

    v4 = PokedexSort_CurrentDisplayIndex(v1->unk_04);

    if (v3->unk_144 != v4) {
        v3->unk_144 = v4;
        ov21_021D6A58(v3, v1);
        ov21_021D6CC8(v3, *v0, v1, graphicsMan->heapID);
        ov21_021D68C8(v3, *v0, v1);
    }

    ov21_021D69A0(v3, v1);
    ov21_021D6AE4(v3, v1);
    ov21_021D6BB0(v3, v1);
    ov21_021D6C44(v3, *v0, v1, graphicsMan->heapID);
    ov21_021D6F20(v3, *v0, v1);
    ov21_021D6F74(v1);

    return 0;
}

int ov21_021D5EA8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    PokedexGraphicData **v0 = graphics;
    const UnkStruct_ov21_021D5B68 *v1 = data;
    const UnkStruct_ov21_021D7464 *v2 = dataMan->pageData;
    UnkStruct_ov21_021D71A8 *v3 = graphicsMan->pageGraphics;
    BOOL v4;

    switch (graphicsMan->state) {
    case 0:
        G2_BlendNone();

        if (v1->unk_14) {
            ov21_021D7160(v3, *v0, v1, graphicsMan->heapID);
            ov21_021D6F64(*v0, v1);
            ov21_021D7248(v3, v0, v1, 0);
        } else {
            ov21_021D71A8(v3, v0, v1, 0);
        }

        graphicsMan->state++;
        break;
    case 1:
        if (v1->unk_14) {
            v4 = ov21_021D72D4(v3, v0, v1, 0);
        } else {
            v4 = ov21_021D71E4(v3, v0, v1, 0);
        }

        if (v4) {
            graphicsMan->state++;
        }
        break;
    case 2:
        ov21_021D61D8(v3, *v0);
        Heap_Free(v3);
        graphicsMan->state++;
        break;
    case 3:
        return 1;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return 0;
}

void ov21_021D5F58(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1)
{
    param0->unk_08 = 0;
    param1->unk_00 = 0;
    param1->unk_04 = 60;
    param1->unk_08 = 4;
    param1->unk_0C = 4;
}

void ov21_021D5F6C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1)
{
    param1->unk_04 = (64 * 10);
    param1->unk_08 = 0;
    param1->unk_0C = 0;
}

void ov21_021D5F7C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2)
{
    if (ov21_021D601C(param0, param1, param2) == 1) {
        return;
    }

    ov21_021D5FC4(param0);

    if (param1->unk_00 == 0) {
        if (param1->unk_14 == 1) {
            ov21_021D7590(param1, param0);
        } else {
            ov21_021D75DC(param1, param0);
        }
    }

    if (param0->unk_20 != 0) {
        ov21_021D60A4(param0, param1);
    }

    ov21_021D5FD4(param0);
}

void ov21_021D5FC4(UnkStruct_ov21_021D5B68 *param0)
{
    param0->unk_24 = 0;
    param0->unk_28 = 0;
    param0->unk_2C = 0;
    param0->unk_30 = 0;
    param0->unk_34 = 0;
}

void ov21_021D5FD4(UnkStruct_ov21_021D5B68 *param0)
{
    if (gSystem.pressedKeys & PAD_BUTTON_B) {
        if (param0->unk_04->unk_1740 == 0) {
            param0->unk_28 = 1;
        } else {
            param0->unk_24 = 1;
        }

        return;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_A) {
        param0->unk_2C = 1;
        return;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_X) {
        param0->unk_34 = 1;
        return;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_SELECT) {
        param0->unk_30 = 1;
        return;
    }
}

BOOL ov21_021D601C(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2)
{
    if (param0->unk_28) {
        ov21_021D744C(param0);
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return 1;
    }

    if (param0->unk_24) {
        ov21_021D7538(param0, param2);
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return 1;
    }

    if (param0->unk_2C) {
        int v0 = PokedexSort_CurrentDisplayIndex(param0->unk_04);

        if (PokedexSort_DisplayIndexToStatusIndex(param0->unk_04, v0) != (NATIONAL_DEX_COUNT + 1)) {
            ov21_021D7464(param1, param0);
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            return 1;
        }
    }

    if (param0->unk_34) {
        return ov21_021D747C(param0);
    }

    if (param0->unk_30) {
        return ov21_021D74B0(param0, param2);
    }

    return 0;
}

void ov21_021D60A4(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1)
{
    if (param1->unk_00 == 0) {
        return;
    }

    if ((param0->unk_0C - param1->unk_04) > 0) {
        param0->unk_0C -= param1->unk_04;
    } else {
        param0->unk_0C = 0;
        param1->unk_00 = 0;

        if (param1->unk_0C > 0) {
            if ((param1->unk_08 - 1) > 0) {
                param1->unk_08--;
            } else {
                param1->unk_04 *= (1.60f);
                param1->unk_0C--;
                param1->unk_08 = 4 * (4 - param1->unk_0C);
            }
        }
    }
}

void ov21_021D60FC(UnkStruct_ov21_021D5B68 *param0, UnkStruct_ov21_021D7464 *param1, int param2)
{
    param0->unk_0C = (64 * 10);
    param1->unk_00 = param2;
    param0->unk_08 = param2;
}

BOOL ov21_021D6108(UnkStruct_ov21_021D5B68 *param0, int param1)
{
    return PokedexSort_TakeStep(param0->unk_04, param1);
}

void ov21_021D6114(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID)
{
    PokedexGraphics_LoadGraphicNarcPaletteData(param1, background_scroll_default_NCLR, 0, 0, 0, heapID);
    ov21_021D62E4(param1, heapID);
    ov21_021D637C(param0, param1, heapID, PokedexSort_IsNationalDex(param2->unk_04));
    ov21_021D63DC(param1, heapID, PokedexSort_NumEncountered(param2->unk_04), PokedexSort_NumCaught(param2->unk_04));
    ov21_021D6538(param0, heapID);
    ov21_021D65DC(param0, param1, heapID);
    ov21_021D6744(param0, param1, heapID);

    param0->unk_4C = ov21_021D70C0(param1, heapID);

    ov21_021D67EC(param0, param1, param2, heapID);
    ov21_021D6994(param0, param2);
    ov21_021D69A0(param0, param2);
    ov21_021D6AE4(param0, param2);
    ov21_021D6B94(param0, param2);
    ov21_021D6BB0(param0, param2);
    ov21_021D6C44(param0, param1, param2, heapID);
    ov21_021D6F20(param0, param1, param2);
}

void ov21_021D61D8(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1)
{
    ov21_021D695C(param0);
    ov21_021D6580(param0);
    ov21_021D6940(param0);
    ov21_021D63C0(param0);
}

void ov21_021D61F4(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, const UnkStruct_ov21_021D5B68 *param2, enum HeapID heapID)
{
    void *v0;
    NNSG2dPaletteData *v1;
    u8 *v2;

    PokedexGraphics_LoadGraphicNarcPaletteData(param1, register_NCLR, 0, 0, 32, heapID);

    v0 = PokedexGraphics_GetGraphicNarcPaletteData(param1, background_scroll_default_NCLR, &v1, heapID);
    v2 = (u8 *)v1->pRawData;

    DC_FlushRange(v2, 16 * 32);
    GX_LoadBGPltt(v2 + 32, 32, 15 * 32);

    Heap_Free(v0);

    ov21_021D62E4(param1, heapID);
    ov21_021D637C(param0, param1, heapID, PokedexSort_IsNationalDex(param2->unk_04));
    ov21_021D6538(param0, heapID);
    ov21_021D65DC(param0, param1, heapID);
    ov21_021D6744(param0, param1, heapID);

    param0->unk_4C = ov21_021D70C0(param1, heapID);

    ov21_021D67EC(param0, param1, param2, heapID);
    ov21_021D64B0(param1, heapID, PokedexSort_NumEncountered(param2->unk_04));
    ov21_021D6994(param0, param2);
    ov21_021D69A0(param0, param2);
    ov21_021D6AE4(param0, param2);
    ov21_021D6B94(param0, param2);
    ov21_021D6BB0(param0, param2);
    ov21_021D6C44(param0, param1, param2, heapID);
    ov21_021D6F20(param0, param1, param2);
}

void ov21_021D62E4(PokedexGraphicData *param0, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;

    PokedexGraphics_LoadGraphicNarcCharacterData(param0, scroll_main_background_NCGR_lz, param0->bgConfig, 3, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(param0, scroll_main_background_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect(param0->bgConfig, 3, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(param0, register_species_window_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect(param0->bgConfig, 3, v1->rawData, 1, 4, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer(param0->bgConfig, 3);
}

void ov21_021D637C(UnkStruct_ov21_021D71A8 *param0, PokedexGraphicData *param1, enum HeapID heapID, int param3)
{
    int v0;

    PokedexGraphics_LoadGraphicNarcCharacterData(param1, scroll_main_background_NCGR_lz, param1->bgConfig, 2, 0, 0, TRUE, heapID);

    if (param3 == 1) {
        v0 = search_national_NSCR_lz;
    } else {
        v0 = search_sinnoh_NSCR_lz;
    }

    param0->unk_D8 = PokedexGraphics_GetGraphicNarcTilemapData(param1, v0, TRUE, &param0->unk_DC, heapID);
}

void ov21_021D63C0(UnkStruct_ov21_021D71A8 *param0)
{
    Heap_Free(param0->unk_D8);
    param0->unk_D8 = NULL;
    param0->unk_DC = NULL;
}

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
