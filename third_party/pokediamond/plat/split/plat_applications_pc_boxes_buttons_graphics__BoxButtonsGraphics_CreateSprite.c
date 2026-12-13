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



void BoxButtonsGraphics_Free(BoxButtonsGraphics *buttonsGraphics);

void BoxButtonsGraphics_SetPressedButton(BoxButtonsGraphics *buttonsGraphics, enum BoxButtonsAnim button);


/* D/P ov14_021E0C7C: Platinum BoxButtonsGraphics_Init; D/P loads the banks by NARC id (no open NARC handle) */
BOOL ov14_021E0C7C(BoxButtonsGraphics *buttonsGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, SpriteList *spriteList);

void BoxButtonsGraphics_CreateSprite(BoxButtonsGraphics *buttonsGraphics)
{
    SpriteResourcesHeader srHeader;

    NNS_G2dInitImageProxy(&buttonsGraphics->imageProxy);

    Graphics_LoadImageMapping(18, 9, TRUE, IMAGE_MAPPING_LAYOUT_1D, 0, NNS_G2D_VRAM_TYPE_2DMAIN, BOX_BUTTONS_TILE_BASE * TILE_SIZE_4BPP, HEAP_ID_BOX_GRAPHICS, &buttonsGraphics->imageProxy);
    SpriteResourcesHeader_InitFromProxies(&srHeader, &buttonsGraphics->imageProxy, BoxGraphics_GetImagePaletteProxy(buttonsGraphics->boxGraphics), buttonsGraphics->cellBank, buttonsGraphics->animBank, 2);
    buttonsGraphics->sprite = BoxGraphics_CreateSprite(buttonsGraphics->spriteList, &srHeader, BOX_BUTTONS_X + BoxGraphics_GetCompareModeXOffset(buttonsGraphics->boxGraphics), BOX_BUTTONS_Y, 44, NNS_G2D_VRAM_TYPE_2DMAIN);
    Sprite_SetExplicitPalette(buttonsGraphics->sprite, 1);
}
