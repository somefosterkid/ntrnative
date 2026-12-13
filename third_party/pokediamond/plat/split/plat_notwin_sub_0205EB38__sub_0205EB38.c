#include "pch/global_pch.h"
/* sub_0205EB38: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "heap.h"
#include "inlines.h"
#include "nnsys/g2d/g2d_Image.h"
#include "overlay005/sprite_resource_manager.h"
#include "scroll_prompts.h"
#include "sprite_system.h"

#include "res/graphics/scroll_prompts/scroll_prompts.naix"
extern const SpriteTemplate sArrowSpriteTemplates[];
extern const SpriteResourceCapacities UNK_020F73B0;

ScrollPrompts *sub_0205EB38(enum HeapID heapID)
{
    SpriteResourceCapacities capacities = UNK_020F73B0;
    ScrollPrompts *prompts = Heap_Alloc(heapID, sizeof(ScrollPrompts));
    MI_CpuClear8(prompts, sizeof(ScrollPrompts));

    SpriteResourceManager_SetCapacities(&prompts->spriteManager, &capacities, 2, HEAP_ID_FIELD2);

    SpriteResourceManager_AddPalette(&prompts->spriteManager, NARC_INDEX_GRAPHIC__FLD_COMACT, scroll_prompts_NCLR, FALSE, 2, NNS_G2D_VRAM_TYPE_2DMAIN, 13528);
    SpriteResourceManager_AddCell(&prompts->spriteManager, NARC_INDEX_GRAPHIC__FLD_COMACT, scroll_prompts_cell_NCER, FALSE, 13528);
    SpriteResourceManager_AddAnimation(&prompts->spriteManager, NARC_INDEX_GRAPHIC__FLD_COMACT, scroll_prompts_anim_NANR, FALSE, 13528);
    SpriteResourceManager_AddTiles(&prompts->spriteManager, NARC_INDEX_GRAPHIC__FLD_COMACT, scroll_prompts_NCGR, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 13528);

    for (u32 i = 0; i < SCROLL_PROMPT_ARROW_COUNT; i++) {
        prompts->arrowSprites[i] = SpriteResourceManager_CreateManagedSprite(&prompts->spriteManager, &sArrowSpriteTemplates[i]);
    }

    return prompts;
}
