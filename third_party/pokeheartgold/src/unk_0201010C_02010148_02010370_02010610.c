#include "global.h"
#include "screen_fade_internal.h"
#include "screen_fade_fx.h"

void sub_0200FCDC(u16 color);

void sub_02011D60(ScreenFade *screen, const UnkStruct_0200FD34 *param);

BOOL sub_02011D98(ScreenFade *screen);

BOOL FadeFunc_27(void *screen);

BOOL FadeFunc_27(void *ptr) {
    ScreenFade *screen = ptr;
    if (screen->state == FADE_IDLE) {
        extern const UnkStruct_0200FD34 _020F5DA0;

        sub_0200FCDC(screen->color);
        sub_02011D60(screen, &_020F5DA0);
        screen->direction = FADE_IN;
        screen->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_02011D98(screen);
}
