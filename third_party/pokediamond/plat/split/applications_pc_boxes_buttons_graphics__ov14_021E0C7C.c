#include "names/plat_applications_pc_boxes_buttons_graphics__ov14_021E0D3C.h"
#include "error_handling.h"
#include "applications/pc_boxes/buttons_graphics.h"

#include <nitro.h>
#include <string.h>

#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"

#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "sprite.h"

BOOL BoxButtonsGraphics_Init(BoxButtonsGraphics *buttonsGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, SpriteList *spriteList);

void BoxButtonsGraphics_CreateSprite(BoxButtonsGraphics *buttonsGraphics);

void BoxButtonsGraphics_Free(BoxButtonsGraphics *buttonsGraphics);

void BoxButtonsGraphics_SetPressedButton(BoxButtonsGraphics *buttonsGraphics, enum BoxButtonsAnim button);


/* D/P ov14_021E0C7C: Platinum BoxButtonsGraphics_Init; D/P loads the banks by NARC id (no open NARC handle) */
BOOL ov14_021E0C7C(BoxButtonsGraphics *buttonsGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, SpriteList *spriteList)
{
    buttonsGraphics->boxGraphics = boxGraphics;
    buttonsGraphics->unusedSpriteList = spriteList;
    buttonsGraphics->unusedBoxApp = boxApp;
    buttonsGraphics->spriteList = spriteList;
    buttonsGraphics->sprite = NULL;
    buttonsGraphics->cellBankBuffer = Graphics_GetCellBank(18, 10, TRUE, &buttonsGraphics->cellBank, HEAP_ID_BOX_GRAPHICS);
    buttonsGraphics->animBankBuffer = Graphics_GetAnimBank(18, 11, TRUE, &buttonsGraphics->animBank, HEAP_ID_BOX_GRAPHICS);

    if (buttonsGraphics->cellBankBuffer == NULL || buttonsGraphics->animBankBuffer == NULL) {
        return FALSE;
    }

    return TRUE;
}
