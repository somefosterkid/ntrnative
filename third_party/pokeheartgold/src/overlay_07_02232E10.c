#include "global.h"

#include "overlay_07_ball_rotation.h"
#include "battle/battle.h"
#include "overlay_07_ball_particle_effect.h"
#include "sys_task.h"

void Heap_Free(void *ptr);


void ov07_02233EB8(BallRotation *, s32);
s32 ov07_02233EBC(BallRotation *, s32);
s32 ov07_02232E18(BallRotation *arg0);
s32 ov07_02232E40(BallRotation *arg0);
s32 ov07_02232E68(BallRotation *arg0);
s32 ov07_02232E90(BallRotation *arg0);
s32 ov07_02232EB8(BallRotation *arg0);
s32 ov07_02232EE0(BallRotation *arg0);
s32 ov07_02232F08(BallRotation *arg0);
s32 ov07_02232F30(BallRotation *arg0);

void ov07_02232E10(BallParticleEffect *effect) {
    Heap_Free(effect);
}

s32 ov07_02232E18(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 1);
    }
    if (ov07_02233EBC(arg0, 2) == 1) {
        return 0;
    }
    return 1;
}

s32 ov07_02232E40(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 3);
    }
    if (ov07_02233EBC(arg0, 4) == 1) {
        return 0;
    }
    return 1;
}

s32 ov07_02232E68(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 5);
    }
    if (ov07_02233EBC(arg0, 6) == 1) {
        return 0;
    }
    return 1;
}

s32 ov07_02232E90(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 7);
    }
    if (ov07_02233EBC(arg0, 0xE) == 1) {
        return 0;
    }
    return 1;
}

s32 ov07_02232EB8(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 0xF);
    }
    if (ov07_02233EBC(arg0, 0x12) == 1) {
        return 0;
    }
    return 1;
}

s32 ov07_02232EE0(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 0x13);
    }
    if (ov07_02233EBC(arg0, 0x1B) == 1) {
        return 0;
    }
    return 1;
}

s32 ov07_02232F08(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 0x15);
    }
    if (ov07_02233EBC(arg0, 0x16) == 1) {
        return 0;
    }
    return 1;
}

s32 ov07_02232F30(BallRotation *arg0) {
    s32 v0;

    v0 = arg0->unk_04;
    if (v0 == 0) {
        arg0->unk_04 = v0 + 1;
        ov07_02233EB8(arg0, 0x17);
    }
    if (ov07_02233EBC(arg0, 0x1B) == 1) {
        return 0;
    }
    return 1;
}
