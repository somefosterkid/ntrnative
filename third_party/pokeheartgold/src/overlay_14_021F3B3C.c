#include "global.h"

#include "sprite_system.h"
#include "overlay_14_box_funcs.h"

void ov14_021F3B3C(void *arg0);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov14_021F3B3C(void *arg0) {
    u32 v0;
    ManagedSprite **v1;

    v1 = &((UnkStruct_ov14_boxsys *)arg0)->sprites[0x3D];
    v0 = 0;
    do {
        ManagedSprite_SetDrawFlag(*v1, 1);
        v0 += 1;
        v1++;
    } while (v0 < 8U);
}
#else
void ov14_021F3B3C(void *arg0) {
    u32 v0;
    void *v1;

    v1 = arg0;
    v0 = 0;
    do {
        ManagedSprite_SetDrawFlag(*(ManagedSprite **)((u8 *)v1 + 0x3F0), 1);
        v0 += 1;
        v1 += 4;
    } while (v0 < 8U);
}
#endif
