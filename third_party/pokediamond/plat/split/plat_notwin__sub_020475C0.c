/* sub_020475C0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

s32 sub_020475C0(s32 arg0) {
    s32 var_r1;
    u32 temp_r0;

    temp_r0 = arg0 - 0x3E;
    var_r1 = 0x1D;
    switch (temp_r0) {
    case 0:
        var_r1 = 0;
        break;
    case 12:
        var_r1 = 1;
        break;
    case 13:
        var_r1 = 2;
        break;
    case 14:
        var_r1 = 3;
        break;
    case 15:
        var_r1 = 4;
        break;
    case 16:
        var_r1 = 5;
        break;
    case 2:
        var_r1 = 6;
        break;
    case 17:
        var_r1 = 7;
        break;
    case 3:
        var_r1 = 8;
        break;
    case 4:
        var_r1 = 9;
        break;
    case 5:
        var_r1 = 0xA;
        break;
    case 6:
        var_r1 = 0xB;
        break;
    case 7:
        var_r1 = 0xC;
        break;
    case 1:
        var_r1 = 0xD;
        break;
    case 24:
        var_r1 = 0x17;
        break;
    case 10:
    case 25:
    case 26:
        var_r1 = 0x16;
        break;
    case 11:
    case 27:
        var_r1 = 0x15;
        break;
    case 35:
        var_r1 = 0x1C;
        break;
    }
    return var_r1;
}
