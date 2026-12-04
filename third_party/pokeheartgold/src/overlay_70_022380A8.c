#include "global.h"
#include "overlay_38_thumb.h"





s32 ov70_02238360(s32 *, s32 *, s32, s32 *, s32);

extern s32 _02246800;

extern s32 ov70_022461D0;

extern s32 ov70_02246814;

extern s32 ov70_0224693C;

void ov70_022380A8(void);

extern s32 ov70_0224621C;
void ov70_022380EC(void);

void ov70_022380A8(void) {
    ov38_0221BE84();
    if (ov70_02238360(&ov70_022461D0, &ov70_02246814, 0, &ov70_0224693C, 2) != 0) {
        *(s32 *)(&_02246800) = 0xA;
        return;
    }
    *(s32 *)(&_02246800) = 0x18;
    *(s32 *)((u8 *)(&_02246800) + 4) = -0xD;
    ov38_0221BFEC();
}

void ov70_022380EC(void) {
    ov38_0221BE84();
    if (ov70_02238360(&ov70_0224621C, &ov70_02246814, 0, &ov70_0224693C, 2) != 0) {
        *(s32 *)(&_02246800) = 0xC;
        return;
    }
    *(s32 *)(&_02246800) = 0x18;
    *(s32 *)((u8 *)(&_02246800) + 4) = -0xD;
    ov38_0221BFEC();
}
