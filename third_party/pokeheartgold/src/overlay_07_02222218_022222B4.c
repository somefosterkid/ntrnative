#include "global.h"

#include "error_handling.h"
#include "overlay_07_battle_anim_common.h"

struct ManagedSprite;
struct PokemonSprite;

s32 ov07_022222B4(XYTransformContext *arg0);

s32 ov07_022222B4(XYTransformContext *arg0) {
    if (arg0 == NULL) {
        GF_AssertFail();
    }
    if (arg0->data[0] != 0) {
        arg0->data[3] = (s32)(arg0->data[3] + arg0->data[1]);
        arg0->data[4] = (s32)(arg0->data[4] + arg0->data[2]);
        arg0->x = (s16)((s32)arg0->data[3] >> 0xC);
        arg0->y = (s16)((s32)arg0->data[4] >> 0xC);
        arg0->data[0] = (s32)(arg0->data[0] - 1);
        return 1;
    }
    return 0;
}

void ov07_0222207C(XYTransformContext *ctx, struct ManagedSprite *sprite, s16 cx, s16 cy);

s32 ov07_022222F0(XYTransformContext *arg0, struct ManagedSprite *arg1);

s32 ov07_022222F0(XYTransformContext *arg0, struct ManagedSprite *arg1) {
    if (ov07_022222B4(arg0) != 0) {
        ov07_0222207C(arg0, arg1, 0, 0);
        return 1;
    }
    return 0;
}

void ov07_022220B8(XYTransformContext *ctx, struct PokemonSprite *sprite, s16 cx, s16 cy);

s32 ov07_02222314(XYTransformContext *arg0, struct PokemonSprite *arg1);

s32 ov07_02222314(XYTransformContext *arg0, struct PokemonSprite *arg1) {
    if (ov07_022222B4(arg0) != 0) {
        ov07_022220B8(arg0, arg1, 0, 0);
        return 1;
    }
    return 0;
}
