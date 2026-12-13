/* TradeRoom_PlayTouchedMonCry: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "chatot_cry.h"
#include "constants/pokemon.h"
#include "generated/species.h"
#include "sound_chatot.h"
#include "sprite.h"
#include "touch_screen.h"

extern const TouchScreenRect ov71_022310AC[];

void TradeRoom_PlayTouchedMonCry(TradeRoom *tradeRoom)
{
    if (tradeRoom->selectedSlot[0] >= MAX_PARTY_SIZE) {
        return;
    }

    int touchedRectIndex = TouchScreen_CheckRectanglePressed(ov71_022310AC);

    if (touchedRectIndex != 0xffffffff) {
        if (tradeRoom->monDisplayData[tradeRoom->selectedSlot[0]].isEgg) {
            return;
        }

        u16 species = tradeRoom->monDisplayData[tradeRoom->selectedSlot[0]].species;

        if (species == SPECIES_CHATOT) {
            Sound_PlayChatotCry(SaveData_GetChatotCry(tradeRoom->saveData), 0, 100, 0);
        } else {
            sub_02005578(species);
        }

        Sprite_SetAnimateFlag(tradeRoom->detailCardSprites[touchedRectIndex], 1);
        Sprite_SetAnim(tradeRoom->detailCardSprites[touchedRectIndex], 4 + touchedRectIndex);
    }
}
