#include "global.h"

#include "filesystem.h"
#include "filesystem_files_def.h"
#include "math_util.h"
#include "overlay_96_lane_fx.h"

void ov96_021FC144(Ov96LaneFx *param_1);

void ov96_021FC144(Ov96LaneFx *param_1) {
    int uVar1;
    u32 remainder;
    uVar1 = LCRandom();
    remainder = ((s32)uVar1) % ((s32)3);
    uVar1 = remainder & 0xff;
    ReadWholeNarcMemberByIdPair(param_1->data, NARC_a_2_2_6, uVar1);
    return;
}
