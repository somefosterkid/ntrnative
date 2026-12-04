#include "global.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_0200FCDC(u16 color);

void sub_02011B5C(ScreenFade *screen, const UnkStruct_0200FC2C *param);

BOOL sub_02011B94(ScreenFade *screen);

BOOL FadeFunc_21(void *screen);

BOOL FadeFunc_21(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FC2C _020F5DC8;

        sub_0200FCDC(screen->color);
        sub_02011B5C(screen, &_020F5DC8);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_02011B94(screen);
}

void sub_0201164C(ScreenFade *screen, const WipeRectParam *param);

BOOL sub_0201169C(ScreenFade *screen);

BOOL FadeFunc_22(void *screen);

BOOL FadeFunc_22(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const WipeRectParam _020F5E08;

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &_020F5E08);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}

BOOL FadeFunc_23(void *screen);

BOOL FadeFunc_23(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const WipeRectParam _020F5E14;

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &_020F5E14);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}

BOOL FadeFunc_24(void *screen);

BOOL FadeFunc_24(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const WipeRectParam _020F5E20;

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &_020F5E20);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}
