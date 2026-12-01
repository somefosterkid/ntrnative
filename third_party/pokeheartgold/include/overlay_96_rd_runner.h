#ifndef POKEHEARTGOLD_OVERLAY_96_RD_RUNNER_H
#define POKEHEARTGOLD_OVERLAY_96_RD_RUNNER_H

#include "constants/heap.h"

struct PokeathlonCourseData;

typedef struct Ov96Pos16 {
    s16 x;
    s16 y;
} Ov96Pos16;

typedef struct Ov96RdRunner {
    struct PokeathlonCourseData *data;
    s8 state;
    s8 unk5;
    s8 unk6;
    u8 target;
    u32 idx : 2;
    u32 unk8_2 : 2;
    u32 unk8_4 : 1;
    u32 unk8_5 : 1;
    u32 unk8_6 : 26;
} Ov96RdRunner; // size = 0xC

// Allocated by ov96_02219F7C, held in Ov96RdWork.unk_184
typedef struct Ov96RdRunnerPool {
    enum HeapID heapId;
    struct PokeathlonCourseData *course;
    Ov96RdRunner runners[3];
    u8 count;
    u8 pad2D[3];
} Ov96RdRunnerPool; // size = 0x30

#endif // POKEHEARTGOLD_OVERLAY_96_RD_RUNNER_H
