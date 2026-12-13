/* Contest_GetActingCompetitionMessageBadMoveType: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_contest_types.h"
#include "overlay017/ov17_022413D8.h"

u32 Contest_GetActingCompetitionMessageBadMoveType(enum PokemonContestType contestType)
{
    const u16 ActingMessagesMoveTypeVoltageDown[CONTEST_TYPE_MAX] = {
        ACTING_COMPETITION_MESSAGE_COOL_MOVE_VOLTAGE_DOWN,
        ACTING_COMPETITION_MESSAGE_BEAUTY_MOVE_VOLTAGE_DOWN,
        ACTING_COMPETITION_MESSAGE_CUTE_MOVE_VOLTAGE_DOWN,
        ACTING_COMPETITION_MESSAGE_SMART_MOVE_VOLTAGE_DOWN,
        ACTING_COMPETITION_MESSAGE_TOUGH_MOVE_VOLTAGE_DOWN,
    };

    return ActingMessagesMoveTypeVoltageDown[contestType];
}
