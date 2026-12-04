#include "global.h"

#include "unk_02031B0C.h"

u8 sub_02031CE8(SaveApricornBox *arg0);

void sub_02031CCC(SaveApricornBox *arg0, int arg1) {
    s32 v0;
    int new_var;
    new_var = 0xA * arg1;
    if (arg0->juiceServings != 0) {
        v0 = arg0->juice.mildness + new_var;
        if (v0 > 0xFF) {
            arg0->juice.mildness = 0xFFU;
            return;
        }
        arg0->juice.mildness = (u8)v0;
    }
}

u8 sub_02031CE8(SaveApricornBox *arg0) {
    return arg0->juiceServings;
}
