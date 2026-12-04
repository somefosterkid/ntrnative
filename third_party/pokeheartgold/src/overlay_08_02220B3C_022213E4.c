#include "global.h"

#include "sprite.h"
#include "sprite_system.h"
#include "unk_0208805C.h"
#include "pokemon_types_def.h"
#include "overlay_08_battle_party.h"

void ov08_022213E4(ManagedSprite *managedSprite, u8 anim);

void ov08_022213E4(ManagedSprite *managedSprite, u8 anim) {
    if (ManagedSprite_GetActiveAnim(managedSprite) == anim) {
        return;
    }

    ManagedSprite_SetAnimationFrame(managedSprite, 0);
    ManagedSprite_SetAnim(managedSprite, anim);
}

struct Pokemon;

enum SummaryStatus {
    SUMMARY_CONDITION_POKERUS = 0,
    SUMMARY_CONDITION_PARALYSIS,
    SUMMARY_CONDITION_FREEZE,
    SUMMARY_CONDITION_SLEEP,
    SUMMARY_CONDITION_POISON,
    SUMMARY_CONDITION_BURN,
    SUMMARY_CONDITION_FAINTED,
    SUMMARY_CONDITION_NONE,
};

enum BarColor {
    BARCOLOR_EMPTY = 0,
    BARCOLOR_RED,
    BARCOLOR_YELLOW,
    BARCOLOR_GREEN,

    BARCOLOR_MAX,
};

u8 ov08_02221404(BattlePartyPokemon *battleParty);

u8 ov08_02221404(BattlePartyPokemon *battleParty) {
    if (battleParty->curHP == 0) {
        return 0;
    }

    if ((battleParty->summaryStatus != SUMMARY_CONDITION_NONE) && (battleParty->summaryStatus != SUMMARY_CONDITION_FAINTED)) {
        return 5;
    }

    switch (CalculateHpBarColor(battleParty->curHP, battleParty->maxHP, 48)) {
    case BARCOLOR_MAX:
        return 1;
    case BARCOLOR_GREEN:
        return 2;
    case BARCOLOR_YELLOW:
        return 3;
    case BARCOLOR_RED:
        return 4;
    }

    return 0;
}
