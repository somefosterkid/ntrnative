/* sub_0200F040: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200F040.h"

s32 sub_020111AC(ScreenFade *, s32 *);
s32 sub_02011214(ScreenFade *);
extern s32 UNK_020ECFAE;
extern UnkStruct_sub_0200F040 UNK_02105AF8;
extern s32 UNK_02105B48;

s32 sub_0200F040(ScreenFade *param0) {
    s32 state = param0->state;
    if (state == 0) {
        UNK_02105AF8.unk_74 = &UNK_020ECFAE;
        SetScreenBackgroundColor(param0->color);
        sub_020111AC(param0, &UNK_02105B48);
        param0->direction = FADE_OUT;
        param0->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_02011214(param0);
}
