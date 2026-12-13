#ifndef POKEDIAMOND_HALL_OF_FAME_H
#define POKEDIAMOND_HALL_OF_FAME_H

#define NUM_HOF_RECORDS 30

#include "RTC_api.h"
#include "pokemon.h"

#include "../layer/hall_of_fame_pokemon.h"

#include "../layer/hall_of_fame_entry.h"

#include "../layer/hall_of_fame.h"

struct HofDisplayMon {
    struct String *nickname;
    struct String *otname;
    u32 personality;
    u32 otid;
    u16 species;
    u8 level;
    u8 form;
    u16 moves[4];
};

u32 Save_HOF_sizeof(void);
void Save_HOF_Init(struct HallOfFame *hof);
void Save_HOF_RecordParty(struct HallOfFame *hof, struct Party *party, RTCDate *date);
u32 Save_HOF_GetNumRecords(struct HallOfFame *hof);
int Save_HOF_TranslateRecordIdx(struct HallOfFame *hof, int a1);
u32 Save_HOF_RecordCountMons(struct HallOfFame *hof, int a1);
void Save_HOF_GetMonStatsByIndexPair(struct HallOfFame *hof, int a1, int a2, struct HofDisplayMon *dest);
void Save_HOF_GetClearDate(struct HallOfFame *hof, int a1, RTCDate *dest);

#endif // POKEDIAMOND_HALL_OF_FAME_H
