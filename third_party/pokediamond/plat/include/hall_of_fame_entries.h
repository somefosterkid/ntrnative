#ifndef POKEPLATINUM_HALL_OF_FAME_ENTRIES_H
#define POKEPLATINUM_HALL_OF_FAME_ENTRIES_H

#include <nitro/rtc.h>

#include "constants/moves.h"
#include "constants/pokemon.h"

#include "party.h"
#include "string_gf.h"

#define MAX_HALL_OF_FAME_ENTRIES 30

#include "../../layer/hall_of_fame_pokemon.h"

#include "../../layer/hall_of_fame_entry.h"

#include "../../layer/hall_of_fame.h"

typedef struct PCHallOfFamePokemon {
    String *nickname;
    String *OTName;
    u32 personality;
    u32 OTID;
    u16 species;
    u8 level;
    u8 form;
    u16 moves[LEARNED_MOVES_MAX];
} PCHallOfFamePokemon;

int HallOfFame_SaveSize(void);
void HallOfFame_Init(HallOfFame *hallOfFame);
void HallOfFame_AddEntry(HallOfFame *hallOfFame, const Party *party, const RTCDate *date);
u32 HallOfFame_GetStoredEntriesCount(const HallOfFame *hallOfFame);
u32 HallOfFame_GetEntryNum(const HallOfFame *hallOfFame, int entryIndex);
u32 HallOfFame_GetEntryPokemonCount(const HallOfFame *hallOfFame, int entryIndex);
void HallOfFame_GetEntryPokemonData(const HallOfFame *hallOfFame, int entryIndex, int pokemonIndex, PCHallOfFamePokemon *pcHallOfFameMon);
void HallOfFame_GetEntryDate(const HallOfFame *hallOfFame, int entryIndex, RTCDate *date);

#endif // POKEPLATINUM_HALL_OF_FAME_ENTRIES_H
