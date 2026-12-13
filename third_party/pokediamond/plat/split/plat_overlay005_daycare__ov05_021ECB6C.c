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

void Egg_BuildMoveset(Pokemon *egg, BoxPokemon *father, BoxPokemon *mother)
{
    u16 i, j, v2, species, levelUpMoveCount, eggMoveCount, form;
    EggMoveBuilder *builder = Heap_Alloc(HEAP_ID_FIELD1, sizeof(EggMoveBuilder));

    v2 = 0;

    MI_CpuClearFast(builder, sizeof(EggMoveBuilder));

    species = Pokemon_GetValue(egg, MON_DATA_SPECIES, NULL);
    form = Pokemon_GetValue(egg, MON_DATA_FORM, NULL);
    levelUpMoveCount = Pokemon_LoadLevelUpMoveIdsOf(species, form, builder->eggSpeciesLevelUpMoves);

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        builder->fatherMoves[i] = BoxPokemon_GetValue(father, MON_DATA_MOVE1 + i, NULL);
        builder->motherMoves[i] = BoxPokemon_GetValue(mother, MON_DATA_MOVE1 + i, NULL);
    }

    eggMoveCount = LoadSpeciesEggMoves(egg, builder->eggSpeciesEggMoves);

    // Egg moves from the father
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (builder->fatherMoves[i] != MOVE_NONE) {
            for (j = 0; j < eggMoveCount; j++) {
                if (builder->fatherMoves[i] == builder->eggSpeciesEggMoves[j]) {
                    if (Pokemon_AddMove(egg, builder->fatherMoves[i]) == LEARNSET_ALL_SLOTS_FILLED) {
                        Pokemon_ReplaceMove(egg, builder->fatherMoves[i]);
                    }
                    break;
                }
            }
        } else {
            break;
        }
    }

    // TM/HM moves from the father
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (builder->fatherMoves[i] != MOVE_NONE) {
            for (j = 0; j < NUM_TMHMS; j++) {
                if (builder->fatherMoves[i] == Item_MoveForTMHM(ITEM_TM01 + j)) {
                    if (CanPokemonFormLearnTM(species, form, j)) {
                        if (Pokemon_AddMove(egg, builder->fatherMoves[i]) == LEARNSET_ALL_SLOTS_FILLED) {
                            Pokemon_ReplaceMove(egg, builder->fatherMoves[i]);
                        }
                    }
                }
            }
        }
    }

    // Level-up moves that both parents know
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (builder->fatherMoves[i] == MOVE_NONE) {
            break;
        }

        for (j = 0; j < LEARNED_MOVES_MAX; j++) {
            if (builder->fatherMoves[i] == builder->motherMoves[j] && builder->fatherMoves[i] != MOVE_NONE) {
                builder->sharedMoves[v2++] = builder->fatherMoves[i];
            }
        }
    }

    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (builder->sharedMoves[i] == MOVE_NONE) {
            break;
        }

        for (j = 0; j < levelUpMoveCount; j++) {
            if (builder->eggSpeciesLevelUpMoves[j] != MOVE_NONE) {
                if (builder->sharedMoves[i] == builder->eggSpeciesLevelUpMoves[j]) {
                    if (Pokemon_AddMove(egg, builder->sharedMoves[i]) == LEARNSET_ALL_SLOTS_FILLED) {
                        Pokemon_ReplaceMove(egg, builder->sharedMoves[i]);
                    }
                    break;
                }
            }
        }
    }

    Heap_Free(builder);
}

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
