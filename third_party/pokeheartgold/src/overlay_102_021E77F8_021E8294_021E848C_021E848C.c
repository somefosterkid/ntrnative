#include "global.h"

#include "unk_02005D10.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_app_021e937c.h"

u32 ov102_021E839C(const EasyChatApp *param_1);

s32 ov102_021E83E4(void *);

u32 ov102_021E8458(void *);

s32 ov102_021E85A8(void *, s32, s32);

void ov102_021E874C(UnkStruct_ov20_021D18BC *, EasyChatApp *);

void ov102_021E940C(Ov102App_021E937C *, int);

int ov102_021E87B4(EasyChatApp *, int *);

void ov102_021E848C(EasyChatApp *arg0, int *arg1);

void ov102_021E848C(EasyChatApp *arg0, int *arg1) {
    s32 v0;
    s32 v1;
    s32 v2;

    v0 = ov102_021E839C(arg0);
    switch (v0) {
    case 1:
        PlaySE(0x5DCU);
        ov102_021E940C(arg0->unk_14, 0xA);
        arg0->nextMainFunc = ov102_021E7AA4;
        *arg1 = 1;
        return;
    case 2:
        PlaySE(0x5E4U);
        arg0->mode = (u8)(arg0->mode ^ 1);
        arg0->categoryCursorPos = 0;
        ov102_021E940C(arg0->unk_14, 0x1B);
        *arg1 = 2;
        return;
    default:
        if (arg0->mode == 0) {
            v1 = ov102_021E83E4(arg0);
            if (v1 >= 0) {
                if (ov102_021E85A8(arg0->unk_18, arg0->mode, (u16)v1) == 0) {
                    PlaySE(0x5F2U);
                    return;
                }
                arg0->categoryCursorPos = (s16)v1;
                goto block_14;
            }
        } else {
            v2 = ov102_021E8458(arg0);
            if (v2 >= 0) {
                if (ov102_021E85A8(arg0->unk_18, arg0->mode, (u16)v2) == 0) {
                    PlaySE(0x5F2U);
                    return;
                }
                arg0->categoryCursorPos = (s16)v2;
block_14:
                PlaySE(0x5DCU);
                ov102_021E874C(&arg0->unk_54, arg0);
                arg0->nextMainFunc = ov102_021E87B4;
                ov102_021E940C(arg0->unk_14, 0xB);
                *arg1 = 1;
            } else {
                return;
            }
        }
        break;
    }
}
