#include "global.h"

#include "unk_02005D10.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_app_021e937c.h"

s32 ov102_021E85A8(void *, s32, s32);

BOOL ov102_021E85E8(EasyChatApp *);

void ov102_021E874C(UnkStruct_ov20_021D18BC *, EasyChatApp *);

void ov102_021E940C(Ov102App_021E937C *, int);

int ov102_021E87B4(EasyChatApp *, int *);


void ov102_021E8294(EasyChatApp *arg0, int *arg1);

void ov102_021E8294(EasyChatApp *arg0, int *arg1) {
    s32 arg2;
    u8 *new_var;
    s32 temp_r1;
    u16 temp_r0;
    temp_r1 = arg0->touchedButtonIndex;
    new_var = (u8 *)arg0;
    if ((((temp_r1 == 0) && ((arg0->mode) != 0)) || ((temp_r1 == 1) && ((arg0->mode) != 1))) || (temp_r0 = arg0->pressedKeys, (4 & temp_r0) != 0)) {
        PlaySE(0x5E4U);
        arg0->touchedButtonIndex = 4;
        arg0->mode = (u8)((arg0->mode) ^ 1);
        arg0->categoryCursorPos = 0U;
        ov102_021E940C(arg0->unk_14, 0x1B);
        *arg1 = 2;
        return;
    }
    if (2 & temp_r0) {
        PlaySE(0x5DCU);
        ov102_021E940C(arg0->unk_14, 0xA);
        arg0->nextMainFunc = ov102_021E7AA4;
        *arg1 = 1;
        return;
    }
    if (temp_r0 & 1) {
        arg2 = arg0->categoryCursorPos;
        if (arg2 == 0xFE) {
            PlaySE(0x5DCU);
            ov102_021E940C(arg0->unk_14, 0xA);
            arg0->nextMainFunc = ov102_021E7AA4;
            *arg1 = 1;
            return;
        }
        if (ov102_021E85A8(arg0->unk_18, arg0->mode, arg2) != 0) {
            PlaySE(0x5DCU);
            ov102_021E874C(&arg0->unk_54, arg0);
            arg0->nextMainFunc = ov102_021E87B4;
            ov102_021E940C(arg0->unk_14, 0xB);
            *arg1 = 1;
            return;
        }
        PlaySE(0x5F2U);
        return;
    }
    if (ov102_021E85E8(arg0) != 0) {
        PlaySE(0x5DCU);
        ov102_021E940C(arg0->unk_14, 0x11);
    }
}
