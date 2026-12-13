#include "applications/pokedex/ov21_021E29DC.h"

#include <nitro.h>
#include <string.h>

#include "applications/pokedex/infomain.h"
#include "applications/pokedex/infomain_foreign.h"
#include "applications/pokedex/ov21_021D4340.h"
#include "applications/pokedex/ov21_021DC9BC.h"
#include "applications/pokedex/ov21_021E3FFC.h"
#include "applications/pokedex/pokedex_app.h"
#include "applications/pokedex/pokedex_data_manager.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_graphics_manager.h"
#include "applications/pokedex/pokedex_main.h"
#include "applications/pokedex/pokedex_panel.h"
#include "applications/pokedex/pokedex_sort.h"
#include "applications/pokedex/pokedex_sort_data.h"
#include "applications/pokedex/pokedex_text_manager.h"
#include "applications/pokedex/struct_ov21_021D4660.h"
#include "applications/pokedex/struct_ov21_021D5B68.h"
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

#include "res/graphics/pokedex/zukan.naix"
#include "res/text/bank/pokedex.h"

typedef struct {
    int *unk_00;
    PokedexSortData *unk_04;
    int unk_08;
    UnkStruct_ov21_021D5B68 *unk_0C;
    InfoMainState *unk_10;
    PokedexScreenManager *unk_14;
    PokedexScreenManager *unk_18;
    PokedexScreenManager *unk_1C;
    PokedexScreenManager *unk_20;
    PokedexScreenManager *unk_24;
    BOOL unk_28;
    BOOL unk_2C;
    BOOL unk_30;
} UnkStruct_ov21_021E2BA8;

typedef struct {
    int unk_00;
    PokedexTextData *unk_04[5];
    SpriteResource *unk_18[4];
} UnkStruct_ov21_021E326C;

typedef struct {
    int *unk_00;
    UnkStruct_ov21_021E2BA8 *unk_04;
    PokedexSortData *unk_08;
    int unk_0C[6];
    BOOL unk_24;
    int unk_28;
    BOOL unk_2C;
    BOOL unk_30;
} UnkStruct_ov21_021E342C;

typedef struct {
    void *unk_00;
    void *unk_04;
} UnkStruct_ov21_021E37CC;

typedef struct {
    TouchScreenActions *unk_00;
    TouchScreenHitTable *unk_04;
    UnkStruct_ov21_021E37CC unk_08;
    int unk_10;
    PokedexPanelData *unk_14;
    PokedexCursorData *unk_18;
} UnkStruct_ov21_021E37B4;

typedef struct {
    Sprite *unk_00[6];
    SpriteResource *unk_18[4];
} UnkStruct_ov21_021E3900;

UnkStruct_ov21_021E2BA8 *ov21_021E2A5C(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E2AE0(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E2B08(enum HeapID heapID, PokedexApp *param1);
void ov21_021E2BA8(UnkStruct_ov21_021E2BA8 *param0);
void ov21_021E2BBC(PokedexGraphicData **param0);
void ov21_021E2BD0(UnkStruct_ov21_021D4660 *param0);
int ov21_021E2C20(void);
int ov21_021E2C24(PokedexDataManager *dataMan, void *data);
int ov21_021E2C2C(PokedexDataManager *dataMan, void *data);
int ov21_021E2C5C(PokedexDataManager *dataMan, void *data);
int ov21_021E2C64(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E2D10(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E2D38(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
void ov21_021E3320(UnkStruct_ov21_021E2BA8 *param0);
BOOL ov21_021E2EC0(int param0);
BOOL ov21_021E2EC4(UnkStruct_ov21_021E2BA8 *param0, int param1, int param2);
void ov21_021E2E10(UnkStruct_ov21_021E2BA8 *param0);
void ov21_021E2E00(UnkStruct_ov21_021E2BA8 *param0);
void ov21_021E3080(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, const UnkStruct_ov21_021E2BA8 *param2, enum HeapID heapID);
void ov21_021E30BC(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);
void ov21_021E30E4(PokedexGraphicData **param0, const UnkStruct_ov21_021E2BA8 *param1, enum HeapID heapID);
void ov21_021E3178(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
void ov21_021E3224(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1);
void ov21_021E3268(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
void ov21_021E326C(UnkStruct_ov21_021E326C *param0);
void ov21_021E331C(UnkStruct_ov21_021E326C *param0, int param1);
void ov21_021E3270(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);
void ov21_021E3304(UnkStruct_ov21_021E326C *param0);
void ov21_021E3FC0(UnkStruct_ov21_021E326C *param0, int param1, int param2);
void ov21_021E3BE0(UnkStruct_ov21_021E326C *param0);
void ov21_021E3BFC(UnkStruct_ov21_021E326C *param0);
UnkStruct_ov21_021E342C *ov21_021E33C4(enum HeapID heapID, PokedexApp *param1);
PokedexGraphicData **ov21_021E3400(enum HeapID heapID, PokedexApp *param1);
UnkStruct_ov21_021D4660 *ov21_021E3428(enum HeapID heapID, PokedexApp *param1);
void ov21_021E342C(UnkStruct_ov21_021E342C *param0);
void ov21_021E3440(PokedexGraphicData **param0);
void ov21_021E3454(UnkStruct_ov21_021D4660 *param0);
int ov21_021E3458(void);
int ov21_021E345C(PokedexDataManager *dataMan, void *data);
int ov21_021E34AC(PokedexDataManager *dataMan, void *data);
int ov21_021E3520(PokedexDataManager *dataMan, void *data);
int ov21_021E3540(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E35D0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
int ov21_021E3604(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);
BOOL ov21_021E3C18(UnkStruct_ov21_021E342C *param0, int param1, int param2);
void ov21_021E3688(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
void ov21_021E3724(UnkStruct_ov21_021E342C *param0);
void ov21_021E3734(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E37B4(UnkStruct_ov21_021E37B4 *param0);
void ov21_021E37CC(u32 param0, enum TouchScreenButtonState param1, void *param2);
void ov21_021E3C6C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
void ov21_021E3D48(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E3E74(UnkStruct_ov21_021E37B4 *param0);
void ov21_021E3E8C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E3EEC(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);
void ov21_021E3F2C(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);
void ov21_021E3F48(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);
void ov21_021E3F88(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1);
BOOL ov21_021E3F98(PokedexGraphicData **param0, BOOL param1);
void ov21_021E3C2C(UnkStruct_ov21_021E342C *param0);
void ov21_021E3C34(UnkStruct_ov21_021E342C *param0);
void ov21_021E3C64(UnkStruct_ov21_021E342C *param0);
void ov21_021E3900(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E342C *param2, enum HeapID heapID);
void ov21_021E393C(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);
void ov21_021E3960(PokedexGraphicData **param0, const UnkStruct_ov21_021E342C *param1, enum HeapID heapID);
void ov21_021E39FC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E3AAC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);
void ov21_021E3AF0(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E3BC0(UnkStruct_ov21_021E3900 *param0);
void ov21_021E3FE4(UnkStruct_ov21_021E3900 *param0, const UnkStruct_ov21_021E342C *param1);
void ov21_021E3BD8(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);
void ov21_021E3BDC(UnkStruct_ov21_021E3900 *param0);

void ov21_021E29DC(PokedexScreenManager *param0, PokedexApp *param1, enum HeapID heapID);

void ov21_021E2A3C(PokedexScreenManager *param0);

BOOL ov21_021E2A54(const PokedexScreenManager *param0);

UnkStruct_ov21_021E2BA8 *ov21_021E2A5C(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021E2BA8 *v0;
    PokedexScreenManager *v1;

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021E2BA8));

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021E2BA8));

    v0->unk_00 = ov21_021D13B4(param1);
    v0->unk_04 = PokedexMain_GetSortData(param1);
    v0->unk_08 = 0;

    v1 = ov21_021D1410(param1, 2);
    v0->unk_10 = v1->pageData;

    v1 = ov21_021D1410(param1, 3);
    v0->unk_14 = v1;

    v1 = ov21_021D1410(param1, 4);
    v0->unk_18 = v1;

    v1 = ov21_021D1410(param1, 6);
    v0->unk_1C = v1;

    v1 = ov21_021D1410(param1, 7);
    v0->unk_20 = v1;

    v1 = ov21_021D1430(param1, 6);
    v0->unk_24 = v1;

    v1 = ov21_021D1410(param1, 0);
    v0->unk_0C = v1->pageData;

    v0->unk_2C = 1;
    v0->unk_30 = 1;

    return v0;
}

PokedexGraphicData **ov21_021E2AE0(enum HeapID heapID, PokedexApp *param1)
{
    PokedexGraphicData **v0;
    PokedexScreenManager *v1;

    v0 = Heap_Alloc(heapID, sizeof(PokedexGraphicData **));

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(PokedexGraphicData **));

    *v0 = PokedexMain_GetGraphicData(param1);

    return v0;
}

UnkStruct_ov21_021D4660 *ov21_021E2B08(enum HeapID heapID, PokedexApp *param1)
{
    UnkStruct_ov21_021D4660 *v0;
    int v1 = ov21_021E2C20();

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov21_021D4660) * v1);

    GF_ASSERT(v0);
    memset(v0, 0, sizeof(UnkStruct_ov21_021D4660) * v1);

    ov21_021D47F0(heapID, &v0[0], param1, (0x1 << 1));
    ov21_021D4A94(heapID, &v0[1], param1, (0x1 << 2));
    ov21_021D48B8(heapID, &v0[2], param1, (0x1 << 3));
    ov21_021D491C(heapID, &v0[3], param1, (0x1 << 4));
    ov21_021D4980(heapID, &v0[4], param1, (0x1 << 5));
    ov21_021D49E4(heapID, &v0[5], param1, (0x1 << 6));
    ov21_021D4A3C(heapID, &v0[6], param1, (0x1 << 7));
    ov21_021D4B50(heapID, &v0[7], param1, (0x1 << 8));

    return v0;
}

void ov21_021E2BA8(UnkStruct_ov21_021E2BA8 *param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void ov21_021E2BBC(PokedexGraphicData **param0)
{
    GF_ASSERT(param0);
    Heap_Free(param0);
}

void ov21_021E2BD0(UnkStruct_ov21_021D4660 *param0)
{
    GF_ASSERT(param0);

    ov21_021D4660(&param0[0]);
    ov21_021D4660(&param0[1]);
    ov21_021D4660(&param0[2]);
    ov21_021D4660(&param0[3]);
    ov21_021D4660(&param0[4]);
    ov21_021D4660(&param0[5]);
    ov21_021D4660(&param0[6]);
    ov21_021D4660(&param0[7]);

    Heap_Free(param0);
}

int ov21_021E2C20(void)
{
    return 8;
}

int ov21_021E2C24(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E2BA8 *v0 = data;

    v0->unk_10->playCry = 1;

    return 1;
}

int ov21_021E2C2C(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E2BA8 *v0 = data;

    if (dataMan->exit == 1) {
        return 1;
    }

    if (dataMan->unchanged == 1) {
        return 0;
    }

    if (dataMan->state == 0) {
        ov21_021E3320(v0);
        dataMan->state++;
    }

    return 0;
}

int ov21_021E2C5C(PokedexDataManager *dataMan, void *data)
{
    UnkStruct_ov21_021E2BA8 *v0 = data;

    v0->unk_08 = 0;
    return 1;
}

int ov21_021E2C64(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E2BA8 *v0 = data;
    PokedexGraphicData **v2 = graphics;
    UnkStruct_ov21_021E326C *v3 = graphicsMan->pageGraphics;
    BOOL v4;

    switch (graphicsMan->state) {
    case 0:
        graphicsMan->pageGraphics = Heap_Alloc(graphicsMan->heapID, sizeof(UnkStruct_ov21_021E326C));
        memset(graphicsMan->pageGraphics, 0, sizeof(UnkStruct_ov21_021E326C));
        v3 = graphicsMan->pageGraphics;
        v3->unk_00 = v0->unk_08;
        graphicsMan->state++;
        break;
    case 1:
        ov21_021E3080(v2, v3, v0, graphicsMan->heapID);
        ov21_021E3BE0(v3);
        PokedexGraphics_InitBlendTransition(&(*v2)->blendMain, 4, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        graphicsMan->state++;
        break;
    case 2:
        if (PokedexGraphics_TakeBlendTransitionStep(&(*v2)->blendMain)) {
            graphicsMan->state++;
        }
        break;
    case 3:
        ov21_021E3BFC(v3);
        return 1;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return 0;
}

int ov21_021E2D10(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E2BA8 *v0 = data;
    UnkStruct_ov21_021E326C *v3 = graphicsMan->pageGraphics;

    if (v3->unk_00 != v0->unk_08) {
        ov21_021E331C(v3, v0->unk_08);
        ov21_021E3FC0(v3, v0->unk_08, v3->unk_00);
        v3->unk_00 = v0->unk_08;
    }

    return 0;
}

int ov21_021E2D38(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan)
{
    const UnkStruct_ov21_021E2BA8 *v0 = data;
    PokedexGraphicData **v2 = graphics;
    UnkStruct_ov21_021E326C *v3 = graphicsMan->pageGraphics;

    switch (graphicsMan->state) {
    case 0:
        if (v0->unk_2C) {
            ov21_021E3BE0(v3);

            PokedexGraphics_InitBlendTransition(&(*v2)->blendMain, 4, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 0);
        } else {
            PokedexGraphics_InitBlendTransition(&(*v2)->blendMain, 4, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD), 0, 0);
        }
        graphicsMan->state++;
        break;
    case 1:
        if (PokedexGraphics_TakeBlendTransitionStep(&(*v2)->blendMain)) {
            graphicsMan->state++;
        }
        break;
    case 2:
        ov21_021E30BC(v2, v3);
        graphicsMan->state++;
        break;
    case 3:
        Heap_Free(graphicsMan->pageGraphics);
        graphicsMan->pageGraphics = NULL;
        graphicsMan->state++;
        break;
    case 4:
        return 1;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return 0;
}

void ov21_021E2E00(UnkStruct_ov21_021E2BA8 *param0)
{
    ov21_021E2E10(param0);
    param0->unk_30 = 1;
}

void ov21_021E2E10(UnkStruct_ov21_021E2BA8 *param0)
{
    *param0->unk_00 |= (0x1 << 1);
    param0->unk_28 = 0;
    param0->unk_10->animationMode = 0;

    InfoMainForeign_SetAnimationMode(param0->unk_18, ANIM_POSITION_BLEND);

    switch (param0->unk_08) {
    case 0:
        param0->unk_10->displayPositionX = 56;
        param0->unk_10->displayPositionY = 80;
        InfoMainForeign_SetDisplayPosition(param0->unk_18, 56, 80);
        param0->unk_0C->unk_14 = 1;
        param0->unk_2C = 1;
        break;
    case 1:
        ov21_021DCA4C(param0->unk_1C, 1);
        ov21_021DCA54(param0->unk_1C, 4);
        ov21_021DCA44(param0->unk_1C, 56, 80);
        param0->unk_0C->unk_14 = 1;
        param0->unk_2C = 1;
        break;
    case 2:
        ov21_021E4070(param0->unk_20, 1);
        ov21_021E4078(param0->unk_20, 4);
        ov21_021E4068(param0->unk_20, 56, 80);
        param0->unk_0C->unk_14 = 1;
        param0->unk_2C = 1;
        break;
    case 3:
        param0->unk_0C->unk_14 = 0;
        param0->unk_2C = 0;
        break;
    case 4:
        param0->unk_0C->unk_14 = 0;
        param0->unk_2C = 0;
        break;
    default:
        break;
    }
}

BOOL ov21_021E2EC0(int param0)
{
    return 0;
}

BOOL ov21_021E2EC4(UnkStruct_ov21_021E2BA8 *param0, int param1, int param2)
{
    int v0, v1;
    BOOL v2 = 1;

    switch (param1) {
    case 0:
        if (ov21_021E2EC0(param2)) {
            param0->unk_10->animationMode = 2;
        } else {
            param0->unk_10->animationMode = 1;
        }

        *param0->unk_00 |= (0x1 << 2);
        param0->unk_08 = 0;
        v0 = 48;
        v1 = 72;
        break;
    case 1:
        if (ov21_021E2EC0(param2)) {
            ov21_021DCA4C(param0->unk_1C, 1);
            ov21_021DCA54(param0->unk_1C, 1);
        } else {
            ov21_021DCA4C(param0->unk_1C, 0);
        }

        *param0->unk_00 |= (0x1 << 3);
        param0->unk_08 = 1;
        v0 = 40;
        v1 = 120;
        break;
    case 2:
        if (ov21_021E2EC0(param2)) {
            ov21_021E4070(param0->unk_20, 1);
            ov21_021E4078(param0->unk_20, 1);
        } else {
            ov21_021E4070(param0->unk_20, 0);
        }

        *param0->unk_00 |= (0x1 << 4);
        param0->unk_08 = 2;
        v0 = 48;
        v1 = 64;
        break;
    case 3:
        if (PokedexSort_CurrentCaughtStatus(param0->unk_04) == 2) {
            *param0->unk_00 |= (0x1 << 5);
            param0->unk_08 = 3;
        } else {
            v2 = 0;
        }
        break;
    case 4:
        if (PokedexSort_CanDetectForms(param0->unk_04) == 1) {
            *param0->unk_00 |= (0x1 << 8);
            param0->unk_08 = 4;
        } else {
            v2 = 0;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    switch (param2) {
    case 0:
        if (ov21_021E2EC0(param1)) {
            param0->unk_10->animationMode = 2;
            InfoMainForeign_SetAnimationMode(param0->unk_18, ANIM_POSITION);
        } else {
            param0->unk_10->animationMode = 1;
            InfoMainForeign_SetAnimationMode(param0->unk_18, ANIM_BLEND);
        }

        param0->unk_10->displayPositionX = v0;
        param0->unk_10->displayPositionY = v1;
        InfoMainForeign_SetDisplayPosition(param0->unk_18, v0, v1);
        break;
    case 1:
        if (ov21_021E2EC0(param1)) {
            ov21_021DCA4C(param0->unk_1C, 1);
            ov21_021DCA54(param0->unk_1C, 1);
        } else {
            ov21_021DCA4C(param0->unk_1C, 0);
        }

        ov21_021DCA44(param0->unk_1C, v0, v1);
        break;
    case 2:
        if (ov21_021E2EC0(param1)) {
            ov21_021E4070(param0->unk_20, 1);
            ov21_021E4078(param0->unk_20, 1);
        } else {
            ov21_021E4070(param0->unk_20, 0);
        }

        ov21_021E4068(param0->unk_20, v0, v1);
        break;
    case 3:
        break;
    case 4:
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return v2;
}

void ov21_021E3080(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, const UnkStruct_ov21_021E2BA8 *param2, enum HeapID heapID)
{
    ov21_021E30E4(param0, param2, heapID);
    ov21_021E3178(param0, param1, heapID);
    ov21_021E3268(param0, param1, heapID);
    ov21_021E3270(param0, param1, heapID);
    ov21_021E3FC0(param1, 0, 1);
}

void ov21_021E30BC(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1)
{
    ov21_021E326C(param1);
    ov21_021E3224(param0, param1);
    ov21_021E3304(param1);

    Bg_ClearTilemap((*param0)->bgConfig, 2);
}

void ov21_021E30E4(PokedexGraphicData **param0, const UnkStruct_ov21_021E2BA8 *param1, enum HeapID heapID)
{
    void *v0;
    NNSG2dScreenData *v1;

    PokedexGraphics_LoadGraphicNarcPaletteData(*param0, banner_sinnoh_NCLR, 0, 0, 0, heapID);

    if (PokedexSort_IsNationalDex(param1->unk_04) == 1) {
        PokedexGraphics_LoadGraphicNarcPaletteData(*param0, banner_national_NCLR, 0, 0, 32, heapID);
    }

    PokedexGraphics_LoadGraphicNarcCharacterData(*param0, entry_main_NCGR_lz, (*param0)->bgConfig, 2, 0, 0, TRUE, heapID);

    v0 = PokedexGraphics_GetGraphicNarcTilemapData(*param0, banner_sinnoh_NSCR_lz, TRUE, &v1, heapID);

    Bg_LoadToTilemapRect((*param0)->bgConfig, 2, v1->rawData, 0, 0, v1->screenWidth / 8, v1->screenHeight / 8);
    Heap_Free(v0);
    Bg_ScheduleTilemapTransfer((*param0)->bgConfig, 2);
}

void ov21_021E3178(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2)
{
    PokedexGraphicData *v0 = *param0;
    NARC *v1 = PokedexGraphics_GetNARC(*param0);

    param1->unk_18[0] = SpriteResourceCollection_AddTilesFrom(v0->spriteResourceCollection[0], v1, banner_NCGR_lz, TRUE, banner_NCGR_lz + 2000, NNS_G2D_VRAM_TYPE_2DMAIN, param2);

    SpriteTransfer_RequestCharAtEnd(param1->unk_18[0]);
    SpriteResource_ReleaseData(param1->unk_18[0]);

    param1->unk_18[1] = SpriteResourceCollection_AddPaletteFrom(v0->spriteResourceCollection[1], v1, banner_default_NCLR, FALSE, banner_default_NCLR + 2000, NNS_G2D_VRAM_TYPE_2DMAIN, 1, param2);

    SpriteTransfer_RequestPlttFreeSpace(param1->unk_18[1]);
    SpriteResource_ReleaseData(param1->unk_18[1]);

    param1->unk_18[2] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[2], v1, banner_cell_NCER_lz, TRUE, banner_cell_NCER_lz + 2000, 2, param2);
    param1->unk_18[3] = SpriteResourceCollection_AddFrom(v0->spriteResourceCollection[3], v1, banner_anim_NANR_lz, TRUE, banner_anim_NANR_lz + 2000, 3, param2);
}

void ov21_021E3224(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1)
{
    PokedexGraphicData *v0 = *param0;

    SpriteTransfer_ResetCharTransfer(param1->unk_18[0]);
    SpriteTransfer_ResetPlttTransfer(param1->unk_18[1]);

    SpriteResourceCollection_Remove(v0->spriteResourceCollection[0], param1->unk_18[0]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[1], param1->unk_18[1]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[2], param1->unk_18[2]);
    SpriteResourceCollection_Remove(v0->spriteResourceCollection[3], param1->unk_18[3]);
}

void ov21_021E3268(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2)
{
    return;
}

void ov21_021E326C(UnkStruct_ov21_021E326C *param0)
{
    return;
}

void ov21_021E3270(PokedexGraphicData **param0, UnkStruct_ov21_021E326C *param1, int param2);

void ov21_021E3304(UnkStruct_ov21_021E326C *param0);

void ov21_021E331C(UnkStruct_ov21_021E326C *param0, int param1);

void ov21_021E3320(UnkStruct_ov21_021E2BA8 *param0);

void ov21_021E332C(PokedexScreenManager *screenMan, PokedexApp *param1, enum HeapID heapID);

void ov21_021E338C(PokedexScreenManager *screenMan);

BOOL ov21_021E33A4(const PokedexScreenManager *screenMan);

BOOL ov21_021E33AC(const PokedexScreenManager *screenMan);

void ov21_021E33B4(PokedexScreenManager *screenMan, BOOL param1);

BOOL ov21_021E33BC(const PokedexScreenManager *screenMan);

UnkStruct_ov21_021E342C *ov21_021E33C4(enum HeapID heapID, PokedexApp *param1);

PokedexGraphicData **ov21_021E3400(enum HeapID heapID, PokedexApp *param1);

UnkStruct_ov21_021D4660 *ov21_021E3428(enum HeapID heapID, PokedexApp *param1);

void ov21_021E342C(UnkStruct_ov21_021E342C *param0);

void ov21_021E3440(PokedexGraphicData **param0);

void ov21_021E3454(UnkStruct_ov21_021D4660 *param0);

int ov21_021E3458(void);

int ov21_021E345C(PokedexDataManager *dataMan, void *data);

int ov21_021E34AC(PokedexDataManager *dataMan, void *data);

int ov21_021E3520(PokedexDataManager *dataMan, void *data);

int ov21_021E3540(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E35D0(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

int ov21_021E3604(void *graphics, PokedexGraphicsManager *graphicsMan, const void *data, const PokedexDataManager *dataMan);

void ov21_021E3688(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);

void ov21_021E3724(UnkStruct_ov21_021E342C *param0);

void ov21_021E3734(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E37B4(UnkStruct_ov21_021E37B4 *param0);

void ov21_021E37CC(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov21_021E3900(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E342C *param2, enum HeapID heapID);

void ov21_021E393C(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);

void ov21_021E3960(PokedexGraphicData **param0, const UnkStruct_ov21_021E342C *param1, enum HeapID heapID);

void ov21_021E39FC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E3AAC(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1);

void ov21_021E3AF0(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E3BC0(UnkStruct_ov21_021E3900 *param0);

void ov21_021E3BD8(UnkStruct_ov21_021E3900 *param0, PokedexGraphicData **param1, int param2);

void ov21_021E3BDC(UnkStruct_ov21_021E3900 *param0);

void ov21_021E3BE0(UnkStruct_ov21_021E326C *param0);

void ov21_021E3BFC(UnkStruct_ov21_021E326C *param0);

BOOL ov21_021E3C18(UnkStruct_ov21_021E342C *param0, int param1, int param2);

void ov21_021E3C2C(UnkStruct_ov21_021E342C *param0);

void ov21_021E3C34(UnkStruct_ov21_021E342C *param0);

void ov21_021E3C64(UnkStruct_ov21_021E342C *param0);

void ov21_021E3C6C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1, enum HeapID heapID);

void ov21_021E3D48(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E3E74(UnkStruct_ov21_021E37B4 *param0);

void ov21_021E3E8C(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E3EEC(UnkStruct_ov21_021E37B4 *param0, UnkStruct_ov21_021E342C *param1);

void ov21_021E3F2C(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);

void ov21_021E3F48(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1, const UnkStruct_ov21_021E342C *param2);

void ov21_021E3F88(PokedexGraphicData **param0, const UnkStruct_ov21_021E37B4 *param1);

BOOL ov21_021E3F98(PokedexGraphicData **param0, BOOL param1);

void ov21_021E3FC0(UnkStruct_ov21_021E326C *param0, int param1, int param2);

void ov21_021E3FE4(UnkStruct_ov21_021E3900 *param0, const UnkStruct_ov21_021E342C *param1);
