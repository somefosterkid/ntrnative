/* Pokedex_GetRatingMessageID_Local: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 Pokedex_GetRatingMessageID_Local(u32 arg0, s32 arg1) {
    if (arg0 <= 0xEU) {
        return 6;
    }
    if (arg0 <= 0x18U) {
        return 7;
    }
    if (arg0 <= 0x27U) {
        return 8;
    }
    if (arg0 <= 0x3BU) {
        return 9;
    }
    if (arg0 <= 0x59U) {
        return 0xA;
    }
    if (arg0 <= 0x72U) {
        return 0xB;
    }
    if (arg0 <= 0x86U) {
        return 0xC;
    }
    if (arg0 <= 0x90U) {
        return 0xD;
    }
    if (arg0 <= 0x95U) {
        return 0xE;
    }
    if (arg1 != 0) {
        return 4;
    }
    return 5;
}
