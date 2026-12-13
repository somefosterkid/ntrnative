#ifndef POKEHEARTGOLD_SCREEN_FADE_FX_H
#define POKEHEARTGOLD_SCREEN_FADE_FX_H

#include "global.h"

#include "heap.h"
#include "screen_fade_internal.h"
#include "screen_fade_shape_globals.h"
#include "notwin/screen_fade_work.h"

// The per-effect work records of the screen fade (what ScreenFade.data points to for each FadeType family) and the effect parameter
// tables they are started from. Pointer members, so offsets differ between DS and 64-bit hosts: use the fields, sizeof(T) for allocation.

typedef struct UnkStruct_02011738 {
    const UnkStruct_0200FD8C *unk_00;
    const UnkStruct_0200FD8C *unk_04;
    u16 unk_08;
    u16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u16 unk_0E;
} UnkStruct_02011738;

typedef struct UnkStruct_0200FEA4 {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
} UnkStruct_0200FEA4;

typedef struct UnkStruct_0200FF30 {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
} UnkStruct_0200FF30;

typedef struct UnkStruct_020120D4 {
    UnkStruct_0201076C unk_00;
    const UnkStruct_0200F898 *unk_30C;
    int unk_310;
    int unk_314;
    int unk_318;
    int unk_31C;
    int unk_320;
    int unk_324;
    enum HeapID heapID;
    HardwareWindowSettings *unk_32C;
    ScreenFadeHBlanks *unk_330;
} UnkStruct_020120D4;

typedef struct UnkStruct_02012290 {
    UnkStruct_02010EA4 unk_00;
    UnkStruct_020120D4 unk_4C;
    UnkStruct_0201006C *unk_380;
    u8 unk_384;
    u8 unk_385;
    u8 unk_386;
    u8 unk_387;
} UnkStruct_02012290;

#endif // POKEHEARTGOLD_SCREEN_FADE_FX_H
