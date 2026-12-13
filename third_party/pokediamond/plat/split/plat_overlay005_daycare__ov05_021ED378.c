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

BOOL Daycare_Update(Daycare *daycare, Party *party, FieldSystem *fieldSystem)
{
    u32 i, eggCycles, monCount, compatibilityScore, rand;
    u32 v5 = 0, steps;
    int toSubtract;
    BoxPokemon *boxMon[NUM_DAYCARE_MONS];

    Daycare_CopyDaycareMonToBoxMonArray(daycare, boxMon);

    monCount = 0;

    for (i = 0; i < NUM_DAYCARE_MONS; i++) {
        if (BoxPokemon_GetValue(boxMon[i], 0xab, NULL) != FALSE) {
            DaycareMon_AddSteps(Daycare_GetDaycareMon(daycare, i), 1);
            monCount++;
        }
    }

    if ((Daycare_GetOffspringPersonality(daycare) == FALSE) && (monCount == NUM_DAYCARE_MONS)) {
        if ((DaycareMon_GetSteps(Daycare_GetDaycareMon(daycare, 1)) & 0xff) == 0xff) {
            compatibilityScore = Daycare_GetCompatibilityScore(daycare);
            rand = LCRNG_Next();
            rand = (rand * 100) / 0xffff;

            if (compatibilityScore > rand) {
                Daycare_SetInheritedNature(daycare);
            }
        }
    }

    steps = Daycare_GetStepCounter(daycare);
    Daycare_SetStepCounter(daycare, ++steps);

    if (steps == Daycare_GetEggCycleLength(fieldSystem)) {
        Daycare_SetStepCounter(daycare, 0);
        toSubtract = Party_GetEggCyclesToSubtract(party);

        for (i = 0; i < Party_GetCurrentCount(party); i++) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);

            if (Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL)) {
                if (Pokemon_GetValue(mon, MON_DATA_CHECKSUM_FAILED, NULL)) {
                    continue;
                }

                eggCycles = Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL);

                if (eggCycles != 0) {
                    if (eggCycles >= toSubtract) {
                        eggCycles -= toSubtract;
                    } else {
                        eggCycles--;
                    }

                    Pokemon_SetValue(mon, MON_DATA_FRIENDSHIP, (u8 *)&eggCycles);
                } else {
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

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
