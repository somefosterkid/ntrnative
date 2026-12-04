#include "global.h"

#include "overlay_48.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "camera.h"
#include "filesystem.h"
#include "pm_string.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "sprite.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"


struct SpriteList;
void ov48_0225A2EC(UnkStruct_ov69_0225E084 *param0);
void ov48_0225A2A0(UnkStruct_ov69_0225E084 *param0, const UnkStruct_ov69_0225E0C0 *param1);
void ov48_0225A2EC(UnkStruct_ov69_0225E084 *param0);
BOOL ov48_0225A30C(const UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225E0C0 *param1, u32 param2);

void ov48_0225A288(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x34) = 0;
    *(s16 *)((u8 *)arg0 + 0x36) = 0;
    *(s32 *)((u8 *)arg0 + 0x38) = 0;
}

void ov48_0225A294(void *arg0);

void ov48_0225A294(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x34) = 0;
    *(s16 *)((u8 *)arg0 + 0x36) = 0;
    *(s32 *)((u8 *)arg0 + 0x38) = 0;
}

void ov48_0225A2A0(UnkStruct_ov69_0225E084 *param0, const UnkStruct_ov69_0225E0C0 *param1) {
    if (((param0->unk_36 + 1) % 4) == param0->unk_34) {
        ov48_0225A2EC(param0);
    }

    param0->unk_04[param0->unk_36] = *param1;
    param0->unk_36 = (param0->unk_36 + 1) % 4;
    param0->unk_38++;
}

void ov48_0225A2EC(UnkStruct_ov69_0225E084 *param0) {
    if (param0->unk_36 == param0->unk_34) {
        return;
    }

    param0->unk_34 = (param0->unk_34 + 1) % 4;
    param0->unk_38--;
}

BOOL ov48_0225A30C(const UnkStruct_ov69_0225E084 *param0, UnkStruct_ov69_0225E0C0 *param1, u32 param2) {
    s32 v0;

    if (param2 >= param0->unk_38) {
        return 0;
    }

    v0 = (param0->unk_36 - 1) - param2;

    if (v0 < 0) {
        v0 += 4;
    }

    *param1 = param0->unk_04[v0];

    return 1;
}
