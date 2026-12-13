/* sub_0200EE60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200EE60.h"

s32 sub_02010F2C(ScreenFade *, s32 *);
s32 sub_02010F70(ScreenFade *);
extern s32 UNK_020ECFCC;
extern UnkStruct_sub_0200EE60 UNK_02105AF8;
extern s32 UNK_02105B00;

s32 sub_0200EE60(ScreenFade *param0) {
    s32 state = param0->state;
    if (state == 0) {
        UNK_02105AF8.unk_08 = &UNK_020ECFCC;
        SetScreenBackgroundColor(param0->color);
        sub_02010F2C(param0, &UNK_02105B00);
        param0->direction = FADE_IN;
        param0->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_02010F70(param0);
}
