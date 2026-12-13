#include "applications/poketch/trainer_counter/graphics.h"

#include <nitro.h>

#include "struct_defs/radar_chain_records.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "pokemon_icon.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_RefreshActiveChain(SysTask *task, void *taskMan);
void Task_PlayCry(SysTask *task, void *taskMan);

void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData);
static void UnloadSprites(TrainerCounterGraphics *graphics);
void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, u32 chainLength);

BOOL PoketchTrainerCounterGraphics_New(TrainerCounterGraphics **dest, const TrainerCounterData *chainData, BgConfig *bgConfig);

void PoketchTrainerCounterGraphics_Free(TrainerCounterGraphics *graphics);

extern const PoketchTask sTrainerCounterTasks[5];

void PoketchTrainerCounterGraphics_StartTask(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID);

BOOL PoketchTrainerCounterGraphics_TaskIsNotActive(TrainerCounterGraphics *graphics, enum TrainerCounterGraphicsTask taskID);

BOOL PoketchTrainerCounterGraphics_NoActiveTasks(TrainerCounterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RefreshActiveChain(SysTask *task, void *taskMan);

void Task_PlayCry(SysTask *task, void *taskMan);

void SetupSprites(TrainerCounterGraphics *graphics, const TrainerCounterData *chainData)
{
    static const PoketchAnimation_AnimationData animData[] = {
        {
            .translation = { FX32_CONST(96), FX32_CONST(32) },
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 10,
            .hasAffineTransform = TRUE,
        },
        {
            .translation = { FX32_CONST(112), FX32_CONST(80) },
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 0,
            .hasAffineTransform = TRUE,
        },
        {
            .translation = { FX32_CONST(176), FX32_CONST(96) },
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 1,
            .hasAffineTransform = TRUE,
        },
        {
            .translation = { FX32_CONST(48), FX32_CONST(104) },
            .animIdx = 4,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 2,
            .hasAffineTransform = TRUE,
        },
        {
            .translation = { FX32_CONST(144), FX32_CONST(40) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(144 + 8), FX32_CONST(40) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(144 + 8 * 2), FX32_CONST(40) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(100), FX32_CONST(144) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(100 + 8), FX32_CONST(144) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(100 + 8 * 2), FX32_CONST(144) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(164), FX32_CONST(160) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(164 + 8), FX32_CONST(160) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(164 + 8 * 2), FX32_CONST(160) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(36), FX32_CONST(168) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(36 + 8), FX32_CONST(168) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
        {
            .translation = { FX32_CONST(36 + 8 * 2), FX32_CONST(168) },
            .animIdx = 0,
            .flip = NNS_G2D_RENDERERFLIP_NONE,
            .oamPriority = 2,
            .priority = 3,
            .hasAffineTransform = FALSE,
        },
    };

    PoketchAnimation_LoadSpriteFromNARC(&graphics->monData, NARC_INDEX_GRAPHIC__POKETCH, poke_icon_cell_NCER_lz, poke_icon_anim_NANR_lz, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->digitData, NARC_INDEX_GRAPHIC__POKETCH, trainer_counter_cell_NCER_lz, trainer_counter_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    u32 digitTileCount = Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, trainer_counter_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    digitTileCount /= TILE_SIZE_4BPP;
    graphics->monIconTileOffset = digitTileCount;

    enum Species chainMons[NUM_POKE_ICONS];
    chainMons[0] = chainData->activeSpecies;

    int i, digit, index;
    for (i = 0; i < NUM_RADAR_RECORDS; i++) {
        chainMons[1 + i] = chainData->bestChainSpecies[i];
    }

    for (i = 0; i < NUM_POKE_ICONS; i++) {
        graphics->spriteIndices[i] = PokeIconSpriteIndex(chainMons[i] ? chainMons[i] : 1, FALSE, 0);
    }

    PoketchTask_LoadPokemonIcons(digitTileCount, graphics->spriteIndices, NELEMS(graphics->spriteIndices), TRUE);
    PoketchTask_LoadPokemonIconLuminancePalette(1);

    for (i = 0; i < NUM_SPRITES; i++) {
        graphics->sprites[i] = NULL;
    }

    for (i = 0; i < NUM_POKE_ICONS; i++) {
        graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[i], &graphics->monData);
        PoketchAnimation_SetSpriteCharNo(graphics->sprites[i], digitTileCount + i * 32);

        for (digit = 0; digit < DIGITS_PER_CHAIN; digit++) {
            index = NUM_POKE_ICONS + i * DIGITS_PER_CHAIN + digit;
            graphics->sprites[index] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData[index], &graphics->digitData);
        }

        if (chainMons[i] == SPECIES_NONE) {
            PoketchAnimation_HideSprite(graphics->sprites[i], TRUE);

            for (digit = 0; digit < DIGITS_PER_CHAIN; digit++) {
                index = NUM_POKE_ICONS + i * DIGITS_PER_CHAIN + digit;
                PoketchAnimation_HideSprite(graphics->sprites[index], TRUE);
            }
        } else {
            PoketchAnimation_SetCParam(graphics->sprites[i], 1 + PokeIconPaletteIndex(chainMons[i], 0, FALSE));
            UpdateChainCountDigits(&graphics->sprites[NUM_POKE_ICONS + i * DIGITS_PER_CHAIN], (i == 0) ? chainData->activeChain : chainData->bestChains[i - 1]);
        }
    }
}

void UnloadSprites(TrainerCounterGraphics *graphics);

void UpdateChainCountDigits(PoketchAnimation_AnimatedSpriteData **sprites, u32 chainLength);
