#include "global.h"

#include "bg_window.h"
#include "camera.h"
#include "error_handling.h"
#include "filesystem.h"
#include "font_types_def.h"
#include "text.h"
#include "unk_0200A090.h"
#include "sprite.h"
#include "overlay_48_unk_struct_ov69_0225ef54.h"
#include "msgdata.h"
#include "overlay_48.h"
#include "overlay_80_frontier_brain_encounter.h"
#include "overlay_48_unk_struct_ov69_0225e084.h"

struct MsgData;

struct SpriteList;

struct MessageFormat;









u16 ov48_0225B038(u32 param0);

String *ov48_0225B0C4(UnkStruct_ov69_0225EF54 *param0, u32 param1);

String *ov48_0225B0E0(UnkStruct_ov69_0225EF54 *param0, u32 param1);

String *ov48_0225B108(UnkStruct_ov69_0225EF54 *param0, u32 param1, u32 param2);

extern const TextColor ov48_0225B1D8[5];

void ov48_0225A790(UnkStruct_ov69_0225E084 *param0, u32 param1, const UnkStruct_ov69_0225E0C0 *param2, UnkStruct_ov69_0225EF54 *param3);

u8 *ov48_0225A858(UnkStruct_ov69_0225E084 *arg0, u32 arg1);

void ov48_0225A790(UnkStruct_ov69_0225E084 *param0, u32 param1, const UnkStruct_ov69_0225E0C0 *param2, UnkStruct_ov69_0225EF54 *param3) {
    String *v0;
    Window *v1;
    u32 v2;

    ((param1 < 3) ? (void)0 : GF_AssertFail());

    v1 = &param0->unk_168[param1];
    FillWindowPixelBuffer(v1, 0);
    v2 = ov48_0225B038(param2->unk_00);

    {
        v0 = ov48_0225B0C4(param3, 2);
        AddTextPrinterParameterizedWithColor(v1, FONT_MESSAGE, v0, 0, 0, 0xFF, ov48_0225B1D8[v2], 0L);
    }

    {
        v0 = ov48_0225B0E0(param3, param2->unk_04);
        AddTextPrinterParameterizedWithColor(v1, FONT_MESSAGE, v0, 0, 16, 0xFF, ((TextColor)(((1 & 0xFF) << 16) | ((2 & 0xFF) << 8) | ((0 & 0xFF) << 0))), 0L);
    }

    {
        v0 = ov48_0225B108(param3, param2->unk_04, param2->unk_08);
        AddTextPrinterParameterizedWithColor(v1, FONT_MESSAGE, v0, 0, 32, 0xFF, ((TextColor)(((1 & 0xFF) << 16) | ((2 & 0xFF) << 8) | ((0 & 0xFF) << 0))), 0L);
    }
}

u8 *ov48_0225A834(UnkStruct_ov69_0225E084 *arg0, u32 arg1, s32 arg2) {
    if (arg1 >= 3U) {
        GF_AssertFail();
    }
    return (u8 *)arg0->unk_168[arg1].pixelBuffer + (0x360 * arg2);
}

u8 *ov48_0225A858(UnkStruct_ov69_0225E084 *arg0, u32 arg1) {
    return (u8 *)arg0->unk_198.pixelBuffer + (0x360 * arg1);
}
