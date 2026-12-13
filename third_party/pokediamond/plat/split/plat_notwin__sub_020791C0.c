/* sub_020791C0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "applications/naming_screen.h"
#include "bg_window.h"
#include "constants/charcode.h"
#include "constants/heap.h"
#include "mail.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/g2_oam.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "text.h"
#include "unk_0201567C.h"

extern const charcode_t sJPCharConversionTable[82][3];
int sub_020795FC(int start, int count, int mode, charcode_t control, charcode_t *entryBuf, u16 textCursorPos);
BOOL sub_02079590(int start, int count, charcode_t *entryBuf, u16 textCursorPos);
void sub_02078E7C(Window *window, charcode_t *buf, int x, int y, int size, int speed, int color, int unused);
void sub_0207907C(Window *window, charcode_t *entryBuf, u16 textCursorPos, charcode_t *tmpBuf, u8 *pixelBuf, String *japaneseString);
void sub_02079710(Sprite **textCursorSprites, int textCursorPos, int maxChars);
void sub_0207916C(charcode_t (*keyboardChars)[NMS_NUM_COLS], int pageIdx);
void sub_020143D0(PaletteAnimator *blinker);
void Sprite_SetDrawFlag(Sprite *sprite, BOOL flag);

int sub_020791C0(NamingScreen *namingScreen, charcode_t charCode, BOOL isButtonInput)
{
    if (charCode == NMS_CONTROL_SPACE || charCode == NMS_CONTROL_SKIP) {
        charCode = CHAR_WIDE_SPACE;
    }

    if (namingScreen->type == NAMING_SCREEN_TYPE_4) {
        if (charCode == NMS_BUTTON_PAGE_UPPER
            || charCode == NMS_BUTTON_PAGE_LOWER
            || charCode == NMS_BUTTON_PAGE_OTHERS
            || charCode == NMS_BUTTON_PAGE_JP_UNUSED) {
            charCode = CHAR_WIDE_SPACE;
        }
    }

    switch (charCode) {
    case NMS_CONTROL_DAKU:
        if (sub_020795FC(42, 82, 1, NMS_CONTROL_DAKU, namingScreen->entryBuf, namingScreen->textCursorPos)) {
            Window_FillTilemap(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], 1);
            sub_02078E7C(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], namingScreen->entryBuf, 0, 0, 12, 0, TEXT_COLOR(14, 15, 1), 0);
            Sound_PlayEffect(0x5EB);
        }
        break;
    case NMS_CONTROL_HANDAKU:
        if (sub_020795FC(72, 82, 2, NMS_CONTROL_HANDAKU, namingScreen->entryBuf, namingScreen->textCursorPos)) {
            Window_FillTilemap(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], 1);
            sub_02078E7C(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], namingScreen->entryBuf, 0, 0, 12, 0, TEXT_COLOR(14, 15, 1), 0);
            Sound_PlayEffect(0x5EB);
        }
        break;
    case NMS_BUTTON_PAGE_JP_UNUSED_2:
        if (sub_02079590(0, 82, namingScreen->entryBuf, namingScreen->textCursorPos)) {
            Window_FillTilemap(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], 1);
            sub_02078E7C(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], namingScreen->entryBuf, 0, 0, 12, 0, TEXT_COLOR(14, 15, 1), 0);
            namingScreen->spritesToUpdate[NMS_SPRITE_JP_UNUSED_2_BUTTON]++;
            Sound_PlayEffect(0x5EB);
        }
        break;
    case NMS_BUTTON_PAGE_UPPER:
    case NMS_BUTTON_PAGE_LOWER:
    case NMS_BUTTON_PAGE_OTHERS:
    case NMS_BUTTON_PAGE_JP_UNUSED:
        if (namingScreen->currentCharsIdx != charCode - NMS_BUTTON_PAGE_UPPER) {
            namingScreen->state.changeChars = CC_STATE_LOAD_GRAPHICS;
            namingScreen->currentCharsIdx = charCode - NMS_BUTTON_PAGE_UPPER;
            sub_0207916C(namingScreen->keyboardChars, namingScreen->currentCharsIdx);
            namingScreen->spritesToUpdate[charCode - NMS_BUTTON_PAGE_UPPER]++;
            Sound_PlayEffect(0x69E);
            Sprite_SetDrawFlag(namingScreen->uiSprites[NMS_SPRITE_CURSOR], isButtonInput);
        }
        break;
    case NMS_BUTTON_BACK:
        if (namingScreen->textCursorPos != 0) {
            namingScreen->entryBuf[namingScreen->textCursorPos - 1] = CHAR_EOS;
            namingScreen->textCursorPos--;

            Window_FillTilemap(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], 1);

            if (namingScreen->textCursorPos == 0) {
                Window_CopyToVRAM(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT]);
            } else {
                sub_02078E7C(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], namingScreen->entryBuf, 0, 0, 12, 0, TEXT_COLOR(14, 15, 1), 0);
            }

            sub_0207907C(&namingScreen->windows[NMS_WINDOW_UNK_0], namingScreen->entryBuf, namingScreen->textCursorPos, namingScreen->tmpBuf, namingScreen->pixelBuf, namingScreen->unkJapaneseString);
            sub_02079710(namingScreen->textCursorSprites, namingScreen->textCursorPos, namingScreen->maxChars);

            namingScreen->spritesToUpdate[NMS_SPRITE_BACK_BUTTON]++;

            Sound_PlayEffect(0x5DC);
            Sprite_SetDrawFlag(namingScreen->uiSprites[NMS_SPRITE_CURSOR], isButtonInput);
        }
        break;
    case NMS_BUTTON_OK:
        sub_020143D0(namingScreen->touchscreenIconBlinker);
        Sprite_SetDrawFlag(namingScreen->uiSprites[NMS_SPRITE_CURSOR], isButtonInput);

        if (!namingScreen->printedFromBattleGMM) {
            Sound_PlayEffect(0x5E2);
            namingScreen->spritesToUpdate[NMS_SPRITE_OK_BUTTON]++;
            StartScreenFade(2, 0, 0, 0, 16, 1, HEAP_ID_NAMING_SCREEN_APP);
            return NMS_APP_STATE_WAIT_FADE_OUT;
        } else {
            namingScreen->state.main = NMS_STATE_PRINT_BATTLE_MESSAGE;
        }
        break;
    default:
        if (namingScreen->currentCharsIdx == 4 && charCode == CHAR_WIDE_SPACE) {
            return NMS_APP_STATE_RUNNING;
        }

        if (namingScreen->textCursorPos != namingScreen->maxChars) {
            namingScreen->entryBuf[namingScreen->textCursorPos] = charCode;

            Window_FillTilemap(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], 1);
            sub_02078E7C(&namingScreen->windows[NMS_WINDOW_ENTERED_TEXT], namingScreen->entryBuf, 0, 0, 12, 0, TEXT_COLOR(14, 15, 1), 0);

            namingScreen->textCursorPos++;

            sub_02079710(namingScreen->textCursorSprites, namingScreen->textCursorPos, namingScreen->maxChars);
            Sound_PlayEffect(0x5EB);
            Sprite_SetDrawFlag(namingScreen->uiSprites[NMS_SPRITE_CURSOR], TRUE);
            Sprite_SetExplicitOAMMode(namingScreen->uiSprites[NMS_SPRITE_CURSOR], GX_OAM_MODE_XLU);

            G2_SetBlendAlpha(0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, 8, 8);
            Sprite_SetAnim(namingScreen->uiSprites[NMS_SPRITE_CURSOR], 60);

            namingScreen->keyboardCursor.ignoreInput = TRUE;

            sub_0207907C(&namingScreen->windows[NMS_WINDOW_UNK_0], namingScreen->entryBuf, namingScreen->textCursorPos, namingScreen->tmpBuf, namingScreen->pixelBuf, namingScreen->unkJapaneseString);
        }
    }

    return NMS_APP_STATE_RUNNING;
}
