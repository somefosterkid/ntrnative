#include "global.h"
#include "overlay_102_easy_chat_app.h"

u32 ov102_021E7A58(EasyChatApp *, void *);

void ov102_021E8294(EasyChatApp *, int *);

void ov102_021E848C(EasyChatApp *, int *);

void ov102_021E8580(EasyChatApp *arg0, int *arg1);

void ov102_021E8580(EasyChatApp *arg0, int *arg1) {
    if (ov102_021E7A58(arg0, arg1) == 0) {
        if (arg0->unk_74 == 0) {
            ov102_021E8294(arg0, arg1);
            return;
        }
        ov102_021E848C(arg0, arg1);
    }
}

s32 sub_02091C38(void *, s32);

s32 sub_02091C74(void *, s32);

s32 ov102_021E85A8(void *arg0, s32 arg1, s32 arg2);

s32 ov102_021E85A8(void *arg0, s32 arg1, s32 arg2) {
    if ((u32)(u16)(arg2 + 0xFF02) <= 1U) {
        return 0;
    }
    if (arg1 == 0) {
        if (sub_02091C38(arg0, arg2) != 0) {
            return 1;
        }
        return 0;
    }
    if (sub_02091C74(arg0, arg2) != 0) {
        return 1;
    }
    return 0;
}
