#include "global.h"

#include "bg_window.h"
#include "font.h"
#include "message_format.h"
#include "msgdata.h"
#include "overlay_83_battle_castle_self_app.h"
#include "pm_string.h"
#include "pokemon.h"
#include "string_util.h"

// ASMONLY port bodies for overlay 83 (the DS build keeps the asm; this file compiles to nothing there).
#if defined(SDK_PORT) || defined(NONMATCHING)

void ov83_02241DD8(BattleCastleSelfApp *app, Window *window, MsgData *msgData, s32 strno, s32 x, s32 y, s32 fontId, s32 color, s32 alignment);
void ov83_02240C48(BattleCastleSelfApp *app, u32 idx, s32 num, u32 numDigits, enum PrintingMode strconvmode);
void ov83_022479E4(Window *window, MsgData *msgData, s32 strno, u32 x, u32 y, u32 fontId, u32 color, s32 alignment);
void ov83_02247998(Window *window, String *string, u32 x, u32 y, u32 fontId, u32 color, s32 alignment);

// Windows (indices into app->windows) cleared and flushed by the mon info page.
static const u8 sMonInfoWindows[] = {
    0x12, 0x13, 0x15, 0x17, 0x19, 0x1B, 0x1D, 0x1F, 0x21, 0x23, 0x25, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
};

void ov83_022421E0(BattleCastleSelfApp *app, s32 copyMode) {
    int i;
    int j;
    int width;
    u16 halfWin;
    u16 halfLabel;
    String *str;

    for (i = 0; i < (int)NELEMS(sMonInfoWindows); i++) {
        FillWindowPixelBuffer(&app->windows[sMonInfoWindows[i]], 0);
    }
    BufferBoxMonNickname(app->strTemplate, 0, Mon_GetBoxMon(app->mon));
    ov83_02241DD8(app, &app->windows[0x12], app->msgLoader, 0x5B, 0, 0, 0, 0x10200, 0);
    if (!app->noPrintGender) {
        if (app->gender == 0) {
            ov83_022479E4(&app->windows[0x13], app->msgLoader, 0x56, 0, 0, 0, 0x50600, 0);
        } else if (app->gender == 1) {
            ov83_022479E4(&app->windows[0x13], app->msgLoader, 0x57, 0, 0, 0, 0x304000, 0);
        }
    }
    ov83_02240C48(app, 0, app->level, 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02241DD8(app, &app->windows[0x15], app->msgLoader, 0x5E, 0, 0, 0, 0x10200, 0);
    BufferAbilityName(app->strTemplate, 0, (u8)app->unk_810);
    ov83_02241DD8(app, &app->windows[0x17], app->msgLoader, 0x4B, 0, 0, 0, 0x10200, 0);
    BufferNatureName(app->strTemplate, 0, app->nature);
    ov83_02241DD8(app, &app->windows[0x19], app->msgLoader, 0x49, 0, 0, 0, 0x10200, 0);
    BufferItemName(app->strTemplate, 0, app->heldItem);
    ov83_02241DD8(app, &app->windows[0x1B], app->msgLoader, 0x47, 0, 0, 0, 0x10200, 0);

    ov83_02240C48(app, 0, app->stats[0], 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02240C48(app, 1, app->stats[1], 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02241DD8(app, &app->windows[0x1D], app->msgLoader, 0x5F, GetWindowWidth(&app->windows[0x1D]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(app, 0, app->stats[2], 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02241DD8(app, &app->windows[0x1F], app->msgLoader, 0x4D, GetWindowWidth(&app->windows[0x1F]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(app, 0, app->stats[3], 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02241DD8(app, &app->windows[0x21], app->msgLoader, 0x51, GetWindowWidth(&app->windows[0x21]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(app, 0, app->stats[4], 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02241DD8(app, &app->windows[0x23], app->msgLoader, 0x4F, GetWindowWidth(&app->windows[0x23]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(app, 0, app->stats[5], 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02241DD8(app, &app->windows[0x25], app->msgLoader, 0x53, GetWindowWidth(&app->windows[0x25]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(app, 0, app->stats[6], 3, PRINTING_MODE_LEFT_ALIGN);
    ov83_02241DD8(app, &app->windows[0x27], app->msgLoader, 0x55, GetWindowWidth(&app->windows[0x27]) * 8, 0, 0, 0x10200, 1);

    for (j = 0; j < 4; j++) {
        BufferMoveName(app->strTemplate, j, app->moves[j]);
        ov83_02241DD8(app, &app->windows[0x28 + j], app->msgLoader, 0x60 + j, 0, 0, 0, 0x10200, 0);
        if (app->moves[j] == 0) {
            width = GetWindowWidth(&app->windows[0x2C + j]) * 8;
            ov83_022479E4(&app->windows[0x2C + j], app->msgLoader, 0x66, width / 2, 0, 0, 0x10200, 2);
        } else {
            str = NewString_ReadMsgData(app->msgLoader, 0x5A);
            halfLabel = FontID_String_GetWidth(0, str, 0) / 2;
            halfWin = (GetWindowWidth(&app->windows[0x2C + j]) * 8) / 2;
            ov83_02247998(&app->windows[0x2C + j], str, halfWin, 0, 0, 0x10200, 2);
            String_Delete(str);
            ov83_02240C48(app, 0, app->movePP[j], 2, PRINTING_MODE_LEFT_ALIGN);
            str = NewString_ReadMsgData(app->msgLoader, 0x65);
            StringExpandPlaceholders(app->strTemplate, app->displayStr, str);
            width = FontID_String_GetWidth(0, app->displayStr, 0);
            ov83_02247998(&app->windows[0x2C + j], app->displayStr, halfWin - halfLabel - width, 0, 0, 0x10200, 0);
            String_Delete(str);
            ov83_02240C48(app, 0, app->moveMaxPP[j], 2, PRINTING_MODE_LEFT_ALIGN);
            ov83_02241DD8(app, &app->windows[0x2C + j], app->msgLoader, 0x65, halfWin + halfLabel, 0, 0, 0x10200, 0);
        }
    }

    if (copyMode == 1) {
        for (i = 0x12; i < 0x30; i++) {
            ScheduleWindowCopyToVram(&app->windows[i]);
        }
    } else {
        for (i = 0; i < (int)NELEMS(sMonInfoWindows); i++) {
            CopyWindowPixelsToVram_TextMode(&app->windows[sMonInfoWindows[i]]);
        }
    }
}

#endif
