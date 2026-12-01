#include "global.h"
#include "sprite.h"

void ov96_021EEA94(Sprite *, s32, s32, s32);

void ov96_021EEA88(ManagedSprite *arg0, s32 arg1, s32 arg2, s32 arg3);

void ov96_021EEA88(ManagedSprite *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ov96_021EEA94(arg0->sprite, arg1, arg2, arg3);
}
