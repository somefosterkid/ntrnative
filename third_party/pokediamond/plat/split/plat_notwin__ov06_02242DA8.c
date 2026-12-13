/* ov06_02242DA8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov06_02242AEC.h"

extern s32 ov06_02242E9C;

void ov06_02242DA8(UnkStruct_ov06_02242DA8 *arg0) {
    arg0->unk_68 = arg0->unk_90;
    arg0->unk_6C = 0;
    arg0->unk_70 = &ov06_02242E9C;
    arg0->unk_74 = arg0->unk_04;
    arg0->unk_78 = (s16) arg0->unk_5E;
    arg0->unk_7A = 6;
    arg0->unk_7C = 1;
    arg0->unk_7D = 0xC;
    arg0->unk_7E = 0;
    arg0->unk_7F = (u8) ((arg0->unk_7F & ~0xF) | 8);
    arg0->unk_7F = (u8) ((arg0->unk_7F & ~0xF0) | 0x10);
    arg0->unk_80 = (u8) ((arg0->unk_80 & ~0xF) | 0xF);
    arg0->unk_80 = (u8) ((arg0->unk_80 & ~0xF0) | 0x20);
    arg0->unk_82 = (u16) (arg0->unk_82 & ~7);
    arg0->unk_82 = (u16) (arg0->unk_82 & ~0x78);
    arg0->unk_82 = (u16) ((arg0->unk_82 & 0xFFFFFE7F) | 0x80);
    arg0->unk_82 = (u16) (arg0->unk_82 & 0xFFFF81FF);
    arg0->unk_82 = (u16) (0xFFFF7FFF & arg0->unk_82);
}
