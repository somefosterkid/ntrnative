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

void BoxButtonsGraphics_Free(BoxButtonsGraphics *buttonsGraphics)
{
    if (buttonsGraphics->cellBankBuffer != NULL) {
        Heap_Free(buttonsGraphics->cellBankBuffer);
        buttonsGraphics->cellBankBuffer = NULL;
    }

    if (buttonsGraphics->animBankBuffer != NULL) {
        Heap_Free(buttonsGraphics->animBankBuffer);
        buttonsGraphics->animBankBuffer = NULL;
    }
}

void BoxButtonsGraphics_SetPressedButton(BoxButtonsGraphics *buttonsGraphics, enum BoxButtonsAnim button)
{
    switch (button) {
    case BOX_BUTTONS_ANIM_NONE_PRESSED:
        Sprite_SetAnim(buttonsGraphics->sprite, BOX_BUTTONS_ANIM_NONE_PRESSED);
        break;
    case BOX_BUTTONS_ANIM_PARTY_PRESSED:
        Sprite_SetAnim(buttonsGraphics->sprite, BOX_BUTTONS_ANIM_PARTY_PRESSED);
        break;
    case BOX_BUTTONS_ANIM_CLOSE_PRESSED:
        Sprite_SetAnim(buttonsGraphics->sprite, BOX_BUTTONS_ANIM_CLOSE_PRESSED);
        break;
    }
}
