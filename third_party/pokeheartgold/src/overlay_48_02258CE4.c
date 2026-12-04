#include "global.h"

#include "overlay_48.h"
#include "system.h"
#include "constants/heap.h"
#include "field/overlay_01_021FB878.h"
#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "options.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "unk_02026E30.h"
#include "overlay_48_unk_struct_ov69_0225_d35_c.h"
#include "overlay_45_wifi_plaza_system.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "overlay_48_unk_struct_ov69_0225ddc8.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "msgdata.h"
#include "yes_no_prompt.h"
#include "overlay_48_unk_struct_ov69_0225ca7c.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"
#include "overlay_48_unk_struct_ov69_0225ce64.h"

struct G3DPipelineBuffers;
struct MsgData;
struct MessageFormat;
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
void ov48_022598CC(const UnkStruct_ov69_0225D71C *param0, VecFx32 *param1);
void ov48_022598DC(UnkStruct_ov69_0225D71C *param0, const VecFx32 *param1);
GXRgb ov48_02259CFC(const UnkStruct_ov69_0225DAEC *param0);
int ov48_02259E5C(const UnkStruct_ov69_0225DC48 *param0, u32 param1);
u32 ov48_0225909C(UnkStruct_ov69_0225CE64 *param0);
void ov48_02259C4C(UnkStruct_ov69_0225DAEC *param0);
BOOL ov48_02259C78(UnkStruct_ov69_0225DAEC *param0, UnkStruct_ov69_0225CA7C *param1);
void ov48_02259E78(UnkStruct_ov69_0225DC48 *param0);
void ov48_02259E90(UnkStruct_ov69_0225DC48 *param0);
void ov48_02259F48(UnkStruct_ov69_0225DDC8 *param0);
u32 ov48_02259F8C(UnkStruct_ov69_0225DDC8 *param0);
void ov48_02259FEC(UnkStruct_ov69_0225DDC8 *param0);
void ov48_0225A1D0(UnkStruct_ov69_0225E084 *param0);
void ov48_0225A1EC(UnkStruct_ov69_0225E084 *param0);
void ov48_0225A158(UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225EF54 *param1, UnkStruct_ov69_0225D35C *param2);
void ov48_022594D0(UnkStruct_ov69_0225D35C *param0);
void ov48_02259874(UnkStruct_ov69_0225D71C *param0);
void ov48_022599A0(UnkStruct_ov69_0225CA7C *param0, const UnkStruct_ov69_0225D71C *param1);
void ov48_02259C44(const UnkStruct_ov69_0225DAEC *param0);
void ov48_022594DC(UnkStruct_ov69_0225D35C *param0);
u32 ov48_02258D54(UnkStruct_ov69_0225CE64 *param0, int param1, int param2);
BOOL ov48_02258F64(UnkStruct_ov69_0225CE64 *param0);
void ov48_02259030(UnkStruct_ov69_0225CE64 *param0);
void ov48_02259050(UnkStruct_ov69_0225CE64 *param0);

void ov48_02258CE4(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5) {
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;

    v0 = 0;
    v1 = 0;
    v2 = 0;
    v3 = 0;
    if (gSystem.touchX != 0xFFFF) {
        v2 = gSystem.touchX - arg0;
        if (v2 < 0) {
            v2 ^= -1;
            v0 = 0x10;
        } else if (v2 > 0) {
            v0 = 0x20;
        }
    }
    *arg2 = v0;
    *arg3 = v2 & 0x3F;
    if (gSystem.touchY != 0xFFFF) {
        v3 = gSystem.touchY - arg1;
        if (v3 < 0) {
            v3 ^= -1;
            v1 = 0x80;
        } else if (v3 > 0) {
            v1 = 0x40;
        }
    }
    *arg4 = v1;
    *arg5 = v3 & 0x3F;
}

u32 ov48_02258D54(UnkStruct_ov69_0225CE64 *param0, int param1, int param2) {
    u16 v0;
    u16 v1;
    s16 v2;
    s16 v3;
    u32 v4 = 0;
    VecFx32 v5;
    int v6;
    int v7, v8;
    u32 v9;

    ov48_022598CC(&param0->unk_1DC, &v5);

    v6 = ov48_02259E5C(&param0->unk_BC44, 0);
    v7 = ov48_02259E5C(&param0->unk_BC44, 1);
    v8 = ov48_02259E5C(&param0->unk_BC44, 2);
    v9 = ov48_02259CFC(&param0->unk_BC30);

    v2 = v5.x;
    v3 = v5.y;

    if ((param1 & 0x0001) || (v6 & 0x0001)) {
        if (param0->unk_04.unk_00_0 == 1) {
            v4 = 1;
        }

        return v4;
    }

    if (v9 == 0) {
        if ((v7) || (v8)) {
            v0 = (0x200 / 6) * v7;
            v1 = (0x200 / 6) * v8;
        } else {
            v0 = 0x200;
            v1 = 0x200;
        }
    } else {
        if ((v7) || (v8)) {
            v0 = (0x20 / 3) * v7;
            v1 = (0x20 / 3) * v8;
        } else {
            v0 = 0x20;
            v1 = 0x20;
        }
    }

    if ((param2 & 0x0020) || (v6 & 0x0020)) {
        if (param0->unk_04.unk_00_0 == 1) {
            v5.y += v0;
        } else {
            if (v3 < (s16)0xd820) {
                v5.y += v0;
            }
        }
    }

    if ((param2 & 0x0010) || (v6 & 0x0010)) {
        if (param0->unk_04.unk_00_0 == 1) {
            v5.y -= v0;
        } else {
            if (v3 > (s16)0xcc80) {
                v5.y -= v0;
            }
        }
    }

    if ((param2 & 0x0040) || (v6 & 0x0040)) {
        if (param0->unk_04.unk_00_0 == 1) {
            if ((v2 + v1) < (0x4000 - 0x200)) {
                v5.x += v1;
            } else {
                v5.x = (0x4000 - 0x200);
            }
        } else {
            if (v2 < (s16)0x2020) {
                v5.x += v1;
            }
        }
    }

    if ((param2 & 0x0080) || (v6 & 0x0080)) {
        if (param0->unk_04.unk_00_0 == 1) {
            if ((v2 - v1) > (-0x4000 + 0x200)) {
                v5.x -= v1;
            } else {
                v5.x = (-0x4000 + 0x200);
            }
        } else {
            if (v2 > (s16)0x1300) {
                v5.x -= v1;
            }
        }
    }

    ov48_022598DC(&param0->unk_1DC, &v5);
    return v4;
}

void ov48_02258F0C(VecFx32 *param0) {
    if (param0->x >= 0) {
        param0->x = param0->x % 0xffff;
    } else {
        param0->x = param0->x + (0xffff * (((((param0->x) < 0) ? (-(param0->x)) : (param0->x)) / 0xffff) + 1));
    }

    if (param0->y >= 0) {
        param0->y = param0->y % 0xffff;
    } else {
        param0->y = param0->y + (0xffff * (((((param0->y) < 0) ? (-(param0->y)) : (param0->y)) / 0xffff) + 1));
    }
}

BOOL ov48_02258F64(UnkStruct_ov69_0225CE64 *param0) {
    u32 v0;

    switch (param0->unk_00) {
    case 0:
        v0 = ov48_0225909C(param0);

        switch (v0) {
        case 0:
            break;
        case 1:
            ov48_02259C4C(&param0->unk_BC30);
            param0->unk_00 = 1;
            break;
        case 2:
            param0->unk_00 = 2;
            break;
        }
        break;
    case 1:
        v0 = ov48_02259C78(&param0->unk_BC30, &param0->unk_288);

        if (v0 == 1) {
            param0->unk_00 = 0;
        }
        break;
    case 2:
        ov48_02259F48(&param0->unk_BF64);
        ov48_0225A1D0(&param0->unk_BC70);
        ov48_02259E78(&param0->unk_BC44);
        param0->unk_00++;
        break;
    case 3: {
        u32 v1;

        v1 = ov48_02259F8C(&param0->unk_BF64);

        switch (v1) {
        case 0:
            break;
        case 2:
            ov48_0225A1EC(&param0->unk_BC70);
            ov48_02259FEC(&param0->unk_BF64);
            ov48_02259E90(&param0->unk_BC44);
            param0->unk_00 = 0;
            break;
        default:
        case 1:
            return 1;
        }
    } break;
    default:
        ((0) ? (void)0 : GF_AssertFail());
        break;
    }

    return 0;
}

void ov48_02259030(UnkStruct_ov69_0225CE64 *param0) {
    switch (param0->unk_02) {
    case 0:
        ov48_0225A158(&param0->unk_BC70, &param0->unk_1CC, &param0->unk_20);
        break;
    }
}

void ov48_02259050(UnkStruct_ov69_0225CE64 *param0) {
    Thunk_G3X_Reset();

    ov48_02259C44(&param0->unk_BC30);
    ov48_02259874(&param0->unk_1DC);
    ov48_022599A0(&param0->unk_288, &param0->unk_1DC);
    ov48_022594D0(&param0->unk_20);

    RequestSwap3DBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
}

void ov48_02259090(void *param0) {
    UnkStruct_ov69_0225CE64 *v0 = param0;
    ov48_022594DC(&v0->unk_20);
}
