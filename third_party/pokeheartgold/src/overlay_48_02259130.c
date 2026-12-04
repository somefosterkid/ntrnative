#include "global.h"

#include "constants/heap.h"

#include "field/overlay_01_021FB878.h"

#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "options.h"
#include "pm_string.h"
#include "save.h"
#include "sys_task.h"
#include "unk_0200A090.h"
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
struct UnkStruct_ov66_0222DFF8_t;
struct WiFiHistory;
struct YesNoPrompt;
typedef struct WiFiHistory WiFiHistory;
u16 ov45_0222D6B0(const UnkStruct_ov66_02231560 *param0, u8 param1);
u8 ov45_0222D6D4(const UnkStruct_ov66_02231560 *param0, u8 param1);
typedef struct {
    const UnkStruct_ov66_02231560 *unk_00;
    SaveData *saveData;
    UnkStruct_ov66_02231428 unk_08;
    WiFiPlazaSystem *unk_0C;
} UnkStruct_ov66_02230F50;
enum RotationAxis {
    ROTATION_AXIS_X = 0,
    ROTATION_AXIS_Y,
    ROTATION_AXIS_Z,
    ROTATION_AXIS_COUNT
};
typedef struct G3DPipelineBuffers G3DPipelineBuffers;
BOOL ov48_022593B4(UnkStruct_ov69_0225CE64 *param0, u8 param1, u8 param2);
u32 ov48_0225B13C(const UnkStruct_ov66_02231560 *param0);
u32 ov48_022591D8(const UnkStruct_ov69_0225CE64 *param0);
u32 ov48_0225932C(const UnkStruct_ov69_0225CE64 *param0, u32 param1, UnkStruct_ov66_02231428 param2);
u32 ov48_02259B84(const UnkStruct_ov69_0225CA7C *param0, int param1);
u32 ov48_02259BA0(const UnkStruct_ov69_0225CA7C *param0, int param1);
u32 ov48_02259BBC(const UnkStruct_ov69_0225CA7C *param0);

void ov48_02259130(UnkStruct_ov69_0225CE64 *param0, const UnkStruct_ov66_02230F50 *param1);
BOOL ov48_02259188(const UnkStruct_ov69_0225CE64 *param0, UnkStruct_ov69_0225E0C0 *param1);

void ov48_02259130(UnkStruct_ov69_0225CE64 *param0, const UnkStruct_ov66_02230F50 *param1) {
    int v0;
    int v1;
    int v2;
    BOOL v3 = ov48_022593B4(param0, param0->unk_14, param0->unk_18);

    if (v3 == 0) {
        v0 = ov48_0225B13C(param1->unk_00);

        if (v0 != 50) {
            v1 = ov45_0222D6B0(param1->unk_00, v0);
            v2 = ov45_0222D6D4(param1->unk_00, v0);
            v3 = ov48_022593B4(param0, v1, v2);

            ((v3 == 1) ? (void)0 : GF_AssertFail());
        } else {
            (void)0;
        }
    }
}

BOOL ov48_02259188(const UnkStruct_ov69_0225CE64 *param0, UnkStruct_ov69_0225E0C0 *param1) {
    u32 v0 = ov48_022591D8(param0);

    if (v0 >= ov48_02259BBC(&param0->unk_288)) {
        return 0;
    }

    param1->unk_00 = ov48_0225932C(param0, v0, param0->unk_1C);
    param1->unk_04 = ov48_02259B84(&param0->unk_288, v0);
    param1->unk_08 = ov48_02259BA0(&param0->unk_288, v0);

    return 1;
}
