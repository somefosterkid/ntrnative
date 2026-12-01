#include "global.h"

#include "msgdata.h"
#include "pm_string.h"

#include "overlay_96_sub_bg.h"

s32 ov96_021EE700(void *, MsgData *, String *, s32, s32);

void ov96_021EE6A0(Ov96SubBg *arg0);

void ov96_021EE6A0(Ov96SubBg *arg0) {
    MsgData *msgData;
    String *string;
    u8 v0;

    v0 = (u8) arg0->unk_8;
    msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, 0x135, arg0->heapId);
    string = String_New(0x100U, arg0->heapId);
    ov96_021EE700(&arg0->windows[0], msgData, string, v0 + 0xA6, 4);
    ov96_021EE700(&arg0->windows[1], msgData, string, v0 + 0xBB, 0);
    String_Delete(string);
    DestroyMsgData(msgData);
}
