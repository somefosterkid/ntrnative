#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "sprite.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "sys_task.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"



struct EasyChatApp;
struct EasyChatArgs;
struct EasyChatWordList;
struct TouchHitboxController;
typedef struct EasyChatWordList EasyChatWordList;
typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);
BOOL ov102_021E9050(const EasyChatApp *easyChatApp);
BOOL ov102_021E9064(const EasyChatApp *easyChatApp);

void ov102_021EBF38(UnkStruct_ov20_021D4210 *param_1, u32 param_2) {
    VecFx32 VStack_18;

    if (param_2 == 0xffffffff) {
        VStack_18.x = 0xe0000;
        VStack_18.y = 0xb0000;
        VStack_18.z = 0;
        Sprite_SetMatrix(param_1->unk_30, &VStack_18);
        Sprite_SetAnimCtrlSeq(param_1->unk_30, 0x10);
        return;
    }
    VStack_18.x = ((param_2 & 1) * 0x70 + 0x48) * 0x1000;
    VStack_18.y = ((param_2 >> 1) * 0x18 + 0x38) * 0x1000;
    VStack_18.z = 0;
    Sprite_SetMatrix(param_1->unk_30, &VStack_18);
    Sprite_SetAnimCtrlSeq(param_1->unk_30, 8);
    return;
}

u32 ov102_021E8FD8(const EasyChatApp *);





void ov102_021EBFA0(UnkStruct_ov20_021D4210 *arg0, s32 arg1) {
    s32 v2;
    s32 v1;
    s32 v0;
    s32 v4;
    s32 v3;
    s32 v5;
    s32 v6;
    u32 v7;
    s32 v9;
    s32 v10;
    s32 v12;
    u8 v8;
    u8 v11;

    ov102_021EC090(arg0, arg1);
    v5 = arg1 * 2;
    v3 = v5;
    v9 = arg0->unk_90;
    v1 = v9 + v5;
    v4 = 0x18 * arg1;
    v6 = arg0->unk_8C;
    v8 = v6 + v4;
    v2 = (s32)v8;
    if (arg1 < 0) {
        v11 = v8;
        v7 = 0 - v3;
        v12 = v1;
        v0 = v7;
        v3 = v7;
    } else {
        v11 = v6 + 0x78;
        v12 = v9 + 0xA;
        v0 = v3;
        if ((u32)(v3 + v12) > ov102_021E8FD8(arg0->unk_04)) {
            v0 -= 1;
        }
    }
    v10 = 0;
    if (v0 > 0) {
        do {
            ov102_021EC13C(arg0, v12 + v10, v11);
            if (1 & v10) {
                v11 += 0x18;
            }
            v10 += 1;
        } while (v10 < v0);
    }
    arg0->unk_8C = v2;
    arg0->unk_90 = v1;
    CopyWindowPixelsToVram_TextMode(&arg0->unk_10);
    ov102_021EC298(&arg0->unk_60, arg0->unk_0C, 2, 1, v4, v3);
}

BOOL ov102_021EC05C(UnkStruct_ov20_021D4210 *param0) {
    if (ov102_021EC2EC(&param0->unk_60)) {
        Sprite_SetDrawFlag(param0->unk_34, ov102_021E9050(param0->unk_04));
        Sprite_SetDrawFlag(param0->unk_38, ov102_021E9064(param0->unk_04));
        return 1;
    }

    return 0;
}
