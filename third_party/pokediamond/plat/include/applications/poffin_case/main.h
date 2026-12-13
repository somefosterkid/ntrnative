#ifndef POKEPLATINUM_POFFIN_CASE_MAIN_H
#define POKEPLATINUM_POFFIN_CASE_MAIN_H

#include "struct_defs/pokemon.h"

#include "bag.h"
#include "game_options.h"
#include "party.h"
#include "poffin.h"
#include "savedata.h"
#include "trainer_info.h"

enum PoffinPreference {
    POFFIN_PREFERENCE_LIKE,
    POFFIN_PREFERENCE_DISLIKE,
    POFFIN_PREFERENCE_NEUTRAL,
};


#include "../../../../layer/poffin_case_app_data.h"
typedef struct PoffinCaseAppData PoffinCaseAppData;
#ifdef __MWERKS__
typedef char LAYER_CHK_PoffinCaseAppData[(sizeof(struct PoffinCaseAppData) == 0x33C) ? 1 : -1];   /* DS size: sub_02087D00 alloc */
#endif

PoffinCaseAppData *PoffinCaseAppData_New(SaveData *saveData, enum HeapID heapID);
void PoffinCaseAppData_Free(PoffinCaseAppData *appData);
enum PoffinPreference PoffinCase_GetPoffinPreference(Poffin *poffin, u8 nature);
void PoffinCase_UpdateMonContestStats(Poffin *poffin, Pokemon *mon);

#endif // POKEPLATINUM_POFFIN_CASE_MAIN_H
