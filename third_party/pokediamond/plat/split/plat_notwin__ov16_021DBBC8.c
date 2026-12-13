/* PokedexText_NameNumber: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message_util.h"

s32 LoadMessage(s32, s32, u32);
s32 ov16_021DBCE0(u32, s32, s32 *, s32 *, s32 *);

String *PokedexText_NameNumber(int arg0, int arg1, enum HeapID arg2) {
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 temp_r1;

    ov16_021DBCE0(arg0, arg1, &spC, &sp8, &sp4);
    if (sp4 == 6) {
        MessageUtil_SpeciesName(arg0, arg2);
        return;
    }
    temp_r1 = sp4 + (6 * spC);
    sp4 = temp_r1;
    LoadMessage(0x26E, temp_r1, arg2);
}
