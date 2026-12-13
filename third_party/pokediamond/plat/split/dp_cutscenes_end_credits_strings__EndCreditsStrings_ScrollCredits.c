#include "cutscenes/end_credits/strings.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"


enum EndCreditsStringsState {
    END_CREDITS_STRINGS_STATE_PRINTING = 0,
    END_CREDITS_STRINGS_STATE_ALL_PRINTED,
    END_CREDITS_STRINGS_STATE_ALL_ERASED
};

typedef struct EndCreditStringProp {
    u16 messageID;
    u16 yOffset;
    u16 centered;
} EndCreditStringProp;

#define END_CREDITS_NUM_STRINGS 215

extern const EndCreditStringProp ov84_021DA764[END_CREDITS_NUM_STRINGS];
#define sEndCreditStringProps ov84_021DA764

BOOL EndCreditsStrings_ScrollCredits(EndCreditsStringsManager *manager, int scrollSpeed)
{
    if (manager->state == END_CREDITS_STRINGS_STATE_ALL_ERASED) {
        return TRUE;
    } else {
        int nextBottomY = manager->bottomY + scrollSpeed;

        if (manager->state == END_CREDITS_STRINGS_STATE_PRINTING) {
            if (nextBottomY >= sEndCreditStringProps[manager->entryToDraw].yOffset) {
                int xOffset, yOffset;

                MessageLoader_GetString(manager->messageLoader, sEndCreditStringProps[manager->entryToDraw].messageID, manager->string);

                if (sEndCreditStringProps[manager->entryToDraw].centered) {
                    xOffset = (256 - Font_CalcStringWidth(FONT_SYSTEM, manager->string, 0)) / 2;
                } else {
                    xOffset = 32;
                }

                yOffset = sEndCreditStringProps[manager->entryToDraw].yOffset & 0xff;
                Text_AddPrinterWithParamsAndColor(manager->window, FONT_SYSTEM, manager->string, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);

                if (yOffset > (256 - 16)) {
                    Window_FillTilemap(manager->window2, 0x0);
                    Text_AddPrinterWithParamsAndColor(manager->window2, FONT_SYSTEM, manager->string, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);

                    yOffset = 16 - (yOffset - (256 - 16));
                    Window_BlitBitmapRect(manager->window, manager->window2->pixels, 0, yOffset, manager->window2->width * 8, manager->window2->height * 8, 0, 0, TILE_SIZE_4BPP * 8, (16 - yOffset));
                }

                manager->reloadWindow = TRUE;

                if (++(manager->entryToDraw) >= (NELEMS(sEndCreditStringProps) - 1)) {
                    manager->state = END_CREDITS_STRINGS_STATE_ALL_PRINTED;
                }
            }
        }

        manager->bottomY = nextBottomY;

        if (manager->topY > (sEndCreditStringProps[manager->entryToErase].yOffset + 16)) {
            int yOffset = sEndCreditStringProps[manager->entryToErase].yOffset & 0xff;

            if (yOffset <= (256 - 16)) {
                Window_FillRectWithColor(manager->window, 0x0, 0, yOffset, TILE_SIZE_4BPP * 8, 16);
            } else {
                int height1, height2;

                height1 = 16 - (yOffset - (256 - 16));
                height2 = 16 - height1;

                Window_FillRectWithColor(manager->window, 0x0, 0, yOffset, TILE_SIZE_4BPP * 8, height1);
                Window_FillRectWithColor(manager->window, 0x0, 0, 0, TILE_SIZE_4BPP * 8, height2);
            }

            manager->reloadWindow = TRUE;

            if (++(manager->entryToErase) >= NELEMS(sEndCreditStringProps)) {
                manager->state = END_CREDITS_STRINGS_STATE_ALL_ERASED;
            }
        }

        manager->topY += scrollSpeed;

        return FALSE;
    }
}
