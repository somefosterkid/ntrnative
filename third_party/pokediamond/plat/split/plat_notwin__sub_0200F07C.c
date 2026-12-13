/* sub_0200F07C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/screen_fade_window_dp.h"
#include "screen_fade.h"

void sub_020111AC(ScreenFade *fade, UnkStruct_0201006C *params);
BOOL sub_02011214(ScreenFade *fade);

BOOL sub_0200F07C(ScreenFade *fade)
{
    if (fade->state == 0) {
        static const UnkStruct_0200F898_DP v0[2] = { { 0x5E, 0, 0 }, { 0x62, 0xC0, 0 } };
        static UnkStruct_0201006C v1 = {
            { { 0x80, 0x60, 0x80, 0x60 }, { 0, 0x5E, 0xFF, 0x62 }, 0, 0x3F, 0x20, 0 },
            { NULL, 2, 0 },
            0xB33
        };

        v1.unk_0C.unk_00 = v0;
        SetScreenBackgroundColor(fade->color);
        sub_020111AC(fade, &v1);
        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_02011214(fade);
}
