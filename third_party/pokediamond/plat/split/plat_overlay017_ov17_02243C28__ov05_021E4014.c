/*TU*/
#define Graphics_GetCharData GfGfxLoader_GetCharData
#include <nitro.h>
#include <nnsys.h>

#include "constants/heap.h"

#include "graphics.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite.h"

void sub_02008A74(u8 *rawData);
void EncounterEffect_BlendTrainerSpritePltt(Sprite *mugshotSprite, enum HeapID heapID, u32 trainerClass, u32 fraction, u16 target);
void *ov05_021E4080(NNSG2dCharacterData *charData, enum HeapID heapID, u32 *size, u32 unk5);
void ov05_021E4118(Sprite *sprite, void *data, u32 size);

void ov05_021E4014(Sprite *sprite, enum HeapID heapID, u32 trainerClass, u32 fraction, u16 target, u32 unk5)
{
    PokemonSpriteTemplate spriteTemplate;
    NNSG2dCharacterData *charData;
    void *file;
    void *data;
    u32 size;

    SpriteSystem_SetTrainerFrontSpriteTemplate(&spriteTemplate, trainerClass);
    file = Graphics_GetCharData(spriteTemplate.narcID, spriteTemplate.character, FALSE, &charData, heapID);
    sub_02008A74(charData->pRawData);
    EncounterEffect_BlendTrainerSpritePltt(sprite, heapID, trainerClass, fraction, target);
    data = ov05_021E4080(charData, heapID, &size, unk5);
    ov05_021E4118(sprite, data, size);
    Heap_Free(data);
    Heap_Free(file);
}
