#include "global.h"

#include "unk_02031B0C.h"

void sub_02031BEC(SaveApricornBox *arg0, s32 arg1);

u32 sub_02031C00(SaveApricornBox *arg0);

void sub_02031BEC(SaveApricornBox *arg0, s32 arg1) {
    arg0->mixWord = (u32)((0x3FFFFFFF & arg0->mixWord) | (arg1 << 0x1E));
}

u32 sub_02031C00(SaveApricornBox *arg0) {
    return arg0->mixWord >> 0x1E;
}
