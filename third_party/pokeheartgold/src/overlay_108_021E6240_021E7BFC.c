#include "global.h"
#include "overlay_108_safari_area_customizer.h"

void ov108_021E61E8(SafariAreaCustomizer *arg0);

void *ov108_021E6238(void *);

void ov108_021E767C(SafariAreaCustomizer *param_1, s8 param_2);

void ov108_021E7C5C(SafariAreaCustomizer *arg0);

void ov108_021E7BFC(SafariAreaCustomizer *arg0);

void ov108_021E7BFC(SafariAreaCustomizer *arg0) {
    ov108_021E7C5C(arg0);
    ov108_021E7CD8(arg0, arg0->areaIdx);
    ov108_021E767C(arg0, 0);
    ov108_021E7700(arg0, 0, 0, 1);
    if (arg0->inTouchMode == 0) {
        ov108_021E61E8(arg0);
    } else {
        ov108_021E6238(arg0);
    }
    arg0->unk_184E4 = 0;
    arg0->unk_184E6 = -0xC0;
    arg0->unk_184E2_0 = 1;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "font.h"
#include "message_format.h"
#include "msgdata.h"
#include "string_util.h"
#include "text.h"
#include "unk_02097268.h"

extern const u32 ov108_021EA724[2];

u8 ov108_021E7700(SafariAreaCustomizer *app, int windowIdx, int stringIdx, int unused) {
    Window *window = &app->windows[windowIdx];
    u8 width = (GetWindowWidth(window) & 0x1F) * 8;
    u8 height = (GetWindowHeight(window) & 0x1F) * 8;
    u32 color = 0x30102;
    String **strings;
    u8 x;

    if (windowIdx != 2) {
        strings = app->unk_324;
        x = 0;
        if ((u32)windowIdx <= 1) {
            color = 0xD0C0E;
            FillWindowPixelBuffer(window, 0xE);
            FillWindowPixelRect(window, 6, 0, 0, width, 2);
            FillWindowPixelRect(window, 6, 0, height - 2, width, 2);
        } else {
            FillWindowPixelBuffer(window, 2);
        }
    } else {
        strings = app->unk_310;
        x = (width - FontID_String_GetWidth(FONT_SYSTEM, strings[stringIdx], 0)) >> 1;
    }
    return AddTextPrinterParameterizedWithColor(window, FONT_SYSTEM, strings[stringIdx], x, 4, 0, color, NULL);
}

void ov108_021E7CD8(SafariAreaCustomizer *app, u32 areaIdx) {
    u8 counts[5];
    SafariObjectConfig cfg;
    SAFARIZONE_AREA *area;
    Window *window;
    u32 color;
    int i;
    u8 x;

    if (areaIdx >= 6) {
        if (app->unk_184E3 != 0) {
            for (i = 0; i < 5; i++) {
                FillWindowPixelBuffer(&app->windows[6 + i * 2], ov108_021EA724[i % 2] & 0xFF);
                ScheduleWindowCopyToVram(&app->windows[6 + i * 2]);
            }
        }
        FillWindowPixelBuffer(&app->windows[4], 12);
        ScheduleWindowCopyToVram(&app->windows[4]);
        return;
    }
    area = &app->areaSet.areas[areaIdx];
    window = &app->windows[4];
    ReadMsgDataIntoString(app->msgData, area->area_no + 16, app->string);
    x = (GetWindowWidth(window) * 8 - FontID_String_GetWidth(FONT_SYSTEM, app->string, 0)) >> 1;
    FillWindowPixelBuffer(window, 12);
    AddTextPrinterParameterizedWithColor(window, FONT_SYSTEM, app->string, x, 4, 0xFF, 0x80B0C, NULL);
    ScheduleWindowCopyToVram(window);
    if (app->unk_184E3 != 0) {
        MI_CpuFill8(counts, 0, sizeof(counts));
        for (i = 0; i < area->active_object_count; i++) {
            GetSafariObjectConfig(&cfg, area->objects[i].id, 2);
            if (cfg.objectType == 0) {
                counts[4]++;
            } else {
                counts[cfg.objectType - 1]++;
            }
        }
        for (i = 0; i < 5; i++) {
            window = &app->windows[6 + i * 2];
            BufferIntegerAsString(app->msgFormat, 0, counts[i], 2, PRINTING_MODE_RIGHT_ALIGN, TRUE);
            StringExpandPlaceholders(app->msgFormat, app->string, app->unk_338);
            color = ov108_021EA724[i % 2];
            FillWindowPixelBuffer(window, color & 0xFF);
            AddTextPrinterParameterizedWithColor(window, FONT_SYSTEM, app->string, 0, 0, 0xFF, color, NULL);
            ScheduleWindowCopyToVram(window);
        }
    }
}
#endif
