/* MysteryGift_TryGetFirstValidPgtSlot: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 sub_0202AE28(s32, s32);
extern s32 UNK_021C59D4;

s32 MysteryGift_TryGetFirstValidPgtSlot(void) {
    s32 var_r5;

    var_r5 = 0;
loop_1:
    if (sub_0202AE28(UNK_021C59D4, var_r5) == 1) {
        return var_r5 + 1;
    }
    var_r5 += 1;
    if (var_r5 >= 8) {
        return 0;
    }
    goto loop_1;
}
