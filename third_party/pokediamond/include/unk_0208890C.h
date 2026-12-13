#ifndef POKEDIAMOND_UNK_0208890C_H
#define POKEDIAMOND_UNK_0208890C_H

#include "player_data.h"
#include "script.h"

struct Bag;
struct Options;
struct SaveData;

#include "../layer/poffin_berry_selection_context.h"
typedef struct PoffinBerrySelectionContext PoffinBerrySelectionContext;

struct PoffinBerrySelectionContext *sub_0208890C(u32, struct SaveData *save, enum HeapID heapID, struct JournalEntry *);
void sub_02088950(struct FieldSystem *fieldSystem, struct PoffinBerrySelectionContext *);
struct PoffinBerrySelectionContext *sub_02088960(struct FieldSystem *fieldSystem, u32, enum HeapID heapID);

#endif
