#include "global.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_0200FCDC(u16 color);

void sub_0201164C(ScreenFade *screen, const WipeRectParam *param);

BOOL sub_0201169C(ScreenFade *screen);

BOOL FadeFunc_06(void *screen);

BOOL FadeFunc_06(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        static const WipeRectParam param = {
            { 0x00, 0x00, 0xff, 0xc0 },
            { 0x00, 0x00, 0x00, 0xc0 },
            0, 0x3f, 0x20, 1
        };

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &param);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}

BOOL FadeFunc_07(void *screen);

BOOL FadeFunc_07(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        static const WipeRectParam param = {
            { 0x00, 0x00, 0x00, 0xc0 },
            { 0x00, 0x00, 0xff, 0xc0 },
            0, 0x3f, 0x20, 0
        };

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &param);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}
