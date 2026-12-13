#include "overlay005/daycare.h"

#include <nitro.h>
#include <string.h>

#include "constants/daycare.h"
#include "constants/items.h"
#include "constants/species.h"
#include "generated/egg_groups.h"
#include "generated/game_records.h"

#include "struct_defs/chatot_cry.h"
#include "struct_defs/daycare.h"

#include "field/field_system.h"

#include "chatot_cry.h"
#include "daycare_save.h"
#include "game_records.h"
#include "heap.h"
#include "item.h"
#include "math_util.h"
#include "message.h"
#include "message_util.h"
#include "party.h"
#include "pokemon.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "trainer_info.h"
#include "unk_02017038.h"
#include "unk_020559DC.h"
#include "unk_02092494.h"

#include "res/pokemon/species_egg_moves.h"

typedef struct {
    int fatherMoves[LEARNED_MOVES_MAX];
    int sharedMoves[LEARNED_MOVES_MAX];
    int motherMoves[LEARNED_MOVES_MAX];
    u16 eggSpeciesLevelUpMoves[50];
    u16 eggSpeciesEggMoves[MAX_EGG_MOVES];
} EggMoveBuilder;

BoxPokemon *Daycare_GetBoxMon(Daycare *daycare, int slot);

extern Daycare *sUnusedDaycareRef;

u8 Daycare_CountMons(Daycare *daycare);

int Daycare_FindFirstEmptySlot(Daycare *daycare);

int BoxPokemon_HoldsMail(BoxPokemon *boxMon);

void Daycare_MoveToDaycareMonFromParty(Party *party, int partySlot, DaycareMon *daycareMon, SaveData *saveData);

void Daycare_MoveToEmptySlotFromParty(Party *party, int partySlot, Daycare *daycare, SaveData *saveData);

void Daycare_ShiftMonSlots(Daycare *daycare);

void ov5_021E63E0(Pokemon *param0);

int Daycare_MoveToPartyFromDaycareMon(Party *party, DaycareMon *daycareMon, StringTemplate *template);

u16 Daycare_MoveToPartyFromDaycareSlot(Party *party, StringTemplate *template, Daycare *daycare, u8 daycareSlot);

int BoxPokemon_GiveExperience(BoxPokemon *boxMon, u32 givenExp);

int Daycare_GiveDaycareMonExperience(DaycareMon *daycareMon);

int DaycareMon_GiveExperience(DaycareMon *daycareMon);

u8 DaycareMon_BufferGainedLevels(DaycareMon *daycareMon, StringTemplate *template);

int DaycareMon_BufferDaycarePrice(DaycareMon *daycareMon, StringTemplate *template);

int Daycare_BufferDaycarePriceBySlot(Daycare *daycare, u8 slot, StringTemplate *template);

u8 Daycare_BufferGainedLevelsInSlot(Daycare *daycare, int slot, StringTemplate *template);

void Daycare_CopyDaycareMonToBoxMonArray(Daycare *daycare, BoxPokemon *boxMon[]);

int Daycare_GetParentToInheritNature(Daycare *daycare);

void Daycare_SetInheritedNature(Daycare *daycare);

void RemoveIVIndexFromList(u8 *ivs, u8 selectedIV);

void Egg_InheritIVs(Pokemon *egg, Daycare *daycare);

u8 LoadSpeciesEggMoves(Pokemon *mon, u16 *eggMoves);

void Egg_BuildMoveset(Pokemon *egg, BoxPokemon *father, BoxPokemon *mother);

void Daycare_ResetPersonalityAndStepCounter(Daycare *daycare);

extern const u16 sIncenseBabyTable[9][3];

u16 Daycare_AlterEggSpeciesWithIncenseItem(u16 species, Daycare *daycare);

void Egg_TryGiveVoltTackle(Pokemon *mon, Daycare *daycare);

u16 Egg_DetermineEggSpeciesAndParentSlots(Daycare *daycare, u8 parentSlots[]);

void Egg_CreateEgg(Pokemon *egg, u16 species, u8 param2, TrainerInfo *trainerInfo, int param4, int metLocation);

void Egg_SetInitialData(Pokemon *mon, u16 species, Daycare *daycare, u32 monOTID, u8 form);

void Daycare_GiveEggFromDaycare(Daycare *daycare, Party *party, TrainerInfo *trainerInfo);

int Party_GetEggCyclesToSubtract(Party *party);

u8 Egg_AreEggGroupsCompatible(u16 *eggGroupSlots1, u16 *eggGroupSlots2);

u8 BoxMon_GetPairDaycareCompatibilityScore(BoxPokemon **boxMonPair);

u8 Daycare_GetCompatibilityScore(Daycare *daycare);

extern const u16 sEggCycleSpecialDates[12];

int Daycare_GetEggCycleLength(FieldSystem *fieldSystem);

BOOL Daycare_Update(Daycare *daycare, Party *party, FieldSystem *fieldSystem);

Pokemon *Party_GetFirstEgg(Party *party)
{
    int i;
    Pokemon *mon;
    int partyCount = Party_GetCurrentCount(party);

    for (i = 0; i < partyCount; i++) {
        mon = Party_GetPokemonBySlotIndex(party, i);

        if (Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL)
            && (Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL) == 0)) {
            return mon;
        }
    }

    return NULL;
}

void ov5_021E72BC(Daycare *daycare, StringTemplate *strTemplate)
{
    BoxPokemon *boxMon[NUM_DAYCARE_MONS];
    u16 v1[MON_NAME_LEN + 1];

    Daycare_CopyDaycareMonToBoxMonArray(daycare, boxMon);

    if (BoxPokemon_GetValue(boxMon[0], MON_DATA_SPECIES, NULL) != SPECIES_NONE) {
        StringTemplate_SetNickname(strTemplate, 0, boxMon[0]);
        StringTemplate_SetOTName(strTemplate, 2, boxMon[0]);
    }

    if (BoxPokemon_GetValue(boxMon[1], MON_DATA_SPECIES, NULL) != SPECIES_NONE) {
        StringTemplate_SetNickname(strTemplate, 1, boxMon[1]);
    }
}

void Daycare_BufferNicknameLevelGender(Daycare *daycare, u32 idxNickname, u32 idxLevel, u32 idxGender, u8 slot, StringTemplate *template)
{
    DaycareMon *daycareMon;
    BoxPokemon *boxMon;
    u8 level, gender;
    u16 species;

    daycareMon = Daycare_GetDaycareMon(daycare, slot);
    boxMon = Daycare_GetBoxMon(daycare, slot);

    StringTemplate_SetNickname(template, idxNickname, boxMon);

    level = BoxPokemon_GiveExperience(boxMon, DaycareMon_GetSteps(daycareMon));
    StringTemplate_SetNumber(template, idxLevel, level, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
    gender = BoxPokemon_GetValue(boxMon, MON_DATA_GENDER, NULL);

    if (gender != GENDER_NONE) {
        species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);

        if (((species == SPECIES_NIDORAN_F) || (species == SPECIES_NIDORAN_M)) && (BoxPokemon_GetValue(boxMon, MON_DATA_HAS_NICKNAME, NULL) == 0)) {
            gender = GENDER_NONE;
        }
    }

    StringTemplate_SetGenderMarker(template, idxGender, gender);
}

u16 Party_StringTemplateSetNicknameReturnSpecies(Party *party, int slot, StringTemplate *strTemplate)
{
    Pokemon *mon = Party_GetPokemonBySlotIndex(party, slot);

    StringTemplate_SetNickname(strTemplate, 0, Pokemon_GetBoxPokemon(mon));
    return Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
}

u8 Daycare_GetState(Daycare *daycare)
{
    u8 numMons;

    if (Daycare_HasEgg(daycare)) {
        return DAYCARE_EGG_WAITING;
    }

    if ((numMons = Daycare_CountMons(daycare))) {
        return numMons + 1; // DAYCARE_ONE_MON or DAYCARE_TWO_MONS
    }

    return DAYCARE_NO_MONS;
}

u8 DaycareCompatibilityScoreToLevel(u32 compatibility)
{
    switch (compatibility) {
    case PARENTS_INCOMPATIBLE:
        return 3;
    case PARENTS_LOW_COMPATIBILITY:
        return 2;
    case PARENTS_MED_COMPATIBILITY:
        return 1;
    case PARENTS_MAX_COMPATIBILITY:
        return 0;
    }

    return 0;
}

extern u32 Daycare_GetCompatibilityLevel(Daycare *daycare)
{
    u8 compatibility = Daycare_GetCompatibilityScore(daycare);
    u8 v1 = DaycareCompatibilityScoreToLevel(compatibility);

    return v1;
}

void Egg_CreateHatchedMonInternal(Pokemon *egg, enum HeapID heapID);

void Egg_CreateHatchedMon(Pokemon *egg, enum HeapID heapID);

u32 BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair);
