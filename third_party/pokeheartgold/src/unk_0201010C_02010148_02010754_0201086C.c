#include "global.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_0200FCDC(u16 color);

void sub_02011884(ScreenFade *screen, const UnkStruct_0200FB7C *param);

BOOL sub_020118BC(ScreenFade *screen);

BOOL FadeFunc_36(void *screen);

BOOL FadeFunc_36(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FB7C _020F5E98;

        sub_0200FCDC(screen->color);
        sub_02011884(screen, &_020F5E98);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_020118BC(screen);
}

BOOL FadeFunc_37(void *screen);

BOOL FadeFunc_37(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FB7C _020F5EE0;

        sub_0200FCDC(screen->color);
        sub_02011884(screen, &_020F5EE0);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_020118BC(screen);
}

void sub_0201164C(ScreenFade *screen, const WipeRectParam *param);

BOOL sub_0201169C(ScreenFade *screen);

BOOL FadeFunc_38(void *screen);

BOOL FadeFunc_38(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const WipeRectParam _020F5DFC;

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &_020F5DFC);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}

BOOL FadeFunc_39(void *screen);

BOOL FadeFunc_39(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const WipeRectParam _020F5E50;

        sub_0200FCDC(screen->color);
        sub_0201164C(screen, &_020F5E50);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_0201169C(screen);
}
