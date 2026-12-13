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

void ov21_021E256C(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1)
{
    int v0;

    for (v0 = 0; v0 < 8; v0++) {
        if (param0->unk_20[v0]) {
            PokedexTextManager_FreeTextData(param0->unk_20[v0]);
        }
    }
}

void ov21_021E2588(UnkStruct_ov21_021E2588 *param0)
{
    int v0;

    for (v0 = 0; v0 < 8; v0++) {
        Sprite_SetExplicitOAMMode(param0->unk_00[v0], GX_OAM_MODE_XLU);

        if (param0->unk_20[v0]) {
            sub_02012AF0(param0->unk_20[v0]->fontOAM, GX_OAM_MODE_XLU);
        }

        if (param0->unk_50[v0]) {
            Sprite_SetExplicitOAMMode(param0->unk_50[v0], GX_OAM_MODE_XLU);
        }
    }
}

void ov21_021E25C0(UnkStruct_ov21_021E2588 *param0)
{
    int v0;

    for (v0 = 0; v0 < 8; v0++) {
        Sprite_SetExplicitOAMMode(param0->unk_00[v0], GX_OAM_MODE_NORMAL);

        if (param0->unk_20[v0]) {
            sub_02012AF0(param0->unk_20[v0]->fontOAM, GX_OAM_MODE_NORMAL);
        }

        if (param0->unk_50[v0]) {
            Sprite_SetExplicitOAMMode(param0->unk_50[v0], GX_OAM_MODE_NORMAL);
        }
    }
}

void ov21_021E25F8(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3)
{
    ov21_021E2588(param0);

    if (ov21_021E33A4(param2->unk_14)) {
        if (param3) {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendSub, 1, -16, 0, 0, 16, (GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 1);
        } else {
            PokedexGraphics_InitBlendTransition(&(*param1)->blendSub, 1, 0, -16, 16, 0, (GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BD), 1);
        }
    }
}

BOOL ov21_021E2664(UnkStruct_ov21_021E2588 *param0, PokedexGraphicData **param1, const UnkStruct_ov21_021E1A7C *param2, BOOL param3)
{
    BOOL v0;

    if (ov21_021E33A4(param2->unk_14)) {
        v0 = PokedexGraphics_TakeBlendTransitionStep(&(*param1)->blendSub);
    } else {
        v0 = BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN);
    }

    if (v0) {
        if (param3) {
            ov21_021E25C0(param0);
        }

        return 1;
    }

    return 0;
}

void ov21_021E26A0(PokedexGraphicData **param0, Sprite *param1, PokedexTextData *textData, int param3, int param4, int param5, int *param6, enum HeapID heapID, int param8, int param9, void **param10)
{
    int v0;
    NNSG2dPaletteData *v1;
    BOOL v2;
    BOOL v3 = 0;
    int v4;

    ov21_021D144C(param1, param3);
    ov21_021E274C(param1, textData, param4, param8, param9);

    v0 = Sprite_GetAnimFrame(param1);

    switch (v0) {
    case 0:
    case 1:
        if (*param6 != 0) {
            v3 = 1;
            v4 = background_sub_2_NCLR;
            *param6 = 0;
        }
        break;
    case 2:
        if (*param6 != 1) {
            v3 = 1;
            v4 = background_sub_3_NCLR;
            *param6 = 1;
        }
        break;
    case 3:
        if (*param6 != 2) {
            v3 = 1;
            v4 = background_sub_1_NCLR;
            *param6 = 2;
        }
        break;
    }

    if (v3) {
        if (*param10) {
            Heap_Free(*param10);
        }

        *param10 = PokedexGraphics_GetGraphicNarcPaletteData(*param0, v4, &v1, heapID);

        v2 = VramTransfer_Request(NNS_GFD_DST_2D_BG_PLTT_SUB, param5 * 32, v1->pRawData, 32);
        GF_ASSERT(v2);
    }
}

void ov21_021E274C(Sprite *param0, PokedexTextData *textData, int param2, int param3, int param4)
{
    ov21_021D1524(param0, textData, param2, param3, param4);
}

void ov21_021E275C(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2)
{
    int v0, v1;

    param1->unk_08->playCry = 1;
    *param1->unk_00 |= (1 << 2);
    param0->unk_10 = 0;

    v0 = 48;
    v1 = 72;

    param1->unk_08->animationMode = 2;

    switch (param2) {
    case 0:
        param1->unk_08->displayPositionX = v0;
        param1->unk_08->displayPositionY = v1;
        param1->unk_08->animationMode = 1;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        InfoMainForeign_SetDisplayPosition(param1->unk_10, v0, v1);
        InfoMainForeign_SetAnimationMode(param1->unk_10, ANIM_BLEND);
        break;
    default:
        break;
    }
}

void ov21_021E27C0(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1, int param2, int param3)
{
    int v0, v1;
    int v2;

    switch (param3) {
    case 0:
        *param1->unk_00 |= (1 << 2);
        param0->unk_10 = 0;
        v0 = 48;
        v1 = 72;
        param1->unk_08->animationMode = 2;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        *param1->unk_00 |= (1 << 1);
        param0->unk_10 = param3;
        v0 = 48;
        v1 = 72;

        InfoMainForeign_SetAnimationMode(param1->unk_10, ANIM_POSITION);
        v2 = PokedexText_ForeignLanguage(param3 - 1);
        InfoMainForeign_SetLanguage(param1->unk_10, v2);
        break;
    default:
        break;
    }

    switch (param2) {
    case 0:
        param1->unk_08->displayPositionX = v0;
        param1->unk_08->displayPositionY = v1;
        param1->unk_08->animationMode = 2;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        InfoMainForeign_SetDisplayPosition(param1->unk_10, v0, v1);
        InfoMainForeign_SetAnimationMode(param1->unk_10, ANIM_POSITION);
        break;
    default:
        break;
    }
}

void ov21_021E2864(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1)
{
    BOOL v0;

    if (param0->unk_34 != 8) {
        if (param0->unk_34 == 1) {
            v0 = PokedexSort_TakeStep_Loop(param1->unk_04, -1);
        } else {
            v0 = PokedexSort_TakeStep_Loop(param1->unk_04, 1);
        }

        if (v0 == 1) {
            ov21_021E275C(param0, param1, param0->unk_10);
            ov21_021E2968(param0, param1);
            Sound_PlayEffect(SEQ_SE_DP_DENSI06_sseq);
        }
    }
}

void ov21_021E28A8(UnkStruct_ov21_021E1E74 *param0)
{
    if (gSystem.pressedKeys & PAD_KEY_UP) {
        param0->unk_34 = 1;
        return;
    }

    if (gSystem.pressedKeys & PAD_KEY_DOWN) {
        param0->unk_34 = 0;
        return;
    }

    param0->unk_34 = 8;
}

void ov21_021E28D0(UnkStruct_ov21_021E2588 *param0, const UnkStruct_ov21_021E1E74 *param1)
{
    if ((param1->unk_38 & 1) == 0) {
        Sprite_SetDrawFlag(param0->unk_00[2], FALSE);
    } else {
        Sprite_SetDrawFlag(param0->unk_00[2], TRUE);
    }

    if ((param1->unk_38 & 2) == 0) {
        Sprite_SetDrawFlag(param0->unk_00[3], FALSE);
    } else {
        Sprite_SetDrawFlag(param0->unk_00[3], TRUE);
    }

    if ((param1->unk_38 & 4) == 0) {
        Sprite_SetDrawFlag(param0->unk_00[4], FALSE);
    } else {
        Sprite_SetDrawFlag(param0->unk_00[4], TRUE);
    }

    if ((param1->unk_38 & 8) == 0) {
        Sprite_SetDrawFlag(param0->unk_00[5], FALSE);
    } else {
        Sprite_SetDrawFlag(param0->unk_00[5], TRUE);
    }

    if ((param1->unk_38 & 16) == 0) {
        Sprite_SetDrawFlag(param0->unk_00[6], FALSE);
    } else {
        Sprite_SetDrawFlag(param0->unk_00[6], TRUE);
    }

    if ((param1->unk_38 & 32) == 0) {
        Sprite_SetDrawFlag(param0->unk_00[7], FALSE);
    } else {
        Sprite_SetDrawFlag(param0->unk_00[7], TRUE);
    }
}

void ov21_021E2968(UnkStruct_ov21_021E1E74 *param0, UnkStruct_ov21_021E1A7C *param1);

void ov21_021E29A4(Sprite *param0, int param1, int param2);
