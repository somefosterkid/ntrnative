/* CutIn_LoadSpriteResources: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov06_0224690C.h"
#include "constants/heap.h"
#include "narc.h"
#include "nitro/fx/fx.h"
#include "nnsys/g2d/g2d_Image.h"
#include "palette.h"
#include "sprite_resource.h"
#include "sprite_util.h"
#include "struct_defs/pokemon.h"

void CutIn_LoadSpriteResources(HMCutIn *cutIn, NARC *narc)
{
    int i;

    CutIn_BuildPokemonSpriteTemplate(cutIn, &cutIn->pokemonSpriteTemplate);
    cutIn->spriteList = SpriteList_InitRendering(32, &cutIn->g2dRenderer, HEAP_ID_FIELD1);
    SetSubScreenViewRect(&cutIn->g2dRenderer, 0, FX32_CONST(512));

    cutIn->charLocation = SpriteResourceCollection_New(4, 0, HEAP_ID_FIELD1);
    cutIn->paletteLocation = SpriteResourceCollection_New(3, 1, HEAP_ID_FIELD1);
    cutIn->cellLocation = SpriteResourceCollection_New(4, 2, HEAP_ID_FIELD1);
    cutIn->animLocation = SpriteResourceCollection_New(2, 3, HEAP_ID_FIELD1);

    // Char Index 0: White Clouds
    cutIn->charSource[0] = SpriteResourceCollection_AddTiles(cutIn->charLocation, narc, 10, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_FIELD1);

    // Char Index 1: Player
    if (cutIn->playerGender == 0) {
        cutIn->charSource[1] = SpriteResourceCollection_AddTiles(cutIn->charLocation, narc, 13, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_FIELD1);
    } else {
        cutIn->charSource[1] = SpriteResourceCollection_AddTiles(cutIn->charLocation, narc, 16, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_FIELD1);
    }

    // Char Index 2: Player's Pokemon
    cutIn->charSource[2] = CutIn_GetParticleCharResource(cutIn, narc);

    // Palette Index 0: White Clouds
    i = 0;
    cutIn->paletteSource[0] = SpriteResourceCollection_AddPalette(cutIn->paletteLocation, narc, 3, FALSE, 0, NNS_G2D_VRAM_TYPE_2DMAIN, 1, HEAP_ID_FIELD1);
    i++;

    // Palette Index 1: Player Female
    if (cutIn->playerGender != 0) {
        cutIn->paletteSource[i] = SpriteResourceCollection_AddPalette(cutIn->paletteLocation, narc, 4, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 1, HEAP_ID_FIELD1);
        i++;
    }

    // Palette Index 1 / 2: Player Male / Part of Clouds
    cutIn->paletteSource[i] = CutIn_GetPlayerMalePlttResource(cutIn, narc);

    // Cell Index 0: White Clouds
    cutIn->cellSource[0] = SpriteResourceCollection_Add(cutIn->cellLocation, narc, 11, FALSE, 1, SPRITE_RESOURCE_CELL, HEAP_ID_FIELD1);

    // Cell Index 1: Player
    if (cutIn->playerGender == 0) {
        cutIn->cellSource[1] = SpriteResourceCollection_Add(cutIn->cellLocation, narc, 14, FALSE, 2, SPRITE_RESOURCE_CELL, HEAP_ID_FIELD1);
    } else {
        cutIn->cellSource[1] = SpriteResourceCollection_Add(cutIn->cellLocation, narc, 17, FALSE, 2, SPRITE_RESOURCE_CELL, HEAP_ID_FIELD1);
    }

    // Cell Index 2: Player's Pokemon
    cutIn->cellSource[2] = SpriteResourceCollection_Add(cutIn->cellLocation, narc, 6, FALSE, 3, SPRITE_RESOURCE_CELL, HEAP_ID_FIELD1);

    // Animation Index 0: White Clouds
    cutIn->animSource[0] = SpriteResourceCollection_Add(cutIn->animLocation, narc, 12, FALSE, 0, SPRITE_RESOURCE_ANIM, HEAP_ID_FIELD1);

    // Animation Index 1: Player
    if (cutIn->playerGender == 0) {
        cutIn->animSource[1] = SpriteResourceCollection_Add(cutIn->animLocation, narc, 15, FALSE, 1, SPRITE_RESOURCE_ANIM, HEAP_ID_FIELD1);
    } else {
        cutIn->animSource[1] = SpriteResourceCollection_Add(cutIn->animLocation, narc, 18, FALSE, 1, SPRITE_RESOURCE_ANIM, HEAP_ID_FIELD1);
    }

    cutIn->pokemonCharSource = CutIn_GetPokemonSpriteSource(cutIn->mon, &cutIn->pokemonSpriteTemplate, HEAP_ID_FIELD1);
    cutIn->pokemonPaletteSource = CutIn_GetPokemonPaletteSource(&cutIn->pokemonSpriteTemplate, HEAP_ID_FIELD1);
}
