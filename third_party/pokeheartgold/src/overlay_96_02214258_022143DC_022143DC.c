#include "global.h"

#include "overlay_96_app_02210C98.h"

s32 ov96_022143FC(s32, s32);

s32 ov96_022143DC(Ov96App_02210C98_Mover *arg0);

s32 ov96_022143DC(Ov96App_02210C98_Mover *arg0) {
    return ov96_022143FC(arg0->unk_8.x / 4096, arg0->unk_8.y / 4096);
}
