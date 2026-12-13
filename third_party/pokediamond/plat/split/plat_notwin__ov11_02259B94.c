/* ov11_02259B94: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov11_0225902C.h"
#include "dpcall/BufferMoveName.h"

s32 ov11_0225A458(void *, void *, String *, s32, s32, s32, s32, s32, s32, s32, s32);

void ov11_02259B94(UnkStruct_ov11_02259B94 *arg0) {
    MessageLoader *loader;
    StringTemplate *tmpl;
    String *msg1;
    String *msg2;
    String *buf1;
    String *buf2;

    loader = BattleSystem_GetMessageLoader(arg0->unk_00);
    tmpl = BattleSystem_GetStringTemplate(arg0->unk_00);
    msg1 = MessageLoader_GetNewString(loader, 0x4BFU);
    msg2 = MessageLoader_GetNewString(loader, 0x4C0U);
    buf1 = String_Init(0x64U, 5U);
    buf2 = String_Init(0x64U, 5U);
    BufferMoveName(tmpl, 0U, arg0->unk_18);
    StringTemplate_Format(tmpl, buf1, msg1);
    StringTemplate_Format(tmpl, buf2, msg2);
    ov11_0225A458(arg0, arg0->unk_4CC, buf1, 2, 0x10203, 2, 0x4E33, 0x80, 0x44, 1, 0);
    ov11_0225A458(arg0, arg0->unk_4E0, buf2, 2, 0xA0B0C, 2, 0x4E33, 0x80, 0x8C, 1, 0);
    String_Free(msg1);
    String_Free(msg2);
    String_Free(buf1);
    String_Free(buf2);
}
