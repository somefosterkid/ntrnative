#include "global.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_0200FCDC(u16 color);

void sub_02011884(ScreenFade *screen, const UnkStruct_0200FB7C *param);

BOOL sub_020118BC(ScreenFade *screen);

BOOL FadeFunc_16(void *screen);

BOOL FadeFunc_16(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FB7C _020F5EC8;

        sub_0200FCDC(screen->color);
        sub_02011884(screen, &_020F5EC8);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_020118BC(screen);
}

BOOL FadeFunc_17(void *screen);

BOOL FadeFunc_17(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FB7C _020F5ED4;

        sub_0200FCDC(screen->color);
        sub_02011884(screen, &_020F5ED4);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_020118BC(screen);
}

BOOL FadeFunc_18(void *screen);

BOOL FadeFunc_18(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FB7C _020F5DD8;

        sub_0200FCDC(screen->color);
        sub_02011884(screen, &_020F5DD8);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_020118BC(screen);
}

BOOL FadeFunc_19(void *screen);

BOOL FadeFunc_19(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FB7C _020F5DE4;

        sub_0200FCDC(screen->color);
        sub_02011884(screen, &_020F5DE4);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_020118BC(screen);
}

void sub_02011B5C(ScreenFade *screen, const UnkStruct_0200FC2C *param);

BOOL sub_02011B94(ScreenFade *screen);

BOOL FadeFunc_20(void *screen);

BOOL FadeFunc_20(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FC2C _020F5DD0;

        sub_0200FCDC(screen->color);
        sub_02011B5C(screen, &_020F5DD0);
        screen->direction = FADE_OUT;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_02011B94(screen);
}
