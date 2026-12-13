#include "scroll_prompts.h"

#include <nitro.h>
#include <string.h>

#include "overlay005/sprite_resource_manager.h"

#include "heap.h"
#include "narc.h"
#include "sprite.h"
#include "sprite_system.h"

#include "res/graphics/scroll_prompts/scroll_prompts.naix"

const SpriteTemplate sArrowSpriteTemplates[] = {
    {
        .x = 80,
        .y = 16,
        .z = 0,
        .animIdx = 0,
        .priority = 0,
        .plttIdx = 0,
        .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
        .resources = { 0x34D8, 0x34D8, 0x34D8, 0x34D8, 0x0, 0x0 },
        .bgPriority = 0,
        .vramTransfer = FALSE,
    },
    {
        .x = 80,
        .y = 224,
        .z = 0,
        .animIdx = 1,
        .priority = 0,
        .plttIdx = 0,
        .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
        .resources = { 0x34D8, 0x34D8, 0x34D8, 0x34D8, 0x0, 0x0 },
        .bgPriority = 0,
        .vramTransfer = FALSE,
    },
};

ScrollPrompts *ScrollPrompts_New(enum HeapID heapID);

void ScrollPrompts_Free(ScrollPrompts *prompts);

void ScrollPrompts_UpdateAnim(ScrollPrompts *prompts);

void ScrollPrompts_SetPosition(ScrollPrompts *prompts, s16 x, s16 topArrowY, s16 bottomArrowY);

void ScrollPrompts_SetDrawFlag(ScrollPrompts *prompts, u16 arrowIndex, BOOL draw);
