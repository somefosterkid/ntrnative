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

u16 Daycare_MoveToPartyFromDaycareSlot(Party *party, StringTemplate *template, Daycare *daycare, u8 daycareSlot)
{
    u16 movedSpecies;
    DaycareMon *daycareMon = Daycare_GetDaycareMon(daycare, daycareSlot);

    movedSpecies = Daycare_MoveToPartyFromDaycareMon(party, daycareMon, template);
    Daycare_ShiftMonSlots(daycare);

    return movedSpecies;
}

int BoxPokemon_GiveExperience(BoxPokemon *boxMon, u32 givenExp)
{
    Pokemon *mon = Pokemon_New(HEAP_ID_FIELD1);
    BoxPokemon *boxMonRef = Pokemon_GetBoxPokemon(mon);
    int level;
    u32 exp;

    BoxPokemon_Copy(boxMon, boxMonRef);

    exp = BoxPokemon_GetValue(boxMonRef, MON_DATA_EXPERIENCE, NULL);
    exp += givenExp;

    BoxPokemon_SetValue(boxMonRef, MON_DATA_EXPERIENCE, (u8 *)&exp);
    level = BoxPokemon_GetLevel(boxMonRef);
    Heap_Free(mon);

    return level;
}

int Daycare_GiveDaycareMonExperience(DaycareMon *daycareMon)
{
    u8 level, newLevel;
    BoxPokemon *boxMon = DaycareMon_GetBoxMon(daycareMon);
    level = BoxPokemon_GetLevel(boxMon);
    newLevel = BoxPokemon_GiveExperience(boxMon, DaycareMon_GetSteps(daycareMon));

    return newLevel - level;
}

int DaycareMon_GiveExperience(DaycareMon *daycareMon)
{
    u8 level;
    BoxPokemon *boxMon = DaycareMon_GetBoxMon(daycareMon);
    level = BoxPokemon_GiveExperience(boxMon, DaycareMon_GetSteps(daycareMon));

    return level;
}

u8 DaycareMon_BufferGainedLevels(DaycareMon *daycareMon, StringTemplate *template)
{
    int levelsGained;
    String *string;
    charcode_t nickname[MON_NAME_LEN + 1];
    BoxPokemon *boxMon = DaycareMon_GetBoxMon(daycareMon);

    levelsGained = Daycare_GiveDaycareMonExperience(daycareMon);

    StringTemplate_SetNumber(template, 1, levelsGained, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNickname(template, 0, boxMon);
    return levelsGained;
}

int DaycareMon_BufferDaycarePrice(DaycareMon *daycareMon, StringTemplate *template)
{
    u16 gainedLevels;
    BoxPokemon *boxMon = DaycareMon_GetBoxMon(daycareMon);

    gainedLevels = Daycare_GiveDaycareMonExperience(daycareMon);
    StringTemplate_SetNickname(template, 0, boxMon);

    gainedLevels = gainedLevels * 100 + 100;
    StringTemplate_SetNumber(template, 1, gainedLevels, 5, PADDING_MODE_NONE, CHARSET_MODE_EN);

    return gainedLevels;
}

int Daycare_BufferDaycarePriceBySlot(Daycare *daycare, u8 slot, StringTemplate *template)
{
    DaycareMon *daycareMon = Daycare_GetDaycareMon(daycare, slot);
    return DaycareMon_BufferDaycarePrice(daycareMon, template);
}

u8 Daycare_BufferGainedLevelsInSlot(Daycare *daycare, int slot, StringTemplate *template)
{
    DaycareMon *daycareMon = Daycare_GetDaycareMon(daycare, slot);
    BoxPokemon *boxMon = DaycareMon_GetBoxMon(daycareMon);

    if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) != SPECIES_NONE) {
        return DaycareMon_BufferGainedLevels(daycareMon, template);
    }

    return 0;
}

void Daycare_CopyDaycareMonToBoxMonArray(Daycare *daycare, BoxPokemon *boxMon[])
{
    boxMon[0] = Daycare_GetBoxMon(daycare, 0);
    boxMon[1] = Daycare_GetBoxMon(daycare, 1);
}

int Daycare_GetParentToInheritNature(Daycare *daycare)
{
    int i;
    int species[NUM_DAYCARE_MONS], slot = -1, dittoCount;
    BoxPokemon *boxMon[NUM_DAYCARE_MONS];

    Daycare_CopyDaycareMonToBoxMonArray(daycare, boxMon);

    // search for female gender
    for (i = 0; i < NUM_DAYCARE_MONS; i++) {
        if (BoxPokemon_GetGender(boxMon[i]) == GENDER_FEMALE) {
            slot = i;
        }
    }

    // search for ditto
    for (dittoCount = 0, i = 0; i < NUM_DAYCARE_MONS; i++) {
        if ((species[i] = BoxPokemon_GetValue(boxMon[i], MON_DATA_SPECIES, NULL)) == SPECIES_DITTO) {
            dittoCount++;
            slot = i;
        }
    }

    // coin flip on ...two Dittos
    if (dittoCount == NUM_DAYCARE_MONS) {
        if (LCRNG_Next() >= (0xffff / 2)) {
            slot = 0;
        } else {
            slot = 1;
        }
    }

    // Don't inherit nature if not holding Everstone
    if (BoxPokemon_GetValue(boxMon[slot], MON_DATA_HELD_ITEM, NULL) == ITEM_EVERSTONE) {
        if (LCRNG_Next() >= (0xffff / 2)) {
            return -1;
        }
    } else {
        return -1;
    }

    return slot;
}

void Daycare_SetInheritedNature(Daycare *daycare)
{
    u32 personality = 0, newPersonality;
    int slot, nature;
    int natureTries = 0;

    if ((slot = Daycare_GetParentToInheritNature(daycare)) < 0) {
        Daycare_SetOffspringPersonality(daycare, MTRNG_Next());
    } else {
        BoxPokemon *boxMon = Daycare_GetBoxMon(daycare, slot);

        personality = BoxPokemon_GetValue(boxMon, MON_DATA_PERSONALITY, NULL);
        nature = Pokemon_GetNatureOf(personality);

        while (TRUE) {
            newPersonality = MTRNG_Next();

            if ((nature == Pokemon_GetNatureOf(newPersonality)) && (newPersonality != 0)) {
                break;
            }

            if (++natureTries > 2400) {
                break;
            }
        }

        Daycare_SetOffspringPersonality(daycare, newPersonality);
    }
}

void RemoveIVIndexFromList(u8 *ivs, u8 selectedIV)
{
    int i, j;
    u8 temp[STAT_MAX];

    ivs[selectedIV] = 0xff;

    for (i = 0; i < STAT_MAX; i++) {
        temp[i] = ivs[i];
    }

    j = 0;

    for (i = 0; i < STAT_MAX; i++) {
        if (temp[i] != 0xff) {
            ivs[j++] = temp[i];
        }
    }
}

void Egg_InheritIVs(Pokemon *egg, Daycare *daycare)
{
    u8 selectedIVs[NUM_INHERITED_IVS], i, availableIVs[STAT_MAX], slots[NUM_INHERITED_IVS], value;

    for (i = 0; i < STAT_MAX; i++) {
        availableIVs[i] = i;
    }

    for (i = 0; i < NUM_INHERITED_IVS; i++) {
        selectedIVs[i] = availableIVs[LCRNG_Next() % (STAT_MAX - i)];
        RemoveIVIndexFromList(availableIVs, i);
    }

    for (i = 0; i < NUM_INHERITED_IVS; i++) {
        slots[i] = LCRNG_Next() % NUM_DAYCARE_MONS;
    }

    for (i = 0; i < NUM_INHERITED_IVS; i++) {
        BoxPokemon *daycareBoxMon = Daycare_GetBoxMon(daycare, slots[i]);

        switch (selectedIVs[i]) {
        case STAT_HP:
            value = BoxPokemon_GetValue(daycareBoxMon, MON_DATA_HP_IV, NULL);
            Pokemon_SetValue(egg, MON_DATA_HP_IV, (u8 *)&value);
            break;
        case STAT_ATTACK:
            value = BoxPokemon_GetValue(daycareBoxMon, MON_DATA_ATK_IV, NULL);
            Pokemon_SetValue(egg, MON_DATA_ATK_IV, (u8 *)&value);
            break;
        case STAT_DEFENSE:
            value = BoxPokemon_GetValue(daycareBoxMon, MON_DATA_DEF_IV, NULL);
            Pokemon_SetValue(egg, MON_DATA_DEF_IV, (u8 *)&value);
            break;
        case STAT_SPEED:
            value = BoxPokemon_GetValue(daycareBoxMon, MON_DATA_SPEED_IV, NULL);
            Pokemon_SetValue(egg, MON_DATA_SPEED_IV, (u8 *)&value);
            break;
        case STAT_SPECIAL_ATTACK:
            value = BoxPokemon_GetValue(daycareBoxMon, MON_DATA_SPATK_IV, NULL);
            Pokemon_SetValue(egg, MON_DATA_SPATK_IV, (u8 *)&value);
            break;
        case STAT_SPECIAL_DEFENSE:
            value = BoxPokemon_GetValue(daycareBoxMon, MON_DATA_SPDEF_IV, NULL);
            Pokemon_SetValue(egg, MON_DATA_SPDEF_IV, (u8 *)&value);
            break;
        }
    }
}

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

Pokemon *Party_GetFirstEgg(Party *party);

void ov5_021E72BC(Daycare *daycare, StringTemplate *strTemplate);

void Daycare_BufferNicknameLevelGender(Daycare *daycare, u32 idxNickname, u32 idxLevel, u32 idxGender, u8 slot, StringTemplate *template);

u16 Party_StringTemplateSetNicknameReturnSpecies(Party *party, int slot, StringTemplate *strTemplate);

u8 Daycare_GetState(Daycare *daycare);

u8 DaycareCompatibilityScoreToLevel(u32 compatibility);

extern u32 Daycare_GetCompatibilityLevel(Daycare *daycare);

void Egg_CreateHatchedMonInternal(Pokemon *egg, enum HeapID heapID);

void Egg_CreateHatchedMon(Pokemon *egg, enum HeapID heapID);

u32 BoxMon_GetPairDaycareCompatibilityLevel(BoxPokemon **boxMonPair);
