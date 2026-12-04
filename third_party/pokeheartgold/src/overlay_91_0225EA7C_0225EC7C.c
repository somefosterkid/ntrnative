#include "global.h"
#include "unk_0200A090.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "sprite.h"
#include "sys_task.h"
#include "system.h"
#include "unk_02009D48.h"
#include "g2d_renderer.h"
#include "overlay_91_unk_struct_ov115_02260d78.h"
#include "pm_string.h"
#include "player_data.h"
#include "unk_02013534.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"
#include "screen_fade_internal.h"

typedef struct System System;

struct Camera;

struct CharTransferAllocation;

struct Field3DModelAnimation;

struct Field3dModel;

struct Field3dObject;

struct TextOBJ;

struct G3DPipelineBuffers;

struct MsgData;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct System;

struct TouchPadDataBuffer;

struct PlayerProfile;

struct UnkStruct_02012744_t;

struct UnkStruct_02012B20_t;

struct UnkStruct_ov114_02025CAD4_t;

struct UnkStruct_ov115_02260D78_t;

struct Window;

typedef struct UnkStruct_02012B20_t UnkStruct_02012B20;

typedef struct CharTransferAllocation {
    u32 size;
    u32 offset;
    u16 vramType;
    u16 atEnd;
} CharTransferAllocation;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef void (*UnkCallback)(void);

enum ButtonMode {
    BUTTON_MODE_NORMAL = 0,
    BUTTON_MODE_START_IS_X = 1,
    BUTTON_MODE_SWAP_XY = 2,
    BUTTON_MODE_L_IS_A = 3,
};


typedef struct {
    Field3dModel unk_00[5];
    Field3dModel unk_50;
    SpriteResource *unk_60[4];
    SpriteResourcesHeader unk_70;
} UnkStruct_ov115_02264A40;

typedef struct {
    Sprite *unk_00;
    Field3dObject unk_04;
    Field3dObject unk_7C;
    BOOL unk_F4;
    const UnkStruct_ov115_022622F8 *unk_F8;
    u16 unk_FC;
    u16 unk_FE;
    u16 unk_100;
    u16 unk_102;
    s16 unk_104;
} UnkStruct_ov115_022647A0;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    UnkStruct_ov115_02261304 unk_08;
} UnkStruct_ov115_02261ADC_sub1;

BOOL ov91_0225ED6C(UnkStruct_ov115_02260D78 *param0);

void ov91_0225EDC8(UnkStruct_ov115_02262CA4 *param0, NNSG2dSVec2 param1);

void ov91_02260CB4(UnkStruct_ov115_02264BA0 *param0);

void ov91_022614D4(UnkStruct_ov115_022653CC *param0);

void ov91_0225EC7C(UnkStruct_ov115_02260D78 *param0);

void ov91_0225EC7C(UnkStruct_ov115_02260D78 *param0) {
    NNSG2dSVec2 v0;
    BOOL v1;

    if (param0->unk_20.unk_00 == 0) {
        v1 = ov91_0225ED6C(param0);

        if (v1 == 1) {
            param0->unk_20.unk_00 = 1;

            ov91_02260CB4(&param0->unk_1AB4.unk_6A34);
            ov91_022614D4(&param0->unk_1AB4.unk_758);
        }
    }

    if (param0->unk_20.unk_00 == 1) {
        if (param0->unk_86EC.bufferSize == 1) {
            v0.x = param0->unk_86EC.buffer[0].x;
            v0.y = param0->unk_86EC.buffer[0].y;
            ov91_0225EDC8(&param0->unk_20, v0);
        } else if (param0->unk_86EC.bufferSize >= 2) {
            v0.x = param0->unk_86EC.buffer[0].x;
            v0.y = param0->unk_86EC.buffer[0].y;
            ov91_0225EDC8(&param0->unk_20, v0);
            v0.x = param0->unk_86EC.buffer[param0->unk_86EC.bufferSize - 1].x;
            v0.y = param0->unk_86EC.buffer[param0->unk_86EC.bufferSize - 1].y;
            ov91_0225EDC8(&param0->unk_20, v0);
        } else {
            v0.x = gSystem.touchX;
            v0.y = gSystem.touchY;
            ov91_0225EDC8(&param0->unk_20, v0);
        }
    }
}
