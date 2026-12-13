#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "game_opening/ov77_021D6670.h"
#include "notwin/ov63_game_opening_dp.h"

#include "applications/scratch_off_cards/sprite_manager.h"
#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "g3d_pipeline.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "system.h"

void ov63_021D88B0(void);
void ov63_021D8A04(UnkStruct_ov77_021D2E9C *param0);
void ov63_021D8BD8(UnkStruct_ov77_021D2E9C *param0);
void ov63_021D8CB0(void *param0);
s32 ov63_021DA6E0(void);
u32 ov63_021DB498(void);
void Title_SetupMonAnimationSprites(struct UnkStruct63_021DB450 *param0);
void ov63_021DB580(struct UnkStruct63_021DB450 *param0);
void ov63_021DB5A8(struct UnkStruct63_021DB450 *param0);
void ov63_021DAC18(ScratchOffCardsAppSpriteManager *param0);
void ov63_021D96A0(UnkStruct_ov77_021D37C0 *param0);
void ov63_021D9810(UnkStruct_ov77_021D37C0 *param0);
void ov63_021D9980(UnkStruct_ov77_021D37C0 *param0);
BOOL ov63_021D99EC(UnkStruct_ov77_021D37C0 *param0, int param1);
void ov63_021DA11C(UnkStruct_ov77_021D2E9C *param0);
void ov63_021DA158(UnkStruct_ov77_021D5308 *param0);
BOOL ov63_021DA30C(UnkStruct_ov77_021D5308 *param0, int param1);
void ov63_021DA418(UnkStruct_ov77_021D2E9C *param0);

extern const VecFx32 Unk_ov77_021D776C[4];
extern const GXRgb ov63_021DBAD0[4];

void ov63_021D9498(UnkStruct_ov77_021D2E9C *param0);
void ov63_021D95A8(UnkStruct_ov77_021D2E9C *param0);

BOOL ov63_021D93F0(UnkStruct_ov77_021D2E9C *param0)
{
    u8 *v0 = &(param0->unk_34.unk_00);

    if (param0->unk_08) {
        (*v0) = 4;
    }

    switch (*v0) {
    case 0:
        ov63_021D9498(param0);
        (*v0)++;
        break;
    case 1:
        ov63_021D96A0(&param0->unk_34);
        (*v0)++;
        break;
    case 2:
        ov63_021D9810(&param0->unk_34);
        param0->unk_34.unk_05 = 1;
        (*v0)++;
        break;
    case 3:
        if (ov63_021D99EC(&param0->unk_34, param0->unk_04)) {
            (*v0)++;
        }

        ov63_021DAC18(param0->unk_34.unk_10);

        if (param0->unk_34.unk_05) {
            ov63_021D9980(&param0->unk_34);
        } else {
            ov63_021DB5A8(param0->unk_34.unk_18);
        }
        break;
    case 4:
        ov63_021D95A8(param0);
        return 1;
    }

    return 0;
}

void ov63_021D9498(UnkStruct_ov77_021D2E9C *param0)
{
    u8 v0;
    int v1;
    int v2;

    ov63_021D88B0();
    ov63_021D8A04(param0);
    ov63_021D8BD8(param0);

    v1 = ov63_021DA6E0();
    v2 = ov63_021DB498();

    param0->unk_34.unk_10 = Heap_Alloc(HEAP_ID_76, v1);
    param0->unk_34.unk_14 = ov77_021D6734(16);
    param0->unk_34.unk_18 = Heap_Alloc(HEAP_ID_76, v2);

    memset(param0->unk_34.unk_10, 0, v1);
    memset(param0->unk_34.unk_18, 0, v2);

    param0->unk_34.unk_07 = 4;
    Title_SetupMonAnimationSprites(param0->unk_34.unk_18);
    param0->unk_34.unk_0C = param0->unk_0C;

    gSystem.whichScreenIs3D = DS_SCREEN_SUB;
    GXLayers_SwapDisplay();

    for (v0 = 0; v0 < 4; v0++) {
        NNS_G3dGlbLightVector(v0, Unk_ov77_021D776C[v0].x, Unk_ov77_021D776C[v0].y, Unk_ov77_021D776C[v0].z);
        NNS_G3dGlbLightColor(v0, ov63_021DBAD0[v0]);
    }

    NNS_G3dGlbMaterialColorDiffAmb(GX_RGB(16, 16, 16), GX_RGB(10, 12, 12), 0);
    NNS_G3dGlbMaterialColorSpecEmi(GX_RGB(18, 18, 18), GX_RGB(14, 14, 14), 0);
    NNS_G3dGlbPolygonAttr(13, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, 0, 31, GX_POLYGON_ATTR_MISC_FOG);

    SetVBlankCallback(ov63_021D8CB0, (void *)param0);
    BrightnessController_SetScreenBrightness(16, GX_BLEND_PLANEMASK_BG0, BRIGHTNESS_SUB_SCREEN);

    param0->unk_34.unk_02 = 1;
}

void ov63_021D95A8(UnkStruct_ov77_021D2E9C *param0)
{
    u8 v0;

    GX_SetVisibleWnd(GX_WNDMASK_NONE);

    if (param0->unk_34.unk_04) {
        Camera_ClearActive();
        Camera_Delete(param0->unk_34.unk_3C.camera);

        for (v0 = 0; v0 < 6; v0++) {
            Heap_Free(param0->unk_34.unk_3C.unk_0C[v0].unk_54);
        }

        Heap_Free(param0->unk_34.unk_3C.unk_00);
        param0->unk_34.unk_04 = 0;
    }

    if (param0->unk_34.unk_03) {
        ScratchOffCardsApp_FreeSprites(param0->unk_34.unk_10);

        for (v0 = 0; v0 < 4; v0++) {
            Heap_Free(param0->unk_34.unk_1C[v0]);
        }

        param0->unk_34.unk_03 = 0;
    }

    if (param0->unk_34.unk_02) {
        if (param0->unk_34.unk_14 != NULL) {
            ov77_021D6760(param0->unk_34.unk_14);
            param0->unk_34.unk_14 = NULL;
        }

        if (param0->unk_34.unk_10 != NULL) {
            Heap_Free(param0->unk_34.unk_10);
            param0->unk_34.unk_10 = NULL;
        }

        if (param0->unk_34.unk_18 != NULL) {
            ov63_021DB580(param0->unk_34.unk_18);
            Heap_Free(param0->unk_34.unk_18);
            param0->unk_34.unk_18 = NULL;
        }

        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_MAIN_3);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_MAIN_1);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_MAIN_2);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_SUB_0);
        Heap_Free(param0->unk_0C);
        G3DPipelineBuffers_Free(param0->unk_10);
        param0->unk_34.unk_02 = 0;
    }

    SetVBlankCallback(NULL, NULL);
}

BOOL ov63_021DA0A8(UnkStruct_ov77_021D2E9C *param0);
