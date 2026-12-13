/* EncounterEffect_BlendTrainerSpritePltt: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite.h"

void ov05_021E40F0(Sprite *arg0, void *arg1, u32 arg2);
void *GfGfxLoader_GetPlttData(int narcId, int memberNo, NNSG2dPaletteData **ppPlttData, int heapID);

void EncounterEffect_BlendTrainerSpritePltt(Sprite *arg0, int heapID, int trainerClass, u8 fraction, u16 target)
{
    PokemonSpriteTemplate tmpl;
    NNSG2dPaletteData *paletteData;
    void *nclrBuffer;
    u16 *objPltt;

    SpriteSystem_SetTrainerFrontSpriteTemplate(&tmpl, trainerClass);
    objPltt = Heap_Alloc(heapID, 0x20);
    nclrBuffer = GfGfxLoader_GetPlttData(tmpl.narcID, tmpl.palette, &paletteData, heapID);
    BlendPalette(paletteData->pRawData, objPltt, 0x10, fraction, target);
    ov05_021E40F0(arg0, objPltt, 0x20);
    Heap_Free(objPltt);
    Heap_Free(nclrBuffer);
}
