#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "font.h"
#include "font_types_def.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "sys_task.h"
#include "text.h"
#include "heap.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

struct EasyChatApp;

struct EasyChatArgs;

struct EasyChatWordList;

struct TouchHitboxController;




typedef struct EasyChatWordList EasyChatWordList;

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);

void ov102_021E8FFC(const EasyChatApp *easyChatApp, u32 param1, String *param2);




typedef u32 TextColor;




void ov102_021EC13C(UnkStruct_ov20_021D4210 *param0, u32 param1, u32 param2) {
    ov102_021E8FFC(param0->unk_04, param1, param0->unk_3C);

    if (param2 <= 240) {
        AddTextPrinterParameterizedWithColor(&param0->unk_10, FONT_SYSTEM, param0->unk_3C, 0 + (param1 & 1) * 112, param2, 0xFF, ((TextColor)(((1 & 0xFF) << 16) | ((2 & 0xFF) << 8) | ((0 & 0xFF) << 0))), 0L);
    } else {
        u32 v0 = 256 - param2;

        FillWindowPixelBuffer(&param0->unk_20, 0);
        AddTextPrinterParameterizedWithColor(&param0->unk_20, FONT_SYSTEM, param0->unk_3C, 0, 0, 0xFF, ((TextColor)(((1 & 0xFF) << 16) | ((2 & 0xFF) << 8) | ((0 & 0xFF) << 0))), 0L);
        BlitBitmapRectToWindow(&param0->unk_10, param0->unk_20.pixelBuffer, 0, 0, 12 * 8, 2 * 8, 0 + (param1 & 1) * 112, param2, 12 * 8, v0);
        BlitBitmapRectToWindow(&param0->unk_10, param0->unk_20.pixelBuffer, 0, v0, 12 * 8, 2 * 8, 0 + (param1 & 1) * 112, 0, 12 * 8, (2 * 8) - v0);
    }
}

Ov102App_021EC20C *ov102_021EC20C(Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2) {
    Ov102App_021EC20C *v0;

    v0 = Heap_Alloc(HEAP_ID_35, sizeof(Ov102App_021EC20C));
    v0->unk_0 = arg0;
    v0->unk_4 = arg1;
    v0->unk_8 = arg2;
    v0->unk_C = ov102_021EA268(arg0);
    v0->unk_10 = ov102_021EA26C(arg0);
    v0->unk_14 = 0;
    v0->unk_18 = 0;
    v0->unk_2C = 0;
    return v0;
}
