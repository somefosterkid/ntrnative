#include "global.h"

#include "screen_fade.h"
#include "screen_fade_internal.h"
#include "screen_fade_shape_globals.h"

s32 sub_0200FCDC(u16);
s32 sub_0201289C(ScreenFade *, UnkStruct_0200FE6C *);
s32 sub_020128E0(ScreenFade *);

extern const UnkStruct_0200F898 _020F5D60[];

BOOL FadeFunc_02(void *ptr);

// Asm-only on the DS (asm/unk_0201010C_02010148.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
BOOL FadeFunc_02(void *ptr) {
    ScreenFade *fade = ptr;
    if (fade->state == FADE_IDLE) {
        _0210F64C.shapes[0].shape = _020F5D60;
        sub_0200FCDC(fade->color);
        sub_0201289C(fade, &_0210F64C.shapes[0]);
        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return 0;
    }
    return sub_020128E0(fade);
}
#endif
