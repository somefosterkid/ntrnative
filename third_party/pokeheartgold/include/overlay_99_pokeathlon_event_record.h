#ifndef POKEHEARTGOLD_OVERLAY_99_POKEATHLON_EVENT_RECORD_H
#define POKEHEARTGOLD_OVERLAY_99_POKEATHLON_EVENT_RECORD_H

// PokeathlonEventRecord: merged by tools/hg/promote.py from 1 m2c local copies (1 variants, base
// src/overlay_99_021E7150_021E83F4_021E83F4.c) and 145 accesses; fields at every accessed offset, pads elsewhere.

#include "constants/heap.h"
#include "overlay_99.h"
#include "pm_string.h"

struct BgConfig;
struct ManagedSprite;
struct NARC;
struct PokeathlonSpriteContext;
struct Ov98TextSys;

// The record screen's working copy (ov99_021E93DC allocates it with sizeof() on DS 0x1C0): the launch args, the ten
// solo records (with the default entry inserted by ov99_021E92EC) and a scratch name string.
typedef struct PokeathlonEventRecordData {
    PokeathlonEventRecordArgs *args;
    Pokeathlon_RecordsSolo records[10];
    String *name;
} PokeathlonEventRecordData;

typedef struct PokeathlonEventRecord {
    struct PokeathlonEventRecordData *data;
    struct BgConfig *bgConfig;
    struct NARC *narc;
    enum HeapID heapId;
    struct Ov98TextSys *textContext;
    struct PokeathlonSpriteContext *spriteContext;
    struct ManagedSprite *sprites[37];
    s8 cursor;
    s8 lastColumn;
    u8 pad_AE[0x2];
    BOOL linkMode;
    BOOL modeSwitchRequested;
    BOOL eventChanged;
    int noRecord[10];
} PokeathlonEventRecord;

// sizeof(PokeathlonEventRecord) == 0xe4

#endif // POKEHEARTGOLD_OVERLAY_99_POKEATHLON_EVENT_RECORD_H
