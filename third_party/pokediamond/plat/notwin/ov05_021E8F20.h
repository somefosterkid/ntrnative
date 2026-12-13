/* D/P overlay 5 trainer encounter effects (asm file ov05_021E8F20): structs of EncounterEffect_Trainer_* (no Platinum twin) and the D/P
 * signatures of the sprite-collection helpers (Platinum's take a NARC first). Needs the D/P layer (plat/build_dp). */
#ifndef DP_NOTWIN_OV05_021E8F20_H
#define DP_NOTWIN_OV05_021E8F20_H

#include "field/field_system.h"
#include "overlay005/encounter_effect.h"
#include "overlay005/linear_interpolation_task_fx32.h"
#include "overlay005/linear_interpolation_task_s32.h"
#include "overlay005/quadratic_interpolation_task_fx32.h"
#include "overlay005/struct_ov5_021DE47C.h"
#include "overlay005/struct_ov5_021DE5A4.h"

#include "camera.h"
#include "screen_scroll_manager.h"
#include "sprite.h"
#include "sys_task_manager.h"

/* ov5_021DE4CC with the D/P signature (no NARC): the encounter effect NARC is opened inside */
void ov05_021E3E64(UnkStruct_ov5_021DE47C *spriteCollection, UnkStruct_ov5_021DE5A4 *resources, u32 charIdx, u32 plttCount, u32 plttIdx, u32 cellIdx, u32 animIdx, u32 resourceID);

typedef struct ScreenShakeEffect {
    ScreenScrollManager *screenScrollMgr;
    SysTask *dmaTransferTask;
    u32 dmaCounter;
} ScreenShakeEffect;

void ScreenShakeEffect_Init(ScreenShakeEffect *screenShake, enum HeapID heapID);
void ScreenShakeEffect_Finish(ScreenShakeEffect *screenShake);
void ScreenShakeEffect_Start(ScreenShakeEffect *screenShake, u8 startX, u8 endX, u16 angleIncrement, fx32 amplitude, s16 shakeSpeed, u32 bg, u32 defaultValue, u32 priority);
void ScreenShakeEffect_InvertBuffer(ScreenShakeEffect *screenShake, u32 interval);

typedef struct CaveEncounterEffect {
    Camera *camera;
    QuadraticInterpolationTaskFX32 camInterpolation;
} CaveEncounterEffect;

typedef struct TrainerGrassHigherEncounterEffect {
    LinearInterpolationTaskFX32 unk_00;
    LinearInterpolationTaskS32 unk_14;
    ScreenSplitEffect *unk_28;
    UnkStruct_ov5_021DE47C unk_2C;
    UnkStruct_ov5_021DE5A4 unk_168;
    Sprite *unk_19C[2];
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_1A8;
    s32 unk_1C0;
} TrainerGrassHigherEncounterEffect;

typedef struct TrainerWaterLowerEncounterEffect {
    QuadraticInterpolationTaskFX32 unk_00;
    LinearInterpolationTaskS32 unk_18;
    LinearInterpolationTaskS32 unk_2C;
    ScreenShakeEffect unk_40;
    BOOL unk_4C;
    UnkStruct_ov5_021DE47C unk_50;
    UnkStruct_ov5_021DE5A4 unk_18C;
    Sprite *unk_1C0[2];
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_1CC;
    s32 unk_1E4;
} TrainerWaterLowerEncounterEffect;

typedef struct CaveLowerEncounterEffect {
    QuadraticInterpolationTaskFX32 unk_00;
    QuadraticInterpolationTaskFX32 unk_18;
    QuadraticInterpolationTaskFX32 unk_30;
    LinearInterpolationTaskS32 unk_48;
    UnkStruct_ov5_021DE47C unk_5C;
    UnkStruct_ov5_021DE5A4 unk_198;
    Sprite *unk_1CC;
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_1D4;
    s32 unk_1EC;
} CaveLowerEncounterEffect;

typedef struct GalacticBossEncounterEffect {
    Window *unk_00;
    UnkStruct_ov5_021DEC18 *unk_04;
    UnkStruct_ov5_021DE47C unk_08;
    UnkStruct_ov5_021DE5A4 unk_144;
    Sprite *unk_178;
    LinearInterpolationTaskS32 unk_17C;
    LinearInterpolationTaskS32 unk_190;
    LinearInterpolationTaskS32 unk_1A4;
    s32 unk_1B8;
} GalacticBossEncounterEffect;

typedef struct TrainerCaveHigherEncounterEffect {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_13C;
    Sprite *unk_170[3];
    LinearInterpolationTaskS32 unk_17C[3];
    LinearInterpolationTaskS32 unk_1B8[3];
    s32 unk_1F4[3];
    Window *unk_200;
    UnkStruct_ov5_021DE928 *unk_204;
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_20C;
    s16 unk_224;
} TrainerCaveHigherEncounterEffect;

typedef struct TrainerWaterHigherEncounterEffect {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_13C;
    Sprite *unk_170[3];
    LinearInterpolationTaskS32 unk_17C[3];
    LinearInterpolationTaskS32 unk_1B8[3];
    UnkStruct_ov5_021DE6BC *unk_1F4[3];
    s32 unk_200[3];
    Window *unk_20C;
    ScreenShakeEffect unk_210;
    s32 unk_21C;
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_224;
    s32 unk_23C;
} TrainerWaterHigherEncounterEffect;

typedef struct GalacticGruntEncounterEffect {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_13C;
    Sprite *unk_170[6];
    QuadraticInterpolationTaskFX32 unk_188[6];
    QuadraticInterpolationTaskFX32 unk_218[6];
    QuadraticInterpolationTaskFX32 unk_2A8[6];
    LinearInterpolationTaskS32 unk_338[6];
    s32 unk_3B0[6];
    s32 unk_3C8;
    s32 unk_3CC;
} GalacticGruntEncounterEffect;

/* D/P overlay 5 table of EncounterEffect_GalacticGrunt: 6 rows of 8 words (asm data ov05_021F7A38) */
extern const s32 ov05_021F7A38[6][8];

typedef struct FrontierEncounterEffect {
    LinearInterpolationTaskS32 unk_00;
    QuadraticInterpolationTaskFX32 unk_14;
    UnkStruct_ov5_021DE47C unk_2C;
    UnkStruct_ov5_021DE5A4 unk_168;
    Sprite *unk_19C;
    s32 unk_1A0;
} FrontierEncounterEffect;

typedef struct DoubleEncounterEffect {
    UnkStruct_ov5_021DE47C unk_00;
    UnkStruct_ov5_021DE5A4 unk_13C;
    Sprite *unk_170[4];
    QuadraticInterpolationTaskFX32 unk_180[2];
} DoubleEncounterEffect;

typedef struct TrainerGrassLowerEncounterEffect {
    QuadraticInterpolationTaskFX32 pokeballScale;
    LinearInterpolationTaskS32 pokeballRotation;
    QuadraticInterpolationTaskFX32 unk_2C;
    ScreenSliceEffect *screenSliceEfx;
    UnkStruct_ov5_021DE47C unk_48;
    UnkStruct_ov5_021DE5A4 unk_184;
    Sprite *pokeballSprites[2];
    Camera *camera;
    QuadraticInterpolationTaskFX32 unk_1C4;
    s32 unk_1DC;
} TrainerGrassLowerEncounterEffect;

#endif /* DP_NOTWIN_OV05_021E8F20_H */
