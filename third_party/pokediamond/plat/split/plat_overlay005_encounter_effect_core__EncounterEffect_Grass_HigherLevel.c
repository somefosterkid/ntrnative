#include "pch/global_pch.h"
#include "overlay005/encounter_effect_core.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "generated/trainer_classes.h"
#include "generated/trainers.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/field_motion_blur.h"
#include "overlay005/hblank_system.h"
#include "overlay005/linear_interpolation_task_fx32.h"
#include "overlay005/linear_interpolation_task_s32.h"
#include "overlay005/quadratic_interpolation_task_fx32.h"
#include "overlay005/struct_ov5_021DE47C.h"
#include "overlay005/struct_ov5_021DE5A4.h"
#include "overlay005/struct_ov5_021E52A8_sub1.h"
#include "overlay005/struct_ov5_021E52A8_sub2.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "save_player.h"
#include "screen_fade.h"
#include "screen_scroll_manager.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "trainer_info.h"
#include "unk_0202419C.h"

#include "res/trainers/classes/field_encounteffect.naix"

// EncounterEffect_Grass_HigherLevel
#define GRASS_HIGHER_LEVEL_PIXELS_PER_SLICE     2
#define GRASS_HIGHER_LEVEL_INTERPOLATION_FRAMES 6
#define GRASS_HIGHER_LEVEL_SLICE_START_X_1      0
#define GRASS_HIGHER_LEVEL_SLICE_END_X_1        (FX32_ONE * -3)
#define GRASS_HIGHER_LEVEL_SLICE_START_SPEED_1  (FX32_ONE * -12)
#define GRASS_HIGHER_LEVEL_CAMERA_OFFSET_1      (FX32_ONE * 50)
#define GRASS_HIGHER_LEVEL_CAMERA_SPEED_1       (FX32_ONE * 30)
#define GRASS_HIGHER_LEVEL_SLICE_START_X_2      (FX32_ONE * -3)
#define GRASS_HIGHER_LEVEL_SLICE_END_X_2        (FX32_ONE * 255)
#define GRASS_HIGHER_LEVEL_SLICE_START_SPEED_2  (FX32_ONE * 30)
#define GRASS_HIGHER_LEVEL_CAMERA_OFFSET_2      (FX32_ONE * -50)
#define GRASS_HIGHER_LEVEL_CAMERA_SPEED_2       (FX32_ONE * -255)

// EncounterEffect_Grass_LowerLevel
#define GRASS_LOWER_LEVEL_PIXELS_PER_SLICE     5
#define GRASS_LOWER_LEVEL_INTERPOLATION_FRAMES 6
#define GRASS_LOWER_LEVEL_SLICE_START_X_1      0
#define GRASS_LOWER_LEVEL_SLICE_END_X_1        (FX32_ONE * -2)
#define GRASS_LOWER_LEVEL_SLICE_START_SPEED_1  (FX32_ONE * -12)
#define GRASS_LOWER_LEVEL_CAMERA_OFFSET_1      (FX32_ONE * 50)
#define GRASS_LOWER_LEVEL_CAMERA_SPEED_1       (FX32_ONE * 30)
#define GRASS_LOWER_LEVEL_SLICE_START_X_2      (FX32_ONE * -2)
#define GRASS_LOWER_LEVEL_SLICE_END_X_2        (FX32_ONE * 255)
#define GRASS_LOWER_LEVEL_SLICE_START_SPEED_2  (FX32_ONE * 30)
#define GRASS_LOWER_LEVEL_CAMERA_OFFSET_2      (FX32_ONE * -30)
#define GRASS_LOWER_LEVEL_CAMERA_SPEED_2       (FX32_ONE * -100)

// EncounterEffect_Cave_LowerLevel
#define CAVE_LOWER_LEVEL_INTERPOLATION_FRAMES 12
#define CAVE_LOWER_LEVEL_CAMERA_OFFSET        (FX32_ONE * -400)
#define CAVE_LOWER_LEVEL_CAMERA_SPEED         (FX32_ONE * -2)

// EncounterEffect_Cave_HigherLevel
#define CAVE_HIGHER_LEVEL_INTERPOLATION_FRAMES 12
#define CAVE_HIGHER_LEVEL_CAMERA_OFFSET        (FX32_ONE * -800)
#define CAVE_HIGHER_LEVEL_CAMERA_SPEED         (FX32_ONE * -5)

typedef struct GrassEncounterEffect {
    Camera *camera;
    QuadraticInterpolationTaskFX32 camDistanceTask;
    ScreenSliceEffect *screenSliceEfx;
} GrassEncounterEffect;

typedef struct ScreenShakeEffect {
    ScreenScrollManager *screenScrollMgr;
    SysTask *dmaTransferTask;
    u32 dmaCounter;
} ScreenShakeEffect;

typedef struct WaterEncounterEffect {
    ScreenShakeEffect screenShakeEfx;
    s32 counter;
} WaterEncounterEffect;

typedef struct CaveEncounterEffect {
    Camera *camera;
    QuadraticInterpolationTaskFX32 camInterpolation;
} CaveEncounterEffect;

SysTask *ScreenShakeEffect_CreateDMATransferTask(ScreenShakeEffect *screenShake);
void ScreenShakeEffect_DMATransfer(SysTask *task, void *param);
void ScreenShakeEffect_Init(ScreenShakeEffect *screenShake, enum HeapID heapID);
void ScreenShakeEffect_Finish(ScreenShakeEffect *screenShake);
void ScreenShakeEffect_Start(ScreenShakeEffect *screenShake, u8 startX, u8 endX, u16 angleIncrement, fx32 amplitude, s16 shakeSpeed, u32 bg, u32 defaultValue, u32 priority);
void ScreenShakeEffect_InvertBuffer(ScreenShakeEffect *screenShake, u32 interval);

void EncounterEffect_Grass_HigherLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    GrassEncounterEffect *grassEffect = encEffect->param;
    fx32 distance;
    BOOL done;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(GrassEncounterEffect));
        memset(encEffect->param, 0, sizeof(GrassEncounterEffect));
        grassEffect = encEffect->param;
        grassEffect->screenSliceEfx = ScreenSliceEffect_New();
        encEffect->state++;
        break;
    case 1:
        EncounterEffect_Flash(1, 16, -16, &encEffect->effectComplete, 2);
        encEffect->state++;
        break;
    case 2:
        if (encEffect->effectComplete) {
            encEffect->effectComplete = 0;
            encEffect->state++;
            EncounterEffect_ScreenSlice(
                encEffect,
                grassEffect->screenSliceEfx,
                GRASS_HIGHER_LEVEL_PIXELS_PER_SLICE,
                GRASS_HIGHER_LEVEL_INTERPOLATION_FRAMES + 1,
                GRASS_HIGHER_LEVEL_SLICE_START_X_1,
                GRASS_HIGHER_LEVEL_SLICE_END_X_1,
                GRASS_HIGHER_LEVEL_SLICE_START_SPEED_1);
            grassEffect->camera = encEffect->fieldSystem->camera;
            distance = Camera_GetDistance(grassEffect->camera);
            QuadraticInterpolationTaskFX32_Init(
                &grassEffect->camDistanceTask,
                distance,
                distance + GRASS_HIGHER_LEVEL_CAMERA_OFFSET_1,
                GRASS_HIGHER_LEVEL_CAMERA_SPEED_1,
                GRASS_HIGHER_LEVEL_INTERPOLATION_FRAMES);
        }
        break;
    case 3:
        done = QuadraticInterpolationTaskFX32_Update(&grassEffect->camDistanceTask);
        Camera_SetDistance(grassEffect->camDistanceTask.currentValue, grassEffect->camera);

        if (done == TRUE) {
            encEffect->state++;
            ScreenSliceEffect_Modify(
                encEffect,
                grassEffect->screenSliceEfx,
                GRASS_HIGHER_LEVEL_PIXELS_PER_SLICE,
                GRASS_HIGHER_LEVEL_INTERPOLATION_FRAMES,
                GRASS_HIGHER_LEVEL_SLICE_START_X_2,
                GRASS_HIGHER_LEVEL_SLICE_END_X_2,
                GRASS_HIGHER_LEVEL_SLICE_START_SPEED_2);
            grassEffect->camera = encEffect->fieldSystem->camera;
            distance = Camera_GetDistance(grassEffect->camera);
            QuadraticInterpolationTaskFX32_Init(
                &grassEffect->camDistanceTask,
                distance,
                distance + GRASS_HIGHER_LEVEL_CAMERA_OFFSET_2,
                GRASS_HIGHER_LEVEL_CAMERA_SPEED_2,
                GRASS_HIGHER_LEVEL_INTERPOLATION_FRAMES);
        }
        break;
    case 4:
        done = QuadraticInterpolationTaskFX32_Update(&grassEffect->camDistanceTask);
        Camera_SetDistance(grassEffect->camDistanceTask.currentValue, grassEffect->camera);

        if (done == TRUE && EncounterEffect_GetHBlankFlag(encEffect) == TRUE) {
            encEffect->state++;
        }
        break;
    case 5:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        G2_SetBG0Offset(0, 0);
        G2_SetBG1Offset(0, 0);
        G2_SetBG2Offset(0, 0);
        G2_SetBG3Offset(0, 0);

        if (encEffect->done != NULL) {
            *(encEffect->done) = 1;
        }

        ScreenSliceEffect_Delete(grassEffect->screenSliceEfx);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    default:
        break;
    }
}

void EncounterEffect_Grass_LowerLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    GrassEncounterEffect *grassEffect = encEffect->param;
    fx32 distance;
    BOOL done;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(GrassEncounterEffect));
        memset(encEffect->param, 0, sizeof(GrassEncounterEffect));
        grassEffect = encEffect->param;
        grassEffect->screenSliceEfx = ScreenSliceEffect_New();
        encEffect->state++;
        break;
    case 1:
        EncounterEffect_Flash(1, -16, -16, &encEffect->effectComplete, 2);
        encEffect->state++;
        break;
    case 2:
        if (encEffect->effectComplete) {
            encEffect->effectComplete = FALSE;
            encEffect->state++;
            EncounterEffect_ScreenSlice(
                encEffect,
                grassEffect->screenSliceEfx,
                GRASS_LOWER_LEVEL_PIXELS_PER_SLICE,
                GRASS_LOWER_LEVEL_INTERPOLATION_FRAMES + 1,
                GRASS_LOWER_LEVEL_SLICE_START_X_1,
                GRASS_LOWER_LEVEL_SLICE_END_X_1,
                GRASS_LOWER_LEVEL_SLICE_START_SPEED_1);
            grassEffect->camera = encEffect->fieldSystem->camera;
            distance = Camera_GetDistance(grassEffect->camera);
            QuadraticInterpolationTaskFX32_Init(
                &grassEffect->camDistanceTask,
                distance,
                distance + GRASS_LOWER_LEVEL_CAMERA_OFFSET_1,
                GRASS_LOWER_LEVEL_CAMERA_SPEED_1,
                GRASS_LOWER_LEVEL_INTERPOLATION_FRAMES);
        }
        break;
    case 3:
        done = QuadraticInterpolationTaskFX32_Update(&grassEffect->camDistanceTask);
        Camera_SetDistance(grassEffect->camDistanceTask.currentValue, grassEffect->camera);

        if (done == TRUE) {
            encEffect->state++;
            ScreenSliceEffect_Modify(
                encEffect,
                grassEffect->screenSliceEfx,
                GRASS_LOWER_LEVEL_PIXELS_PER_SLICE,
                GRASS_LOWER_LEVEL_INTERPOLATION_FRAMES,
                GRASS_LOWER_LEVEL_SLICE_START_X_2,
                GRASS_LOWER_LEVEL_SLICE_END_X_2,
                GRASS_LOWER_LEVEL_SLICE_START_SPEED_2);
            grassEffect->camera = encEffect->fieldSystem->camera;
            distance = Camera_GetDistance(grassEffect->camera);
            QuadraticInterpolationTaskFX32_Init(
                &grassEffect->camDistanceTask,
                distance,
                distance + GRASS_LOWER_LEVEL_CAMERA_OFFSET_2,
                GRASS_LOWER_LEVEL_CAMERA_SPEED_2,
                GRASS_LOWER_LEVEL_INTERPOLATION_FRAMES);
        }
        break;
    case 4:
        done = QuadraticInterpolationTaskFX32_Update(&grassEffect->camDistanceTask);
        Camera_SetDistance(grassEffect->camDistanceTask.currentValue, grassEffect->camera);

        if (done == TRUE && EncounterEffect_GetHBlankFlag(encEffect) == TRUE) {
            encEffect->state++;
        }
        break;
    case 5:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);

        G2_SetBG0Offset(0, 0);
        G2_SetBG1Offset(0, 0);
        G2_SetBG2Offset(0, 0);
        G2_SetBG3Offset(0, 0);

        if (encEffect->done != NULL) {
            *(encEffect->done) = TRUE;
        }

        ScreenSliceEffect_Delete(grassEffect->screenSliceEfx);
        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        break;
    default:
        break;
    }
}

void EncounterEffect_Water_LowerLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    WaterEncounterEffect *waterEffect = encEffect->param;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(WaterEncounterEffect));
        memset(encEffect->param, 0, sizeof(WaterEncounterEffect));
        waterEffect = encEffect->param;
        ScreenShakeEffect_Init(&waterEffect->screenShakeEfx, HEAP_ID_FIELD1);
        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);
        encEffect->state++;
        break;
    case 1:
        EncounterEffect_Flash(1, -16, -16, &encEffect->effectComplete, 2);
        waterEffect->counter = 10;
        encEffect->state++;
        break;
    case 2:
        waterEffect->counter--;

        if (waterEffect->counter < 0) {
            encEffect->state++;
            waterEffect->counter = 12;
            ScreenShakeEffect_Start(&waterEffect->screenShakeEfx, 0, 191, (0xffff / 192) * 2, FX32_CONST(12), 800, REG_BG0HOFS_ADDR, 0, 5 - 1);
        }
        break;
    case 3:
        waterEffect->counter--;

        if (waterEffect->counter < 0) {
            encEffect->state++;
        }
        break;
    case 4:
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_UNK_30, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;
    case 5:
        if (IsScreenFadeDone()) {
            encEffect->state++;
        }
        break;
    case 6:
        ScreenShakeEffect_Finish(&waterEffect->screenShakeEfx);
        HBlankSystem_Start(encEffect->fieldSystem->unk_04->hBlankSystem);

        if (encEffect->done != NULL) {
            *(encEffect->done) = TRUE;
        }

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        break;
    }
}

void EncounterEffect_Water_HigherLevel(SysTask *task, void *param)
{
    EncounterEffect *encEffect = param;
    WaterEncounterEffect *waterEffect = encEffect->param;

    switch (encEffect->state) {
    case 0:
        encEffect->param = Heap_Alloc(HEAP_ID_FIELD1, sizeof(WaterEncounterEffect));
        memset(encEffect->param, 0, sizeof(WaterEncounterEffect));
        waterEffect = encEffect->param;
        ScreenShakeEffect_Init(&waterEffect->screenShakeEfx, HEAP_ID_FIELD1);
        HBlankSystem_Stop(encEffect->fieldSystem->unk_04->hBlankSystem);
        encEffect->state++;
        break;
    case 1:
        EncounterEffect_Flash(1, 16, -16, &encEffect->effectComplete, 2);
        waterEffect->counter = 10;
        encEffect->state++;
        break;
    case 2:
        waterEffect->counter--;

        if (waterEffect->counter < 0) {
            encEffect->state++;
            waterEffect->counter = 12;
            ScreenShakeEffect_Start(&waterEffect->screenShakeEfx, 0, 191, (0xffff / 192) * 3, FX32_CONST(15), 800, REG_BG0HOFS_ADDR, 0, 5 - 1);
        }
        break;
    case 3:
        waterEffect->counter--;

        if (waterEffect->counter < 0) {
            encEffect->state++;
        }
        break;
    case 4:
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_UNK_30, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_FIELD1);
        encEffect->state++;
        break;
    case 5:
        if (IsScreenFadeDone()) {
            encEffect->state++;
        }
        break;
    case 6:
        ScreenShakeEffect_Finish(&waterEffect->screenShakeEfx);
        HBlankSystem_Start(encEffect->fieldSystem->unk_04->hBlankSystem);

        if (encEffect->done != NULL) {
            *(encEffect->done) = TRUE;
        }

        Heap_FreeExplicit(HEAP_ID_FIELD1, encEffect->param);
        SysTask_FinishAndFreeParam(task);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        break;
    }
}

SysTask *ScreenShakeEffect_CreateDMATransferTask(ScreenShakeEffect *screenShakeEfx);

void ScreenShakeEffect_DMATransfer(SysTask *task, void *param);

void ScreenShakeEffect_Init(ScreenShakeEffect *screenShake, enum HeapID heapID);

void ScreenShakeEffect_Finish(ScreenShakeEffect *screenShake);

void ScreenShakeEffect_Start(ScreenShakeEffect *screenShake, u8 startX, u8 endX, u16 angleIncrement, fx32 amplitude, s16 shakeSpeed, u32 bg, u32 defaultValue, u32 priority);

void ScreenShakeEffect_InvertBuffer(ScreenShakeEffect *screenShake, u32 interval);

void EncounterEffect_Cave_LowerLevel(SysTask *task, void *param);

void EncounterEffect_Cave_HigherLevel(SysTask *task, void *param);

typedef struct TrainerGrassEncounterEffect {
    QuadraticInterpolationTaskFX32 pokeballScale;
    LinearInterpolationTaskS32 pokeballRotation;
    QuadraticInterpolationTaskFX32 unk_2C;
    ScreenSliceEffect *screenSliceEfx;
    UnkStruct_ov5_021DE47C unk_48;
    UnkStruct_ov5_021DE5A4 unk_1E8;
    Sprite *pokeballSprites[2];
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_228;
    s32 unk_240;
} TrainerGrassEncounterEffect;

typedef struct {
    LinearInterpolationTaskFX32 unk_00;
    LinearInterpolationTaskS32 unk_14;
    ScreenSplitEffect *unk_28;
    UnkStruct_ov5_021DE47C unk_2C;
    UnkStruct_ov5_021DE5A4 unk_1CC;
    Sprite *unk_200[2];
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_20C;
    s32 unk_224;
} UnkStruct_ov5_021E2EB0;

typedef struct {
    QuadraticInterpolationTaskFX32 unk_00;
    LinearInterpolationTaskS32 unk_18;
    LinearInterpolationTaskS32 unk_2C;
    ScreenShakeEffect unk_40;
    BOOL unk_4C;
    UnkStruct_ov5_021DE47C unk_50;
    UnkStruct_ov5_021DE5A4 unk_1F0;
    Sprite *unk_224[2];
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_230;
    s32 unk_248;
} UnkStruct_ov5_021E31A4;

typedef struct {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_1A0;
    Sprite *unk_1D4[3];
    LinearInterpolationTaskS32 unk_1E0[3];
    LinearInterpolationTaskS32 unk_21C[3];
    UnkStruct_ov5_021DE6BC *unk_258[3];
    BOOL unk_264[3];
    Window *unk_270;
    ScreenShakeEffect unk_274;
    BOOL unk_280;
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_288;
    s32 unk_2A0;
} UnkStruct_ov5_021E3560;

typedef struct {
    QuadraticInterpolationTaskFX32 unk_00;
    QuadraticInterpolationTaskFX32 unk_18;
    QuadraticInterpolationTaskFX32 unk_30;
    LinearInterpolationTaskS32 unk_48;
    UnkStruct_ov5_021DE47C unk_5C;
    UnkStruct_ov5_021DE5A4 unk_1FC;
    Sprite *unk_230;
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_238;
    s32 unk_250;
} UnkStruct_ov5_021E3AD0;

typedef struct {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_1A0;
    Sprite *unk_1D4[3];
    LinearInterpolationTaskS32 unk_1E0[3];
    LinearInterpolationTaskS32 unk_21C[3];
    BOOL unk_258[3];
    Window *unk_264;
    UnkStruct_ov5_021DE928 *unk_268;
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_270;
    s16 unk_288;
} UnkStruct_ov5_021E3D8C;

void EncounterEffect_Trainer_Grass_LowerLevel(SysTask *task, void *param);

void EncounterEffect_Trainer_Grass_HigherLevel(SysTask *param0, void *param1);

void EncounterEffect_Trainer_Water_LowerLevel(SysTask *param0, void *param1);

void EncounterEffect_Trainer_Water_HigherLevel(SysTask *param0, void *param1);

void EncounterEffect_Trainer_Cave_LowerLevel(SysTask *param0, void *param1);

void EncounterEffect_Trainer_Cave_HigherLevel(SysTask *param0, void *param1);

typedef struct {
    LinearInterpolationTaskS32 unk_00;
    QuadraticInterpolationTaskFX32 unk_14;
    UnkStruct_ov5_021DE47C unk_2C;
    UnkStruct_ov5_021DE5A4 unk_1CC;
    Sprite *unk_200;
    s32 unk_204;
} UnkStruct_ov5_021E4260;

typedef struct {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_1A0;
    Sprite *unk_1D4[4];
    QuadraticInterpolationTaskFX32 unk_1E4[2];
} UnkStruct_ov5_021E44C0;

void EncounterEffect_Frontier(SysTask *param0, void *param1);

void EncounterEffect_Double(SysTask *param0, void *param1);

extern const s32 Unk_ov5_021F9E94[6][8];

typedef struct {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_1A0;
    Sprite *unk_1D4[6];
    QuadraticInterpolationTaskFX32 unk_1EC[6];
    QuadraticInterpolationTaskFX32 unk_27C[6];
    QuadraticInterpolationTaskFX32 unk_30C[6];
    LinearInterpolationTaskS32 unk_39C[6];
    BOOL unk_414[6];
    s32 unk_42C;
    s32 unk_430;
} UnkStruct_ov5_021E4738;

typedef struct {
    Window *unk_00;
    UnkStruct_ov5_021DEC18 *unk_04;
    UnkStruct_ov5_021DE47C unk_08;
    UnkStruct_ov5_021DE5A4 unk_1A8;
    Sprite *unk_1DC;
    LinearInterpolationTaskS32 unk_1E0;
    LinearInterpolationTaskS32 unk_1F4;
    LinearInterpolationTaskS32 unk_208;
    s32 unk_21C;
} UnkStruct_ov5_021E4B3C;

void EncounterEffect_GalacticGrunt(SysTask *param0, void *param1);

void EncounterEffect_GalacticBoss(SysTask *param0, void *param1);

typedef struct LegendaryEncounterCameraParam {
    u32 distance;
    u16 angleX;
    u16 angleY;
    u16 fov;
    u16 frameDelay;
} LegendaryEncounterCameraParam;

extern const LegendaryEncounterCameraParam sLegendaryEncounterCameraParams[16];

typedef struct MythicalEncounterEffect {
    FieldMotionBlur *motionBlur;
    Camera *unused;
    u32 cameraState;
    s32 frameDelay;
} MythicalEncounterEffect;

typedef struct LegendaryEncounterEffect {
    FieldMotionBlur *motionBlur;
    Camera *unused;
    LinearInterpolationTaskS32 fovInterpolation;
    QuadraticInterpolationTaskFX32 distanceInterpolation;
    s32 frameDelay;
} LegendaryEncounterEffect;

void EncounterEffect_SetLegendaryEncounterCamera(FieldSystem *fieldSystem, const LegendaryEncounterCameraParam *param);

void EncounterEffect_Mythical(SysTask *task, void *param);

void EncounterEffect_Legendary(SysTask *task, void *param);

typedef struct GymLeaderEncounterParam {
    fx32 endX;
    u32 trainerID;
    u16 trainerClass;
    u16 unused; // this was likely meant to be a flip flag
    // The rest are NARC indices
    u8 mugshotPlttIdx;
    u8 mugshotTileIdx;
    u8 mugshotCellIdx;
    u8 mugshotAnimIdx;
    u8 bannerPlttIdx;
    u8 bannerTileIdx;
    u8 bannerTilemapIdx;
    u8 padding;
} GymLeaderEncounterParam;

#define GYM_LEADER(NAME) (TRAINER_CLASS_LEADER_##NAME - TRAINER_CLASS_LEADER_ROARK)

extern const GymLeaderEncounterParam sGymLeaderEncounterParams[8];

typedef struct EliterFourChampionEncounterParam {
    u16 mugshotPlttIdx;
    u8 bannerPlttIdx;
    u8 facePanFrames;
    u16 trainerClass;
    u16 trainerID;
} EliterFourChampionEncounterParam;

extern const EliterFourChampionEncounterParam sEliteFourChampionEncounterParams[5];

typedef struct {
    s16 unk_00;
    s16 unk_02;
    Sprite *unk_04[4];
    LinearInterpolationTaskFX32 unk_14[4];
} UnkStruct_ov5_021E5128;

typedef struct {
    QuadraticInterpolationTaskFX32 unk_00;
    LinearInterpolationTaskS32 unk_18;
    LinearInterpolationTaskFX32 unk_2C;
    UnkStruct_ov5_021DED04 *unk_40;
    UnkStruct_ov5_021DE47C unk_44;
    UnkStruct_ov5_021DE5A4 unk_1E4[2];
    Sprite *mugshotSprite;
    UnkStruct_ov5_021E5128 unk_250;
    UnkStruct_ov5_021E52A8_sub1 unk_2B4;
    UnkStruct_ov5_021E52A8_sub2 unk_2BC;
    Window unk_2E0;
    BOOL unk_2F0;
    s32 unk_2F4;
    s32 unk_2F8;
} GymLeaderEncounterEffect;

typedef struct {
    QuadraticInterpolationTaskFX32 unk_00;
    QuadraticInterpolationTaskFX32 unk_18;
    QuadraticInterpolationTaskFX32 unk_30;
    LinearInterpolationTaskS32 unk_48;
    UnkStruct_ov5_021DE47C unk_5C;
    UnkStruct_ov5_021DE5A4 unk_1FC[4];
    Sprite *unk_2CC[4];
    VecFx32 unk_2DC;
    VecFx32 unk_2E8;
    UnkStruct_ov5_021E5128 unk_2F4;
    Window unk_358;
    u32 unk_368;
    s32 unk_36C;
    s32 unk_370;
} UnkStruct_ov5_021E5890;

void ov5_021E5128(UnkStruct_ov5_021E5128 *param0, UnkStruct_ov5_021DE47C *param1, UnkStruct_ov5_021DE5A4 *param2, fx32 param3, fx32 param4, u32 param5);

void ov5_021E519C(UnkStruct_ov5_021E5128 *param0);

BOOL ov5_021E51B4(UnkStruct_ov5_021E5128 *param0);

String *EncounterEffect_GetGymLeaderName(u32 trainerID, enum HeapID heapID);

BOOL EncounterEffect_GymLeader(EncounterEffect *encEffect, enum HeapID heapID, const GymLeaderEncounterParam *param);

void EncounterEffect_LeaderRoark(SysTask *task, void *param);

void EncounterEffect_LeaderGardenia(SysTask *task, void *param);

void EncounterEffect_LeaderWake(SysTask *task, void *param);

void EncounterEffect_LeaderMaylene(SysTask *task, void *param);

void EncounterEffect_LeaderFantina(SysTask *task, void *param);

void EncounterEffect_LeaderCandice(SysTask *task, void *param);

void EncounterEffect_LeaderByron(SysTask *task, void *param);

void EncounterEffect_LeaderVolkner(SysTask *task, void *param);

u32 FieldSystem_GetTrainerGender(FieldSystem *fieldSystem);

BOOL EncounterEffect_EliteFourChampion(EncounterEffect *encEffect, enum HeapID heapID, const EliterFourChampionEncounterParam *param);

void EncounterEffect_EliteFourAaron(SysTask *task, void *param);

void EncounterEffect_EliteFourBertha(SysTask *task, void *param);

void EncounterEffect_EliteFourFlint(SysTask *task, void *param);

void EncounterEffect_EliteFourLucian(SysTask *task, void *param);

void EncounterEffect_ChampionCynthia(SysTask *task, void *param);
