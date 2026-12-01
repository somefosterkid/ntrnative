#include "global.h"

#include "field_system.h"
#include "party.h"
#include "script_pokemon_util.h"

u8 ov01_022062CC(FieldSystem *arg0);

u8 ov01_022062CC(FieldSystem *arg0) {
    return GetIdxOfFirstAliveMonInParty_CrashIfNone(SaveArray_Party_Get(arg0->saveData));
}
