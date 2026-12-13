/* GTSSelectMon_FreeSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "sprite.h"

void GTSSelectMon_FreeSprites(GTSApplicationState *appState)
{
    for (int i = 0; i < 2; i++) {
        Sprite_Delete(appState->boxArrowSprites[i]);
    }

    Sprite_Delete(appState->cursorSprite);

    for (int i = 0; i < 30; i++) {
        Sprite_Delete(appState->boxSlotIconSprites[i]);
        Sprite_Delete(appState->boxSlotItemSprites[i]);
    }

    for (int i = 0; i < 6; i++) {
        Sprite_Delete(appState->selectPokemonPartySprites[i]);
    }
}
