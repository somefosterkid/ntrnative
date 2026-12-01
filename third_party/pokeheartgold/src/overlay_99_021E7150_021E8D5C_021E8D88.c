#include "global.h"

#include "sprite_system.h"
#include "overlay_99_pokeathlon_event_record.h"

ManagedSprite *ov98_0221E6E0(void *, s32 *);

s32 ov99_021E8518(void *, u32, s32);

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_99_021E7150_021E86D4_021E86D4.c (tools/pokehg_abi.py)
void ov99_021E86D4(void *, s32, u8, s32, s32, s32);
#else
s32 ov99_021E86D4(void *, u8, s16, s16, s32, s32);
#endif

extern s32 ov99_021EA394;

#if defined(SDK_PORT) || defined(NONMATCHING)
#define OV99_SPRITE(p, n) ((p)->sprites[n])
#else
// DS: the compiler folds (idx + k) * 4 + 0x18 differently from sprites[idx + k]
#define OV99_SPRITE(p, n) (*(ManagedSprite **)((u8 *)(p) + (n) * 4 + 0x18))
#endif

void ov99_021E8D88(PokeathlonEventRecord *arg0);

void ov99_021E8D88(PokeathlonEventRecord *arg0) {
    s32 sp2C[13] = { 0 };
    u32 i;
    u32 j;
    u8 idx;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            idx = j + i * 5;
            MI_CpuCopy8(&ov99_021EA394, &sp2C[5], 0x18);
            sp2C[4] = 1;
            *(u16 *)&sp2C[0] = j * 0x30 + 0x20;
            *(s16 *)((u8 *)sp2C + 2) = i * 0x40 + 0x48;
            sp2C[2] = 0;
            *(u16 *)((u8 *)sp2C + 6) = 0x10;
            OV99_SPRITE(arg0, idx + 0xC) = ov98_0221E6E0(arg0->spriteContext, sp2C);
            ManagedSprite_SetDrawFlag(OV99_SPRITE(arg0, idx + 0xC), arg0->noRecord[idx] == 0);
            sp2C[2] = 1;
            *(u16 *)((u8 *)sp2C + 6) = 4;
            OV99_SPRITE(arg0, idx + 2) = ov98_0221E6E0(arg0->spriteContext, sp2C);
            ManagedSprite_SetDrawFlag(OV99_SPRITE(arg0, idx + 2), ov99_021E8518(arg0, (s8)idx, 1));
            ManagedSprite_SetAnimateFlag(OV99_SPRITE(arg0, idx + 2), 1);
            ov99_021E86D4(arg0, idx, (u16)(j * 6 + 1), (u16)(i * 8 + 6), arg0->noRecord[idx] == 0, 0);
        }
    }
}

void ov99_021E8EBC(PokeathlonEventRecord *arg0);

void ov99_021E8EBC(PokeathlonEventRecord *arg0) {
    s32 sp14[13] = { 0 };
    u32 i;
    u32 j;
    s32 idx;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            idx = j + i * 3;
            sp14[5] = idx + 2;
            sp14[6] = 2;
            sp14[7] = 2;
            sp14[8] = 2;
            sp14[4] = 2;
            *(u16 *)&sp14[0] = j * 0x18 + 0x3C + i * 8;
            *(s16 *)((u8 *)sp14 + 2) = i * 0x20 + 0x2C;
            sp14[2] = 3 - j;
            OV99_SPRITE(arg0, idx + 0x16) = ov98_0221E6E0(arg0->spriteContext, sp14);
            ManagedSprite_SetAnimateFlag(OV99_SPRITE(arg0, idx + 0x16), 1);
        }
    }
}
