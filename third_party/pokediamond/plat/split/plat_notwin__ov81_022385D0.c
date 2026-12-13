/* ov81_022385D0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/trade_sequence/main.h"
#include "generated/pokemon_data_params.h"
#include "bg_window.h"
#include "character_sprite.h"
#include "constants/heap.h"
#include "graphics.h"
#include "heap.h"
#include "nitro/os/ARM9/cache.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "struct_defs/daycare.h"

void sub_02068B70(PokemonSpriteTemplate *spriteTemplate, BoxPokemon *boxMon, u8 face);

void ov81_022385D0(TradeSequenceData *sequenceData, int pokemonIndex, u32 bgLayer, u32 paletteSlot, BOOL loadBothFrames)
{
    PokemonSpriteTemplate template;
    u32 paletteBank;
    u32 tileBufferSize;
    void *tileBuffer;

    tileBufferSize = (loadBothFrames) ? 0x20 * 200 : 0x20 * 100;
    tileBuffer = Heap_AllocAtEnd(HEAP_ID_TRADE_SEQUENCE, tileBufferSize);

    if (tileBuffer) {
        TileRegion tileRegion = FRAME_0_REGION;
        BoxPokemon *boxMon;
        BOOL wasEncrypted;
        u32 personality;
        u16 species;

        boxMon = (BoxPokemon *)((pokemonIndex == 0) ? sequenceData->animationTemplate->sendingPokemon : sequenceData->animationTemplate->receivingPokemon);
        wasEncrypted = BoxPokemon_EnterDecryptionContext(boxMon);

        sub_02068B70(&template, boxMon, 2);

        personality = BoxPokemon_GetValue(boxMon, MON_DATA_PERSONALITY, NULL);
        species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);

        if (loadBothFrames) {
            tileRegion.width *= 2;
        }

        CharacterSprite_LoadPokemonSpriteRegion(template.narcID, template.character, HEAP_ID_TRADE_SEQUENCE, &tileRegion, tileBuffer, personality, loadBothFrames, FACE_FRONT, species);
        DC_FlushRange(tileBuffer, tileBufferSize);
        Bg_LoadTiles(sequenceData->bgConfig, bgLayer, tileBuffer, tileBufferSize, 0);

        BoxPokemon_ExitDecryptionContext(boxMon, wasEncrypted);
        Heap_Free(tileBuffer);
    }

    paletteBank = (bgLayer >= 4) ? 4 : 0;
    Graphics_LoadPalette(template.narcID, template.palette, paletteBank, paletteSlot * 0x20, 0x20, HEAP_ID_TRADE_SEQUENCE);
}
