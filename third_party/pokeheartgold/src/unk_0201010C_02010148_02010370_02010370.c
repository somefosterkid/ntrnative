#include "global.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_0200FCDC(u16 color);

void sub_0201164C(ScreenFade *screen, const WipeRectParam *param);

BOOL sub_0201169C(ScreenFade *screen);

BOOL FadeFunc_12(void *screen);

BOOL FadeFunc_12(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const WipeRectParam _020F5E5C;

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &_020F5E5C);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}

BOOL FadeFunc_13(void *screen);

BOOL FadeFunc_13(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const WipeRectParam _020F5E68;

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &_020F5E68);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}
