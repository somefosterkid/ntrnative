#ifndef POKEHEARTGOLD_OVERLAY_96_OV96HURDLE_WORK_H
#define POKEHEARTGOLD_OVERLAY_96_OV96HURDLE_WORK_H

#include "constants/heap.h"

#include "bg_window.h"

struct NNSG2dCharacterData;
struct Ov96SpriteMgr;
struct Ov96SpriteSet;
struct UnkStruct_ov96_021E9A78;
struct Ov96HurdleCpu;
struct Ov96HurdleHud;
struct Ov96Obj;

// Per-frame race state read by ov96_02206380 (ov96_021E8A20(course + 0xF0)); the u32s are bitfields.
typedef struct Ov96HurdleRace {
    u32 pos[4];   // 0x00 x:9 y:9 flag:1 progress:10 level:4
    u32 flagsA;   // 0x10
    u32 flagsB;   // 0x14
    u16 cnt[5];   // 0x18 ring values | unk_B1<<5 | (unk_B0-1)<<7 | unk_A6<<9 | unk_A7<<11
    u16 unk_22;   // 0x22
} Ov96HurdleRace;

// Work area of the Pokeathlon hurdle event (ov96_022047EC allocates it, 0x6c0 bytes).

// Stats the hurdle runner takes from the mon (ov96_02206E88); 0x14 bytes.
typedef struct Ov96MonStats {
    f32 speed;  // 0x0
    f32 power;  // 0x4
    f32 skill;  // 0x8
    u32 jump;   // 0xC
    u8 stamina; // 0x10
} Ov96MonStats;

typedef struct Ov96HurdleRunner {
    void *unk_00[3]; // 0x00 sprite set elems (Ov96SpriteSetElem *; ov96_021EAF8C takes them as LocalMapObject *)
    Ov96MonStats mons[3]; // 0x0C
    struct Ov96Obj *unk_48;
    struct Ov96Obj *unk_4C[2];
    struct Ov96Obj *unk_54;
    VecFx32 pos; // 0x58
    VecFx32 vel; // 0x64
    s16 unk_70;
    u8 unk_72;
    u8 unk_73;
    u32 dir; // 0x74
    u16 unk_78;
    u16 holdFrames; // 0x7A
    VecFx32 tgtA;   // 0x7C
    VecFx32 tgtB;   // 0x88
    u8 unk_94[4];
    u32 unk_98;
    u8 unk_9C;
    u8 unk_9D;
    u8 unk_9E;
    u8 unk_9F;
    u8 unk_A0[2];
    u8 unk_A2;
    u8 unk_A3;
    u8 active; // 0xA4
    u8 unk_A5;
    u8 unk_A6;
    u8 unk_A7;
    u8 unk_A8;
    u8 unk_A9;
    u8 unk_AA;
    u8 unk_AB;
    u16 unk_AC;
    u16 unk_AE;
    u8 unk_B0;
    u8 unk_B1;
    u8 unk_B2;
    u8 slotHit[5]; // 0xB3 on ring slot i (ov96_022078B0)
} Ov96HurdleRunner; // 0xB8

// Per-player input record (0x28 bytes each, read through ov96_021E8A20 from the course data copy area at 0x50).
typedef struct Ov96HurdleInput {
    s32 active; // 0x00
    u8 x;       // 0x04
    u8 y;       // 0x05
    u8 unk_06[2];
    u8 phase;   // 0x08
    u8 unk_09[0x1F];
} Ov96HurdleInput; // 0x28

// ov96_022055AC copies the newest input record (area + 0) into slot 0 (area + 0x50) as 0x24 bytes (4x ldmia{r0,r1} + 1 word).
#define OV96_HURDLE_INPUT_COPY_SIZE 0x24

// Per-runner touch latch (work + 0x304).
typedef struct Ov96HurdleTouch {
    s32 down; // 0x0 pen is on a cell
    s32 held; // 0x4
    s32 unk_8;
} Ov96HurdleTouch; // 0xC

typedef struct Ov96HurdleCell {
    s32 active;
    void *sprite;
    u16 x;
    u16 y;
} Ov96HurdleCell; // 0xC

typedef struct Ov96HurdleCellPair {
    s32 active;
    void *sprites[2];
    u16 x;
    u16 y;
} Ov96HurdleCellPair; // 0x10

typedef struct Ov96HurdlePoint {
    u16 x;
    u16 y;
} Ov96HurdlePoint; // 0x4

typedef struct Ov96HurdleSlot {
    u32 unk_0;
    void *unk_4;
    void *unk_8;
    s32 value;
    Ov96HurdlePoint pt;
} Ov96HurdleSlot; // 0x14

// Slot ring handed to ov96_02207818 / ov96_02207800 / ov96_02207870 as a sub-object of Ov96HurdleWork.
typedef struct Ov96HurdleRing {
    Ov96HurdleSlot slots[5];     // 0x00
    Ov96HurdlePoint points[20];  // 0x64
    u16 cur;                     // 0xB4
    u16 count;                   // 0xB6
} Ov96HurdleRing; // 0xB8

typedef struct Ov96HurdleWork {
    BgConfig *bgConfig; // 0x00
    Window window;      // 0x04
    enum HeapID heapId; // 0x14
    void *unk_18;
    struct NNSG2dCharacterData *unk_1C;
    struct Ov96SpriteMgr *unk_20;
    Ov96HurdleRunner runners[4]; // 0x24
    Ov96HurdleTouch touch[4]; // 0x304
    s32 unk_334[4];
    struct UnkStruct_ov96_021E9A78 *unk_344;
    struct Ov96SpriteSet *unk_348;
    struct Ov96Obj *unk_34C[4];
    struct Ov96Obj *unk_35C[4];
    struct Ov96HurdleCpu *cpu; // 0x36C ov96_02208AA8
    struct Ov96HurdleHud *hud; // 0x370 ov96_02207CCC
    u32 unk_374;
    u32 unk_378;
    Ov96HurdleCell cells[20];      // 0x37C
    Ov96HurdleCellPair pairs[10];  // 0x46C
    u16 unk_50C;
    u8 unk_50E;
    u8 unk_50F;
    u8 unk_510;
    u8 unk_511;
    u8 unk_512;
    u8 unk_513[5];
    u8 cursorA; // 0x518
    u8 unk_519;
    u8 cursorB; // 0x51A
    u8 unk_51B;
    u16 unk_51C;
    u16 unk_51E;
    u16 unk_520;
    u16 unk_522;
    s32 xA[4]; // 0x524
    s32 yA[4]; // 0x534
    s32 xB[4]; // 0x544
    s32 yB[4]; // 0x554
    Ov96HurdleRing ring;            // 0x564
    Ov96HurdlePoint points_61C[20]; // 0x61C
    Ov96HurdlePoint points_66C[10]; // 0x66C
    u8 unk_694[0x28];
    u8 unk_6BC[4];
} Ov96HurdleWork; // 0x6C0

#endif // POKEHEARTGOLD_OVERLAY_96_OV96HURDLE_WORK_H
