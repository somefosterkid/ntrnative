/* AskConfirmStartWireless: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 ov83_022316F0(s32, s32 *, s32, s32);
s32 PrintTextEntryToWindow(s32, s32);
extern s32 ov83_0223AE50;

s32 AskConfirmStartWireless(s32 arg0, s32 arg1) {
    PrintTextEntryToWindow(arg0 + 0x2B70, 2);
    ov83_022316F0(arg0, &ov83_0223AE50, 2, arg1);
    return 1;
}
