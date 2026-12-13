#include "applications/pokedex/ov21_021E1924.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/infomain.h"
#include "applications/pokedex/infomain_foreign.h"
#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021E29DC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text.h"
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
    PokedexSortData *unk_04;
    InfoMainState *unk_08;
    PokedexScreenManager *unk_0C;
    PokedexScreenManager *unk_10;
    const PokedexScreenManager *unk_14;
} UnkStruct_ov21_021E1A7C;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E1E8C;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E1E8C unk_08;
    int unk_10;
    int unk_14[8];
    int unk_34;
    u32 unk_38;
} UnkStruct_ov21_021E1E74;

typedef struct {
    Sprite *unk_00[8];
    PokedexTextData *unk_20[8];
    SpriteResource *unk_40[4];
    Sprite *unk_50[8];
    SpriteResource *unk_70[4];
    int unk_80[8];
    void *unk_A0[8];
    u32 unk_C0;
} UnkStruct_ov21_021E2588;

UnkStruct_ov21_021E1A7C *ov21_021E199C(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E19FC(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E1A24(enum HeapID heapID, PokedexApp *param1);
void ov21_021E1A7C(UnkStruct_ov21_021E1A7C *param0);
void ov21_021E1A90(PokedexGraphicData **param0);
void ov21_021E1AA4(UnkStruct_ov21_021D4660 *param0);
int ov21_021E1ACC(void);
int ov21_021E1AD0(PokedexDataManager *dataMan, void *data);
int ov21_021E1B14(PokedexDataManager *dataMan, void *data);
int ov21_021E1B54(PokedexDataManager *dataMan, void *data);
int ov21_021E1B68(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E1BFC(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E1CB8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021E2588(UnkStruct_ov21_021E2588 *param0);
void ov21_021E25C0(UnkStruct_ov21_021E2588 *param0);
void ov21_021E25F8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);
BOOL ov21_021E2664(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);
void ov21_021E1D40(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, enum HeapID heapID);
void ov21_021E1E00(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
void ov21_021E1E74(UnkStruct_ov21_021E1E74 *param0);
void ov21_021E1E8C(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021E26A0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);
void ov21_021E274C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);
void ov21_021E28D0(UnkStruct_ov21_021E2588 *param0, const UnkStruct_ov21_021E1E74 *param1);
void ov21_021E29A4(Sprite *param0, int param1, int param2);
void ov21_021E2968(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
void ov21_021E2014(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E2044(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);
void ov21_021E20A4(PokedexGraphicData **param0, enum HeapID heapID);
void ov21_021E2180(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E226C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);
void ov21_021E22C8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E2458(UnkStruct_ov21_021E2588 *param0);
void ov21_021E2478(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E256C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);
void ov21_021E275C(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2);
void ov21_021E27C0(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2, int param3);
void ov21_021E2864(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);
void ov21_021E28A8(UnkStruct_ov21_021E1E74 *param0);

extern u32 const Unk_ov21_021E9D80[(7 - 2 + 1)];

extern u32 const Unk_ov21_021E9D98[(7 - 2 + 1)];

void ov21_021E1924(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E1984(PokedexScreenManager *param0);

UnkStruct_ov21_021E1A7C *ov21_021E199C(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021E1A7C *v0;
    PokedexScreenManager *v1;
    PokedexSortData *v2;
    int v3;

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021E1A7C));

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021E1A7C));

    v0->unk_00 = ov21_021D13A0(param1);
    v0->unk_04 = PokedexMain_GetSortData(param1);

    v1 = ov21_021D1430(param1, 3);
    v0->unk_14 = v1;

    v1 = ov21_021D1410(param1, 2);
    v0->unk_08 = v1->pageData;

    v1 = ov21_021D1410(param1, 3);
    v0->unk_0C = v1;

    v1 = ov21_021D1410(param1, 4);
    v0->unk_10 = v1;

    return v0;
}

PokedexGraphicData **ov21_021E19FC(enum HeapID heapID, PokedexApp *param1)
{
    PokedexGraphicData **v0;
    PokedexScreenManager *v1;

    v0 = Heap_Alloc(heapID, sizeof(PokedexGraphicData **));

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(PokedexGraphicData **));

    *v0 = PokedexMain_GetGraphicData(param1);

    return v0;
}

UnkStruct_ov21_021D4660 *ov21_021E1A24(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021D4660 *v0;
    int v1 = ov21_021E1ACC();

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021D4660) * v1);

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021D4660) * v1);

    ov21_021D4A94(heapID, &v0[0], param1, (1 << 0));
    ov21_021D4BB4(heapID, &v0[1], param1, (1 << 1));
    ov21_021D4AF8(heapID, &v0[2], param1, (1 << 2));

    return v0;
}

void ov21_021E1A7C(UnkStruct_ov21_021E1A7C *param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void ov21_021E1A90(PokedexGraphicData **param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void ov21_021E1AA4(UnkStruct_ov21_021D4660 *param0)
{
    GF_ASSERT(param0);

    ov21_021D4660(&param0[0]);
    ov21_021D4660(&param0[1]);
    ov21_021D4660(&param0[2]);
    Heap_Free(param0);
}

int ov21_021E1ACC(void)
{
    return 3;
}

int ov21_021E1AD0(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E1A7C *v0 = data;
    UnkStruct_ov21_021E1E74 *v1 = dataMan->pageData;
    int v2;

    v1 = Heap_Alloc(dataMan->heapID, sizeof(UnkStruct_ov21_021E1E74));
    memset(v1, 0, sizeof(UnkStruct_ov21_021E1E74));

    for (v2 = 0; v2 < 8; v2++) {
        v1->unk_14[v2] = (3 + 1);
    }

    v1->unk_10 = 0;

    ov21_021E1D40(v1, v0, dataMan->heapID);
    ov21_021E2968(v1, v0);

    dataMan->pageData = v1;

    return 1;
}

int ov21_021E1B14(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E1A7C *v0 = data;
    UnkStruct_ov21_021E1E74 *v1 = dataMan->pageData;

    if (dataMan->exit == 1) {
        return 1;
    }

    if (dataMan->unchanged == 1) {
        return 0;
    }

    if (ov21_021E33AC(v0->unk_14)) {
        ov21_021E28A8(v1);
        ov21_021E1E00(v1, v0);
        ov21_021E2864(v1, v0);
    }

    return 0;
}

int ov21_021E1B54(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E1A7C *v0 = data;
    UnkStruct_ov21_021E1E74 *v1 = dataMan->pageData;

    ov21_021E1E74(v1);
    Heap_Free(v1);

    return 1;
}

int ov21_021E1B68(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E1A7C *v0 = data;
    const UnkStruct_ov21_021E1E74 *v1 = dataMan->pageData;
    PokedexGraphicData **v2 = graphics;
    UnkStruct_ov21_021E2588 *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(UnkStruct_ov21_021E2588));
        memset(graphicsMan->pageGraphics, 0, sizeof(UnkStruct_ov21_021E2588));
        graphicsMan->state++;
        break;
    case 1:
        ov21_021E2014(v3, v2, graphicsMan->heapID);
        ov21_021E28D0(v3, v1);
        ov21_021E25F8(v3, v2, v0, 1);
        graphicsMan->state++;
        break;
    case 2:
        if (ov21_021E2664(v3, v2, v0, 1)) {
            graphicsMan->state++;
        }
        break;
    case 3:
        PokedexGraphics_SetStaticCursorSize(&(*v2)->cursorGraphics, 0);
        return 1;
    default:
        break;
    }

    return 0;
}

int ov21_021E1BFC(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E1CB8(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E1D40(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, enum HeapID heapID);

void ov21_021E1E00(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E1E74(UnkStruct_ov21_021E1E74 *param0);

void ov21_021E1E8C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021E2014(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021E2044(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, enum HeapID heapID);

void ov21_021E20A4(PokedexGraphicData **param0, enum HeapID heapID);

void ov21_021E2180(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E226C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);

void ov21_021E22C8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E2458(UnkStruct_ov21_021E2588 *param0);

void ov21_021E2478(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E256C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1);

void ov21_021E2588(UnkStruct_ov21_021E2588 *param0);

void ov21_021E25C0(UnkStruct_ov21_021E2588 *param0);

void ov21_021E25F8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);

BOOL ov21_021E2664(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3);

void ov21_021E26A0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10);

void ov21_021E274C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4);

void ov21_021E275C(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2);

void ov21_021E27C0(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2, int param3);

void ov21_021E2864(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E28A8(UnkStruct_ov21_021E1E74 *param0);

void ov21_021E28D0(UnkStruct_ov21_021E2588 *param0, const UnkStruct_ov21_021E1E74 *param1);

void ov21_021E2968(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E29A4(Sprite *param0, int param1, int param2);
