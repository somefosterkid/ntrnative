#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "message_format.h"
#include "msgdata.h"
#include "pm_string.h"
#include "text.h"

void ov96_02209F40(Window *param_1, MessageFormat *param_2, MsgData *param_3, u32 param_4, enum HeapID param_5);

void ov96_02209F40(Window *param_1, MessageFormat *param_2, MsgData *param_3, u32 param_4, enum HeapID param_5) {
    String *string;

    FillWindowPixelBuffer(param_1, 0);
    string = ReadMsgData_ExpandPlaceholders(param_2, param_3, param_4, param_5);
    AddTextPrinterParameterizedWithColor(param_1, FONT_SYSTEM, string, 0, 0, 0xff, 0xf0e00, (PrinterCallback_t)0x0);
    String_Delete(string);
    CopyWindowToVram(param_1);
    return;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "overlay_96_ov96_0220_data.h"
#include "sprite_system.h"

extern s32 ov96_0221CCC8[4][3];

ManagedSprite *ov96_0220D1A0(SpriteSystem *param_1, SpriteManager *param_2, s16 param_3, u8 param_4, u16 param_5, u16 param_6);
void ov96_0220A254(PokeathlonCourseData *arg0, s32 arg1, s32 arg2);
void ov96_02209F8C(PokeathlonCourseData *arg0);

// Builds the per-lane sprites: the lane marker, a hidden pointer, 5 hidden bars and 20 hidden ticks per player.
void ov96_02209F8C(PokeathlonCourseData *arg0) {
    Ov96_0220Data *heap;
    Ov96_0220DataLane *lane;
    s32 i;
    s32 j;
    s16 x;
    s16 barX;

    heap = PokeathlonCourse_GetHeapAllocPtr4(arg0);
    if (heap == NULL) {
        GF_AssertFail();
    }
    if (heap->spriteSystem == NULL) {
        GF_AssertFail();
    }
    if (heap->spriteManager == NULL) {
        GF_AssertFail();
    }
    if (heap->unk_44 == NULL) {
        GF_AssertFail();
    }

    for (i = 0; i < 4; i++) {
        lane = &heap->lanes[i];
        x = 0x78 + i * 0x20;
        lane->unk_4 = ov96_0220D1A0(heap->spriteSystem, heap->spriteManager, x, 0x98, (u16)(i + 0xD), 3);
        ov96_0220A254(arg0, (u8)i, 0);
        lane->unk_8 = ov96_0220D1A0(heap->spriteSystem, heap->spriteManager, x, 0x98, 0x12, 3);
        ManagedSprite_SetDrawFlag(lane->unk_8, 0);

        barX = x + 6;
        for (j = 0; j < 5; j++) {
            lane->unk_5C[j] = ov96_0220D1A0(heap->spriteSystem, heap->spriteManager, barX, (s16)(0x88 - j * 0x10) - 0x14, (u16)ov96_0221CCC8[i][2], (u8)(0x2C - j));
            ManagedSprite_SetDrawFlag(lane->unk_5C[j], 0);
        }
        for (j = 0; j < 20; j++) {
            lane->unk_C[j] = ov96_0220D1A0(heap->spriteSystem, heap->spriteManager, x, (s16)(0x88 - j * 4), (u16)ov96_0221CCC8[i][1], (u8)(0x18 - j));
            ManagedSprite_SetDrawFlag(lane->unk_C[j], 0);
        }
    }
}
#endif
