#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "obj_char_transfer.h"
#include "options.h"
#include "pm_string.h"
#include "screen_fade.h"
#include "sprite.h"
#include "touch_hitbox_controller.h"
#include "touchscreen.h"
#include "palette.h"
#include "unk_struct_02089688.h"
#include "overlay_93_unk_struct_ov117_02261280_t.h"

struct TextOBJ;

struct PaletteData;

struct SpriteManager;

struct SpriteSystem;

struct TouchHitboxController;

struct UnkStruct_02012744_t;

void sub_02085808(UnkStruct_02089688 *param0, int param1);

void *sub_0203A4AC(enum HeapID heapID);

void sub_02086490(UnkStruct_02089688 *param0);

void sub_02086758(UnkStruct_02089688 *param0);

void sub_020868A0(UnkStruct_02089688 *param0);

void sub_020869BC(UnkStruct_02089688 *param0);

void sub_02086DA4(UnkStruct_02089688 *param0);

void sub_02086DE4(UnkStruct_02089688 *param0, int param1);

void sub_02086F44(UnkStruct_02089688 *param0);

void sub_02086FCC(UnkStruct_02089688 *param0);

void sub_02087064(UnkStruct_02089688 *param0);

void sub_020871C4(BgConfig *param0, Window *param1, int param2, int param3, int param4, int param5, int param6, int param7, int param8);

BOOL sub_02085820(UnkStruct_02089688 *param0);

BOOL sub_02085820(UnkStruct_02089688 *param0) {
    sub_02086490(param0);
    sub_02086DA4(param0);
    sub_02086758(param0);
    sub_02086DE4(param0, 0);
    sub_020868A0(param0);
    sub_020869BC(param0);
    sub_02086F44(param0);
    sub_02086FCC(param0);
    sub_02087064(param0);
    sub_020871C4(param0->unk_2EC.unk_0C, &param0->unk_2EC.unk_B0, 4, 2, 21, 27, 2, 100, param0->unk_3B8.unk_2C);

    if (param0->unk_3B8.unk_30 != 0) {
        NNSG2dPaletteData *v0;
        void *v1 = sub_0203A4AC(HEAP_ID_108);

        NNS_G2dGetUnpackedPaletteData(v1, &v0);
        PaletteData_LoadPalette(param0->unk_2EC.unk_10, v0->pRawData, PLTTBUF_SUB_OBJ, ((14) * (16)), ((16) * sizeof(u16)));
        Heap_Free(v1);
    }

    sub_02085808(param0, 1);
    BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, (((0) << 10) | ((0) << 5) | (0)), 6, 1, HEAP_ID_108);

    return 0;
}

BOOL sub_020858DC(UnkStruct_02089688 *param0);

BOOL sub_020858DC(UnkStruct_02089688 *param0) {
    switch (param0->unk_2C8) {
    case 0:
        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, (((0) << 10) | ((0) << 5) | (0)), 6, 1, HEAP_ID_108);
        param0->unk_2C8++;
        break;
    case 1:
        if (IsPaletteFadeFinished() == 1) {
            param0->unk_2C8++;
        }
        break;
    default:
        return 1;
    }

    return 0;
}
