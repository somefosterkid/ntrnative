#include "global.h"

#include "error_handling.h"
#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"


s32 ov96_0220C7FC(UnkStruct_ov96_0220B9A8 *);

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220C844.c (tools/pokehg_abi.py)
void ov96_0220C8B8(ManagedSprite *, s32, s32);
#else
void ov96_0220C8B8(ManagedSprite *, u16, s32);
#endif

void ov96_0220C680(UnkStruct_ov96_0220B9A8 *arg0);

void ov96_0220C680(UnkStruct_ov96_0220B9A8 *arg0) {
    if (arg0->mode == 3) {
        return;
    }
    if (arg0->flag) {
        arg0->timer++;
        if (arg0->timer >= 90) {
            ov96_0220C7FC(arg0);
        }
    } else if (arg0->val != 0) {
        arg0->timer++;
        if (arg0->timer >= 2) {
            arg0->timer = 0;
            arg0->val--;
        }
        if (arg0->val >= 50) {
            ov96_0220C8B8(arg0->sprites[1], arg0->val, 1);
        }
    } else {
        ManagedSprite_SetDrawFlag(arg0->sprites[1], 0);
    }
}

void ov96_0220C7C4(UnkStruct_ov96_0220B9A8 *);


void ov96_0220C714(UnkStruct_ov96_0220B9A8 *arg0, s32 arg1);

void ov96_0220C714(UnkStruct_ov96_0220B9A8 *arg0, s32 arg1) {
    if (arg0->flag) {
        GF_AssertFail();
    }
    if (arg1 != 0) {
        arg0->val += 30;
    }
    if (arg0->val > 100) {
        arg0->val = 100;
    }
    if (arg0->val >= 100) {
        ov96_0220C7C4(arg0);
    }
}
