#include "scroll_prompts.h"

#include <nitro.h>
#include <string.h>

#include "overlay005/sprite_resource_manager.h"

#include "heap.h"
#include "narc.h"
#include "sprite.h"
#include "sprite_system.h"

#include "res/graphics/scroll_prompts/scroll_prompts.naix"

extern const SpriteTemplate sArrowSpriteTemplates[2];

ScrollPrompts *ScrollPrompts_New(enum HeapID heapID);

void ScrollPrompts_Free(ScrollPrompts *prompts)
{
    for (int i = 0; i < SCROLL_PROMPT_ARROW_COUNT; i++) {
        if (prompts->arrowSprites[i] != NULL) {
            Sprite_DeleteAndFreeResources(prompts->arrowSprites[i]);
        }
    }

    SpriteResourceManager_Cleanup(&prompts->spriteManager);
    Heap_Free(prompts);
}

void ScrollPrompts_UpdateAnim(ScrollPrompts *prompts)
{
    for (int i = 0; i < SCROLL_PROMPT_ARROW_COUNT; i++) {
        if (prompts->arrowSprites[i] != NULL) {
            Sprite_UpdateAnim(prompts->arrowSprites[i]->sprite, FX32_ONE);
        }
    }

    SpriteList_Update(prompts->spriteManager.spriteList);
}

void ScrollPrompts_SetPosition(ScrollPrompts *prompts, s16 x, s16 topArrowY, s16 bottomArrowY)
{
    ManagedSprite_SetPositionXY(prompts->arrowSprites[SCROLL_PROMPT_TOP_ARROW], x, topArrowY);
    ManagedSprite_SetPositionXY(prompts->arrowSprites[SCROLL_PROMPT_BOTTOM_ARROW], x, bottomArrowY);
}

void ScrollPrompts_SetDrawFlag(ScrollPrompts *prompts, u16 arrowIndex, BOOL draw)
{
    if (arrowIndex >= SCROLL_PROMPT_ARROW_COUNT) {
        return;
    }

    ManagedSprite_SetDrawFlag(prompts->arrowSprites[arrowIndex], draw);
}
