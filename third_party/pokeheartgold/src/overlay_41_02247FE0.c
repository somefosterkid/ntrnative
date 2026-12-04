#include "global.h"
#include "overlay_41_unk_struct_ov22_02259560.h"
#include "filesystem_files_def.h"
#include "pokemon_types_def.h"
#include "pokepic.h"
#include "bg_window.h"
#include "field/overlay_01_021FB878.h"
#include "overlay_41.h"
#include "overlay_41_unk_struct_ov22_02259484.h"
#include "software_sprite.h"
#include "overlay_41_unk_struct_ov22_02254de0.h"
#include "overlay_41_unk_struct_ov22_022597BC.h"

struct BgConfig;
struct Pokemon;
struct Pokepic;
struct PokepicManager;
struct PokepicDrawParam;
struct PoseStep;
struct SoftwareSprite;
struct SoftwareSpriteChars;
struct SoftwareSpriteManager;
struct SoftwareSpritePalette;
struct SysTask;
struct SysTaskQueue;
typedef struct {
    UnkStruct_ov22_02259484 *unk_00;
    UnkStruct_ov22_02259560 unk_04;
    UnkStruct_ov22_02259560 unk_14;
    int unk_24;
    int unk_28;
} UnkStruct_ov22_02257964_sub1;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_ov22_022596B0;
typedef void(PokemonSpriteCallback)(Pokepic *, PokepicDrawParam *);
typedef union {
    struct {
        u8 top;
        u8 bottom;
        u8 left;
        u8 right;
    } rect;

    struct {
        u8 code;
        u8 x;
        u8 y;
        u8 r;
    } circle;
} TouchScreenRect, TouchscreenHitbox;
typedef struct {
    Pokepic *unk_00;
    TouchscreenHitbox unk_04;
    UnkStruct_ov22_022596B0 unk_08;
    Pokemon *unk_0C;
} UnkStruct_020298D8;
typedef struct SoftwareSpriteChars SoftwareSpriteChars;
typedef struct SoftwareSpritePalette SoftwareSpritePalette;
typedef struct SoftwareSpriteManager SoftwareSpriteManager;
typedef struct {
    SoftwareSpriteManager *unk_00;
    SoftwareSpriteChars **unk_04;
    SoftwareSpritePalette **unk_08;
    u8 *unk_0C;
    PokepicManager *unk_10;
    BgConfig *unk_14;
    UnkStruct_ov22_02254DE0 *unk_18;
    UnkStruct_ov22_022597BC unk_1C;
    int unk_48;
    UnkStruct_020298D8 unk_4C;
} UnkStruct_ov22_02257964_sub2;
typedef struct {
    UnkStruct_ov22_02257964_sub1 unk_00;
    UnkStruct_ov22_02257964_sub2 unk_2C;
} UnkStruct_ov22_02257964;
void ov41_02249604(UnkStruct_020298D8 *param0, PokepicManager *param1, Pokemon *param2, PokepicTemplate *param3, enum HeapID param4, BOOL param5);
void ov41_02249A50(UnkStruct_ov22_02259560 *param0, UnkStruct_ov22_02259560 *param1);
void ov41_02249A60(UnkStruct_ov22_02259560 *arg0);
void ov41_022496E8(Field3dModel *model);
typedef struct PoseStep PoseStep;
typedef struct CutsceneModel {
    Field3dObject object;
    Field3dModel model;
    Field3DModelAnimation anims[10];
    fx32 scale;
    fx32 animSpeed;
    int pose;
    int poseFrame;
    BOOL playing;
    BOOL looping;
    BOOL loopSecondaryAnim;
    BOOL playSecondaryAnim;
    BOOL useAllAnimTracks;
    BOOL loaded;
    int poseRepeatsLeft;
    int poseRepeatCount;
    int poseStepIndex;
    PoseStep *poseSteps;
} CutsceneModel;

void ov41_02247FE0(UnkStruct_ov22_02257964 *param0, Pokemon *param1, PokepicTemplate *param2, enum HeapID param3);
void ov41_02247FFC(UnkStruct_ov22_02257964 *param0, Pokemon *param1, PokepicTemplate *param2, enum HeapID param3);
void ov41_02248020(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1);
void ov41_02248030(void *arg0);
void ov41_02248038(CutsceneModel *model);

void ov41_02247FE0(UnkStruct_ov22_02257964 *param0, Pokemon *param1, PokepicTemplate *param2, enum HeapID param3) {
    ov41_022495F0(&param0->unk_2C.unk_4C, param0->unk_2C.unk_10, param1, param2, param3);
}

void ov41_02247FFC(UnkStruct_ov22_02257964 *param0, Pokemon *param1, PokepicTemplate *param2, enum HeapID param3) {
    ov41_02249604(&param0->unk_2C.unk_4C, param0->unk_2C.unk_10, param1, param2, param3, 1);
}

void ov41_02248020(UnkStruct_ov22_02257964 *param0, UnkStruct_ov22_02259560 *param1) {
    ov41_02249A50(param1, param0->unk_00.unk_14.unk_0C);
}

void ov41_02248030(void *arg0) {
    ov41_02249A60(arg0);
}

void ov41_02248038(CutsceneModel *model) {
    ov41_022496E8(&model->model);
}
