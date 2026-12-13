/* MysteryGift_TryGetPgtData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

extern s32 UNK_021C59D4;

s32 MysteryGift_TryGetPgtData(s32 arg0) {
    if (arg0 != 0) {
        return UNK_021C59D4 + 0x130 + ((arg0 - 1) * 0x104);
    }
    return 0;
}
