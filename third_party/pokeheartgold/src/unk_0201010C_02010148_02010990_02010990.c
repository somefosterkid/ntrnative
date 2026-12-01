#include "global.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_0200FCDC(u16 color);

BOOL FadeFunc_42(void *screen);

BOOL FadeFunc_42(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        static const CircleWipeParam param = {
            0x0080, 0x0060, 0x8E38,
            0, 0x20, 0x3F, 1
        };

        sub_0200FCDC(screen->color);
        sub_02012DD8(screen, &param);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_02012E10(screen);
}
