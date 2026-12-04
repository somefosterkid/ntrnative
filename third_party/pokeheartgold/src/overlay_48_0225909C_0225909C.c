#include "global.h"

#include "constants/heap.h"

#include "camera.h"
#include "filesystem.h"
#include "options.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_02005D10.h"
#include "unk_0200A090.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "overlay_45_wifi_plaza_system.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "screen_fade_internal.h"
#include "overlay_48_unk_struct_ov69_0225ddc8.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "field/field_3d_model.h"
#include "msgdata.h"
#include "yes_no_prompt.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"
#include "overlay_48_unk_struct_ov69_0225ce64.h"

struct BgConfig;

struct G3DPipelineBuffers;

struct MsgData;

struct MessageFormat;

struct SysTaskQueue;

struct WiFiHistory;

struct YesNoPrompt;

typedef struct WiFiHistory WiFiHistory;

enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

typedef void (*UnkCallback)(void);

enum ButtonMode {
    BUTTON_MODE_NORMAL = 0,
    BUTTON_MODE_START_IS_X = 1,
    BUTTON_MODE_SWAP_XY = 2,
    BUTTON_MODE_L_IS_A = 3,
};

















u32 ov48_02258D54(UnkStruct_ov69_0225CE64 *param0, int param1, int param2);

BOOL ov48_02259188(const UnkStruct_ov69_0225CE64 *param0, UnkStruct_ov69_0225E0C0 *param1);

BOOL ov48_022593B4(UnkStruct_ov69_0225CE64 *param0, u8 param1, u8 param2);

void ov48_02259DA0(UnkStruct_ov69_0225DC48 *param0);

BOOL ov48_0225A20C(UnkStruct_ov69_0225E084 *param0, const UnkStruct_ov69_0225E0C0 *param1);

BOOL ov48_0225A244(const UnkStruct_ov69_0225E084 *param0, const UnkStruct_ov69_0225E0C0 *param1);

u32 ov48_0225909C(UnkStruct_ov69_0225CE64 *param0);

u32 ov48_0225909C(UnkStruct_ov69_0225CE64 *param0) {
    u32 v0;
    BOOL v1;

    ov48_02259DA0(&param0->unk_BC44);

    if (param0->unk_BC44.unk_00 & 0x0002) {
        PlaySE(1501);
        return 2;
    } else {
        if (gSystem.newKeys & 0x0400) {
            {
                UnkStruct_ov69_0225E0C0 v2;

                v1 = ov48_02259188(param0, &v2);

                if (v1 == 1) {
                    v1 = ov48_0225A244(&param0->unk_BC70, &v2);

                    if (v1 == 0) {
                        v1 = ov48_0225A20C(&param0->unk_BC70, &v2);

                        if (v1 == 0) {
                            (void)0;
                        } else {
                            ov48_022593B4(param0, v2.unk_04, v2.unk_08);
                            PlaySE(1494);
                        }
                    }
                }
            }
        } else {
            v0 = ov48_02258D54(param0, gSystem.newKeys, gSystem.heldKeys);
        }
    }

    return v0;
}
