/* ov83_02239EF4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

extern s32 ov83_0223CADC;

void ov83_02239EF4(s32 arg0, u32 arg1) {
    switch (arg1) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        break;
    case 3:
        if (arg0 == 1) {
            OS_Terminate();
        }
        break;
    }
    ov83_0223CADC = 1;
}
