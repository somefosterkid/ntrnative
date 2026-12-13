#include <nitro.h>

#include "applications/poketch/pokemon_history/graphics.h"
#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "pokemon_icon.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "notwin/poketch_pokemon_history_dp.h"


/* rodata stays in the overlay's asm */
extern const BgTemplate ov49_02254D20;
extern const PoketchAnimation_AnimationData ov49_02254D60[MAX_HISTORY_SIZE];

void ov49_02254AC0(PoketchTaskManager *taskMan);
void ov49_02254C04(PokemonHistoryGraphics *graphics, const HistoryDataDP *history);

/* Platinum: Task_DrawBackground */
void ov49_02254AD4(SysTask *task, void *taskMan);

/* Platinum: SetupSprites */
void ov49_02254C04(PokemonHistoryGraphics *graphics, const HistoryDataDP *history)
{
    PoketchTask_LoadPokemonIconLuminancePalette(0);
    /* D/P NARC 12 (graphic/poketch): poke_icon cell 5, anim 6 */
    PoketchAnimation_LoadSpriteFromNARC(&graphics->spriteData, 12, 5, 6, HEAP_ID_POKETCH_APP);

    int i;

    for (i = 0; i < history->count; i++) {
        graphics->iconIndices[i] = PokeIconSpriteIndex(history->mons[i].species, FALSE, history->mons[i].icon);
        graphics->sprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &ov49_02254D60[i], &graphics->spriteData);
        PoketchAnimation_SetSpriteCharNo(graphics->sprites[i], i * 16);
        PoketchAnimation_SetCParam(graphics->sprites[i], PokeIconPaletteIndex(history->mons[i].species, history->mons[i].icon, FALSE));
    }

    for (; i < MAX_HISTORY_SIZE; i++) {
        graphics->sprites[i] = NULL;
    }

    PoketchTask_LoadPokemonIcons(0, graphics->iconIndices, history->count, FALSE);
}
