#ifndef POKEHEARTGOLD_OVERLAY_96_OV96_ROWER_AI_H
#define POKEHEARTGOLD_OVERLAY_96_OV96_ROWER_AI_H



struct Ov96Rower;

// Pokeathlon course AI state (Heap_Alloc(heapID, 1000) in ov96_02200E3C, stored at Ov96RowerWork.unk3DC).

typedef struct Ov96AiRef {
    struct Ov96Rower *rower; // 0x00
    s32 unk04;               // 0x04
    s32 x;                   // 0x08
    s32 y;                   // 0x0C
} Ov96AiRef; // size = 0x10

// Obstacle table row, filled by ov96_02200E80 from the NARC member (30 rows).
typedef struct Ov96AiObstacle {
    s32 active; // 0x00
    s32 x;      // 0x04
    s32 y;      // 0x08
    s32 kind;   // 0x0C
    s32 size;   // 0x10
} Ov96AiObstacle; // size = 0x14

// One candidate target cell of the 4x4 grid; score sits at +0x10 where ov96_022014A4 reads it.
typedef struct Ov96AiCell {
    s32 centerX; // 0x00
    s32 centerY; // 0x04
    s32 targetX; // 0x08
    s32 targetY; // 0x0C
    s16 score;   // 0x10
    s16 index;   // 0x12
} Ov96AiCell; // size = 0x14

typedef struct Ov96RowerAi {
    Ov96AiRef refs[4];          // 0x000
    Ov96AiObstacle obst[30];    // 0x040
    u8 lane[4];                 // 0x298
    Ov96AiCell cells[16];       // 0x29C
    s32 unk3DC;                 // 0x3DC
    u8 unk3E0;                  // 0x3E0
    u8 unk3E1;                  // 0x3E1
    u8 unk3E2;                  // 0x3E2
    u8 unk3E3;                  // 0x3E3
    u8 unk3E4;                  // 0x3E4
    u8 unk3E5;                  // 0x3E5
    u8 pad_3E6[2];
} Ov96RowerAi; // size = 0x3E8

#endif // POKEHEARTGOLD_OVERLAY_96_OV96_ROWER_AI_H
