#ifndef LAYER_POFFIN_BERRY_SELECTION_CONTEXT_H
#define LAYER_POFFIN_BERRY_SELECTION_CONTEXT_H

#include <nitro/types.h>

/* D/P layout, proven from sub_0208890C (alloc 0x20) and its overlay users. Platinum's unk_20 / voiceChat do not exist here. */
struct PoffinBerrySelectionContext {
    /* 0x00 */ int unused;
    /* 0x04 */ int isInGroup;
    /* 0x08 */ struct SavePoffinData *poffinCase;
    /* 0x0C */ struct SaveData *saveData;
    /* 0x10 */ struct PlayerProfile *trainerInfo;
    /* 0x14 */ struct Bag *bag;
    /* 0x18 */ struct Options *options;
    /* 0x1C */ struct JournalEntry *journalEntry;
};

#endif // LAYER_POFFIN_BERRY_SELECTION_CONTEXT_H
