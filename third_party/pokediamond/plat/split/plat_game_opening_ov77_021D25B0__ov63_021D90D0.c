#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "game_opening/ov77_021D54B0.h"
#include "game_opening/ov77_021D6670.h"
#include "game_opening/ov77_021D6C70.h"
#include "game_opening/struct_ov77_021D5564_decl.h"
#include "game_opening/struct_ov77_021D670C_decl.h"
#include "game_opening/struct_ov77_021D6734_decl.h"
#include "game_opening/struct_ov77_021D6CFC_decl.h"
#include "overlay009/camera_configuration.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "easy3d.h"
#include "g3d_pipeline.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "math_util.h"
#include "narc.h"
#include "overlay_manager.h"
#include "particle_system.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_0202419C.h"
#include "vram_transfer.h"

FS_EXTERN_OVERLAY(game_opening);

typedef struct {
    NNSG3dRenderObj unk_00;
    NNSG3dResFileHeader *unk_54;
} UnkStruct_ov77_021D37C0_sub1_sub1;

typedef struct {
    void *unk_00;
    NNSG3dResTex *unk_04;
    Camera *camera;
    UnkStruct_ov77_021D37C0_sub1_sub1 unk_0C[6];
    int unk_21C;
} UnkStruct_ov77_021D37C0_sub1;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_ov77_021D5308_sub1;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u16 unk_04;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    BgConfig *unk_0C;
    SysTask *unk_10;
    UnkStruct_ov77_021D670C *unk_14;
    u8 *unk_18;
} UnkStruct_ov77_021D2F38;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    int unk_0C;
    BgConfig *unk_10;
    UnkStruct_ov77_021D5564 *unk_14;
    UnkStruct_ov77_021D6734 *unk_18;
    UnkStruct_ov77_021D6CFC *unk_1C;
    UnkStruct_ov77_021D37C0_sub1 unk_20;
    u16 *unk_240;
    u8 unk_244;
    u8 unk_245;
    u8 unk_246;
    u8 unk_247;
    u8 unk_248;
    s16 unk_24A;
    s16 unk_24C;
    s16 unk_24E;
    s16 unk_250;
    s16 unk_252;
    s16 unk_254;
    s16 unk_256;
    s16 unk_258;
    u8 unk_25A;
    u8 unk_25B;
    u8 unk_25C;
    u8 unk_25D;
    fx32 unk_260;
    fx32 unk_264;
} UnkStruct_ov77_021D37C0;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    fx32 unk_04;
    BgConfig *unk_08;
    UnkStruct_ov77_021D5308_sub1 unk_0C;
} UnkStruct_ov77_021D5308;

typedef struct {
    enum HeapID heapID;
    int unk_04;
    BOOL unk_08;
    BgConfig *unk_0C;
    G3DPipelineBuffers *unk_10;
    u32 unk_14;
    UnkStruct_ov77_021D2F38 unk_18;
    UnkStruct_ov77_021D37C0 unk_34;
    UnkStruct_ov77_021D5308 unk_298;
    u8 unk_2A8;
} UnkStruct_ov77_021D2E9C;

void EnqueueApplication(FSOverlayID param0, const ApplicationManagerTemplate *param1);
int ov77_021D2D08(ApplicationManager *appMan, int *param1);
int ov77_021D2D94(ApplicationManager *appMan, int *param1);
int ov77_021D2E60(ApplicationManager *appMan, int *param1);
BOOL ov77_021D2E9C(UnkStruct_ov77_021D2E9C *param0);
BOOL ov77_021D33F0(UnkStruct_ov77_021D2E9C *param0);
BOOL ov77_021D5254(UnkStruct_ov77_021D2E9C *param0);
void ov77_021D2AA0(void);
static void ov77_021D2C80(void);
static void ov77_021D2CE8(void);
static void ov77_021D35B8(UnkStruct_ov77_021D2E9C *param0);
static void ov77_021D361C(UnkStruct_ov77_021D2E9C *param0, BOOL param1);
void ov77_021D2F0C(UnkStruct_ov77_021D2E9C *param0);
void ov77_021D2F38(UnkStruct_ov77_021D2F38 *param0);
BOOL ov77_021D30D0(UnkStruct_ov77_021D2F38 *param0, const int param1);
void ov77_021D3234(UnkStruct_ov77_021D2E9C *param0);
void ov77_021D32A4(SysTask *param0, void *param1);
void ov77_021D3300(SysTask *param0, void *param1);
void ov77_021D3360(SysTask *param0, void *param1);
void ov77_021D33A8(SysTask *param0, void *param1);
void ov77_021D34A8(UnkStruct_ov77_021D2E9C *param0);
static void ov77_021D37C0(UnkStruct_ov77_021D37C0 *param0);
static void ov77_021D3A10(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1);
static void ov77_021D3DC4(UnkStruct_ov77_021D37C0 *param0);
static void ov77_021D3B5C(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1);
static void ov77_021D40B8(UnkStruct_ov77_021D37C0 *param0, int param1);
static BOOL ov77_021D40DC(UnkStruct_ov77_021D37C0 *param0, int param1);
static void ov77_021D4188(UnkStruct_ov77_021D37C0 *param0);
static BOOL ov77_021D4230(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1, const int param2);
static void ov77_021D4B70(UnkStruct_ov77_021D37C0 *param0);
static void ov77_021D4BE4(UnkStruct_ov77_021D37C0 *param0);
static void ov77_021D4C04(UnkStruct_ov77_021D37C0 *param0, int param1);
static void ov77_021D4DC8(UnkStruct_ov77_021D37C0 *param0, int param1);
static void ov77_021D4E90(UnkStruct_ov77_021D37C0 *param0);
static void ov77_021D4F38(UnkStruct_ov77_021D37C0 *param0, const int param1);
static void ov77_021D513C(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1, int param2);
static void ov77_021D36F8(UnkStruct_ov77_021D2E9C *param0);
void ov77_021D52C8(UnkStruct_ov77_021D2E9C *param0);
void ov77_021D5308(UnkStruct_ov77_021D5308 *param0);
BOOL ov77_021D5390(UnkStruct_ov77_021D5308 *param0, const int param1);
void ov77_021D5478(UnkStruct_ov77_021D2E9C *param0);

extern const ApplicationManagerTemplate gTitleScreenAppTemplate;

extern const ApplicationManagerTemplate gOpeningCutsceneAppTemplate;

extern const int Unk_ov77_021D7458[3];

extern const int Unk_ov77_021D779C[3][6];

extern const CameraConfiguration Unk_ov77_021D74FC;

extern const GXRgb Unk_ov77_021D74EC[8];

extern const VecFx32 Unk_ov77_021D776C[4];

extern const GXRgb Unk_ov77_021D7444[4];

void ov77_021D25B0(void);

void ov77_021D25D0(void);

void ov77_021D25F0(void);

void ov77_021D2610(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2724(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2828(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2900(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2A00(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2A58(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2AA0(void);

void ov77_021D2B30(void *param0);

void ov77_021D2B38(void *param0);

void ov77_021D2C80(void);

void ov77_021D2CE8(void);

int ov77_021D2D08(ApplicationManager *appMan, int *param1);

int ov77_021D2D94(ApplicationManager *appMan, int *param1);

int ov77_021D2E60(ApplicationManager *appMan, int *param1);

BOOL ov77_021D2E9C(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2F0C(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D2F38(UnkStruct_ov77_021D2F38 *param0);

BOOL ov77_021D30D0(UnkStruct_ov77_021D2F38 *param0, const int param1)
{
    u8 *v0 = &(param0->unk_01);

    ov77_021D69C0(param0->unk_14, param1);

    switch (*v0) {
    case 0:
        param0->unk_07 = 0;
        param0->unk_06 = 0;
        param0->unk_08 = 0;
        param0->unk_10 = SysTask_Start(ov77_021D32A4, param0, 0);
        Sound_SetSceneAndPlayBGM(SOUND_SCENE_TITLE_SCREEN, SEQ_TITLE00_sseq, 1);
        (*v0)++;
        break;
    case 1:
        if ((param0->unk_08) && (param1 >= 115)) {
            param0->unk_07 = 0;
            param0->unk_06 = 16;
            param0->unk_08 = 0;
            param0->unk_10 = SysTask_Start(ov77_021D3300, param0, 0);
            (*v0)++;
        }
        break;
    case 2:
        if ((param0->unk_08) && (param1 >= 265)) {
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 0);
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 0);

            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 0, 16);

            GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
            GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 1);

            param0->unk_07 = 0;
            param0->unk_06 = 0;
            param0->unk_08 = 0;
            param0->unk_10 = SysTask_Start(ov77_021D3360, param0, 0);
            (*v0)++;
        }
        break;
    case 3:
        if (param0->unk_08) {
            param0->unk_07 = 0;
            param0->unk_06 = 0;
            param0->unk_08 = 0;
            param0->unk_10 = SysTask_Start(ov77_021D33A8, param0, 0);
            (*v0)++;
        }
        break;
    case 4:
        if ((param0->unk_08) && (param1 >= 490)) {
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 18, 1, HEAP_ID_76);
            (*v0)++;
        }
        break;
    case 5:
        if (IsScreenFadeDone()) {
            return 1;
        }
    }

    return 0;
}

void ov77_021D3234(UnkStruct_ov77_021D2E9C *param0)
{
    SetVBlankCallback(NULL, NULL);

    if (param0->unk_18.unk_02) {
        ov77_021D67B0(param0->unk_18.unk_14);

        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_MAIN_1);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_MAIN_2);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_SUB_2);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_MAIN_3);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_SUB_3);
        Bg_FreeTilemapBuffer(param0->unk_0C, BG_LAYER_SUB_1);
        Heap_Free(param0->unk_0C);

        param0->unk_18.unk_02 = 0;
    }

    if (param0->unk_18.unk_10 != NULL) {
        GF_ASSERT(param0->unk_08);
        SysTask_Done(param0->unk_18.unk_10);
        param0->unk_18.unk_10 = NULL;
    }
}

void ov77_021D32A4(SysTask *param0, void *param1)
{
    UnkStruct_ov77_021D2F38 *v0 = param1;

    v0->unk_07++;

    if (v0->unk_07 >= 6) {
        v0->unk_07 = 0;
        v0->unk_06++;
    }

    if (v0->unk_06 >= 16) {
        SysTask_Done(param0);
        v0->unk_10 = NULL;
        v0->unk_08 = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, v0->unk_06, 16);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, v0->unk_06, 16);
}

void ov77_021D3300(SysTask *param0, void *param1)
{
    UnkStruct_ov77_021D2F38 *v0 = param1;

    v0->unk_07++;

    if (v0->unk_07 >= 4) {
        v0->unk_07 = 0;
        v0->unk_06--;
    }

    if (v0->unk_06 == 0) {
        SysTask_Done(param0);
        v0->unk_10 = NULL;
        v0->unk_08 = 1;
        *(v0->unk_18) = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, v0->unk_06, 16);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1, GX_BLEND_PLANEMASK_BG3, v0->unk_06, 16);
}

void ov77_021D3360(SysTask *param0, void *param1)
{
    UnkStruct_ov77_021D2F38 *v0 = param1;

    v0->unk_07++;

    if (v0->unk_07 >= 4) {
        v0->unk_07 = 0;
        v0->unk_06++;
    }

    if (v0->unk_06 >= 16) {
        SysTask_Done(param0);
        v0->unk_10 = NULL;
        v0->unk_08 = 1;
    }

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, v0->unk_06, 16);
}

void ov77_021D33A8(SysTask *param0, void *param1)
{
    UnkStruct_ov77_021D2F38 *v0 = param1;

    v0->unk_07++;

    if (v0->unk_07 >= 4) {
        v0->unk_07 = 0;
        v0->unk_06++;
    }

    if (v0->unk_06 >= 16) {
        SysTask_Done(param0);
        v0->unk_10 = NULL;
        v0->unk_08 = 1;
    }

    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, v0->unk_06, 16);
}

BOOL ov77_021D33F0(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D34A8(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D35B8(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D361C(UnkStruct_ov77_021D2E9C *param0, BOOL param1);

void ov77_021D36F8(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D37C0(UnkStruct_ov77_021D37C0 *param0);

void ov77_021D3A10(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1);

void ov77_021D3B5C(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1);

void ov77_021D3D4C(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1);

void ov77_021D3DC4(UnkStruct_ov77_021D37C0 *param0);

void ov77_021D3EDC(UnkStruct_ov77_021D37C0 *param0, int param1);

void ov77_021D3F24(UnkStruct_ov77_021D37C0 *param0, int param1, int param2, int param3);

void ov77_021D4044(UnkStruct_ov77_021D37C0 *param0, int param1);

void ov77_021D40B8(UnkStruct_ov77_021D37C0 *param0, int param1);

BOOL ov77_021D40DC(UnkStruct_ov77_021D37C0 *param0, int param1);

void ov77_021D4188(UnkStruct_ov77_021D37C0 *param0);

BOOL ov77_021D4230(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1, const int param2);

void ov77_021D4B70(UnkStruct_ov77_021D37C0 *param0);

void ov77_021D4BE4(UnkStruct_ov77_021D37C0 *param0);

void ov77_021D4C04(UnkStruct_ov77_021D37C0 *param0, int param1);

void ov77_021D4DC8(UnkStruct_ov77_021D37C0 *param0, int param1);

void ov77_021D4E90(UnkStruct_ov77_021D37C0 *param0);

void ov77_021D4F38(UnkStruct_ov77_021D37C0 *param0, const int param1);

void ov77_021D513C(UnkStruct_ov77_021D2E9C *param0, UnkStruct_ov77_021D37C0 *param1, int param2);

BOOL ov77_021D5254(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D52C8(UnkStruct_ov77_021D2E9C *param0);

void ov77_021D5308(UnkStruct_ov77_021D5308 *param0);

BOOL ov77_021D5390(UnkStruct_ov77_021D5308 *param0, const int param1);

void ov77_021D5478(UnkStruct_ov77_021D2E9C *param0);
