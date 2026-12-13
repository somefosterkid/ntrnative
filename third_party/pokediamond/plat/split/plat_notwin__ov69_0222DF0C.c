/* ov69_0222DF0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "character_sprite.h"
#include "constants/heap.h"
#include "cutscenes/hall_of_fame_dp.h"
#include "generated/pokemon_data_params.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "nitro/gx/gx_load.h"
#include "nitro/os/ARM9/cache.h"
#include "nnsys/g2d/fmt/g2d_Anim_data.h"
#include "nnsys/g2d/fmt/g2d_Cell_data.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "nnsys/g2d/g2d_Image.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/sprite_animation_frame.h"
#include "trainer_info.h"

void sub_02069010(SpriteAnimFrame *frames, u16 species);

void ov69_0222DF0C(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank)
{
    static const TileRegion tileRegions[2] = {
        FRAME_0_REGION,
        FRAME_1_REGION
    };
    PokemonSpriteTemplate spriteTemplate;
    SpriteResourcesHeader resourceHeader;
    SpriteListTemplate spriteListTemplate;
    NNSG2dImageProxy imageProxy;
    NNSG2dImagePaletteProxy paletteProxy;
    NNSG2dCharacterData *charData;
    NNSG2dPaletteData *paletteData;
    void *ncgrBuffer;
    void *nclrBuffer;
    Pokemon *mon;
    int i;

    resourceHeader.charData = NULL;
    resourceHeader.multiCellBank = NULL;
    resourceHeader.multiCellAnimBank = NULL;
    resourceHeader.isVRamTransfer = 0;
    resourceHeader.cellBank = cellBank;
    resourceHeader.cellAnimBank = animBank;
    resourceHeader.priority = 3;
    resourceHeader.imageProxy = &imageProxy;
    resourceHeader.paletteProxy = &paletteProxy;

    spriteListTemplate.list = hallOfFameMan->spriteList;
    spriteListTemplate.resourceData = &resourceHeader;

    VEC_Set(&(spriteListTemplate.position), 0, 0, 0);

    spriteListTemplate.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    spriteListTemplate.heapID = HEAP_ID_63;

    ncgrBuffer = Graphics_GetCharData(27, 40, FALSE, &charData, HEAP_ID_63);
    nclrBuffer = Graphics_GetPlttData(27, 39, &paletteData, HEAP_ID_63);

    for (i = 0; i < hallOfFameMan->monCount; i++) {
        NNS_G2dInitImageProxy(&imageProxy);
        NNS_G2dInitImagePaletteProxy(&paletteProxy);
        NNS_G2dLoadImage1DMapping(charData, i * 2 * 3200, NNS_G2D_VRAM_TYPE_2DMAIN, &imageProxy);
        NNS_G2dLoadPalette(paletteData, i * 0x20, NNS_G2D_VRAM_TYPE_2DMAIN, &paletteProxy);

        spriteListTemplate.priority = 1 + i;
        hallOfFameMan->monSprites[i] = SpriteList_Add(&spriteListTemplate);

        Sprite_SetDrawFlag(hallOfFameMan->monSprites[i], FALSE);
        mon = Party_GetPokemonBySlotIndex(hallOfFameMan->displayData->party, hallOfFameMan->slotIndexes[i]);
        Pokemon_BuildSpriteTemplateDP(&spriteTemplate, mon, 2);

        hallOfFameMan->species[i] = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);

        CharacterSprite_LoadPokemonSpriteRegion(spriteTemplate.narcID,
            spriteTemplate.character,
            HEAP_ID_63,
            &tileRegions[0],
            hallOfFameMan->objCharBuffer,
            Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL),
            TRUE,
            2,
            hallOfFameMan->species[i]);

        DC_FlushRange(hallOfFameMan->objCharBuffer, 3200);
        GX_LoadOBJ(hallOfFameMan->objCharBuffer, i * 2 * 3200, 3200);

        CharacterSprite_LoadPokemonSpriteRegion(spriteTemplate.narcID,
            spriteTemplate.character,
            HEAP_ID_63,
            &tileRegions[1],
            hallOfFameMan->objCharBuffer,
            Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL),
            TRUE,
            2,
            hallOfFameMan->species[i]);

        DC_FlushRange(hallOfFameMan->objCharBuffer, 3200);
        GX_LoadOBJ(hallOfFameMan->objCharBuffer, i * 2 * 3200 + 3200, 3200);

        Graphics_LoadPalette(spriteTemplate.narcID, spriteTemplate.palette, 1, i * 0x20, 0x20, HEAP_ID_63);
        sub_02069010(&hallOfFameMan->animFrames[i][0], hallOfFameMan->species[i]);
    }

    NNS_G2dInitImageProxy(&imageProxy);
    NNS_G2dInitImagePaletteProxy(&paletteProxy);
    NNS_G2dLoadImage1DMapping(charData, 38400, NNS_G2D_VRAM_TYPE_2DMAIN, &imageProxy);
    NNS_G2dLoadPalette(paletteData, 192, NNS_G2D_VRAM_TYPE_2DMAIN, &paletteProxy);

    SpriteSystem_SetTrainerFrontSpriteTemplate(&spriteTemplate, (TrainerInfo_Gender(hallOfFameMan->displayData->trainerInfo) == 1) ? 1 : 0);
    CharacterSprite_LoadSpriteRegion(spriteTemplate.narcID, spriteTemplate.character, HEAP_ID_63, &tileRegions[0], hallOfFameMan->objCharBuffer);

    DC_FlushRange(hallOfFameMan->objCharBuffer, 3200);
    GX_LoadOBJ(hallOfFameMan->objCharBuffer, 38400, 3200);

    Graphics_LoadPalette(spriteTemplate.narcID, spriteTemplate.palette, 1, 192, 0x20, HEAP_ID_63);

    spriteListTemplate.priority = 0;
    hallOfFameMan->sprite = SpriteList_Add(&spriteListTemplate);

    Sprite_SetDrawFlag(hallOfFameMan->sprite, FALSE);
    Heap_Free(nclrBuffer);
    Heap_Free(ncgrBuffer);
}
