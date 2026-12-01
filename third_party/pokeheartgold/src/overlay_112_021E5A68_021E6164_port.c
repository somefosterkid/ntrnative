#include "global.h"

#include "overlay_112_ir_state.h"

// ov112_021E6164 (asm-only on DS): PC form only, typed on Ov112IrState / Ov112IrXfer.
#if defined(SDK_PORT) || defined(NONMATCHING)
#define IR_BAD(n) ((*ov112_021FFAA4.unk_34 >> (4 + (n))) & 1)

void ov112_021E5A68(void *buf, s32 size, s32 cmd, s32 flag);
void ov112_021E5EC4(u8 *, u8 *, u16);
void ov112_021E5EEC(void);
void ov112_021E6134(void);
void OS_Halt(void);
void ov112_021E6164(void);

static inline u32 Swap32(u32 x) {
    return ((x >> 8) & 0xFF00) | (u8)(x >> 24) | ((x << 8) & 0xFF0000) | ((x << 24) & 0xFF000000);
}

static inline u16 Swap16(u16 x) {
    return (u16)((u8)(x >> 8) | ((x << 8) & 0xFF00));
}

/* send block ov112_021FFAA4.unk_04 (0..3): state = 0xB0 + 2 * index, copy it out, then ov112_021E5EEC */
#define ov112_SendBlock() ov112_SendBlockIdx(ov112_021FFAA4.unk_04)

static inline void ov112_SendBlockIdx(u32 k) {
    switch (k) {
    case 0:
        ov112_021FFB24.unk1D = 0xB0;
        ov112_021E5EC4(ov112_021FFAA4.unk_34 + 4, (u8 *)0xB804, 0x240);
        break;
    case 1:
        ov112_021FFB24.unk1D = 0xB2;
        ov112_021E5EC4(ov112_021FFAA4.unk_34 + 0x244, (u8 *)0xBA44, 0x2FC);
        break;
    case 2:
        ov112_021FFB24.unk1D = 0xB4;
        ov112_021E5EC4(ov112_021FFAA4.unk_34 + 0x540, (u8 *)0xBD40, 0x188);
        break;
    case 3:
        ov112_021FFB24.unk1D = 0xB6;
        ov112_021E5EC4(ov112_021FFAA4.unk_0C, (u8 *)0xBF00, 0xCBC);
        break;
    }
    ov112_021E5EEC();
}

/* commands 0xB8/0xBA/0xBC/0xBE: block k = (cmd - 0xB8) / 2 is done; mask = 0xF & ~(1 << k) */
static inline void ov112_BlockAck(u8 cmd, u8 bit) {
    u8 *flags;
    u8 low;

    switch (ov112_021FFAA4.unk_04) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (IR_BAD(ov112_021FFAA4.unk_04)) {
            ov112_021E5A68(NULL, 0, 0x9C, 1);
            return;
        }
        break;
    }

    flags = ov112_021FFAA4.unk_34;
    low = *flags & 0xF;
    if ((low & (0xF & ~bit)) == (0xF & ~bit)) {
        *flags = (*flags & ~0xF) | ((u8)(low | bit) & 0xF);
        ov112_SendBlock();
        return;
    }
    if (low & bit) {
        ov112_021E5A68(NULL, 0, 0x9E, 1);
        return;
    }
    ov112_021FFB24.unk1D = cmd;
    ov112_021E5A68(NULL, 0, 0x24, 1);
}

void ov112_021E6164(void) {
    f32 elapsed;
    Ov112IrHeader *hdr;
    Ov112IrEntry *entry;
    int i;

    elapsed = (f32)(((OS_GetTick() - ov112_021FFAA4.unk_3C) << 6) / 0x82EA) / 1000.0f; /* computed, unused (as in the asm) */
    (void)elapsed;

    switch (ov112_021FFB24.unk1D) {
    case 0x46:
        ov112_021FFB24.unk1D = 0x48;
        ov112_021E5EC4((u8 *)0xCE80, ov112_021FFAA4.unk_38, 0xD4C);
        ov112_021E6134();
        return;

    case 0x48:
        /* the received header is big-endian: swap it in place */
        hdr = (Ov112IrHeader *)ov112_021FFAA4.unk_38;
        hdr->unk_0A = Swap16(hdr->unk_0A);
        for (i = 0; i < 7; i++) {
            hdr->unk_70[i] = Swap32(hdr->unk_70[i]);
        }
        hdr->unk_00 = Swap32(hdr->unk_00);
        hdr->unk_04 = Swap32(hdr->unk_04);
        for (i = 0; i < 0x18; i++) {
            entry = &hdr->entries[i];
            entry->unk_00 = Swap32(entry->unk_00);
            entry->unk_78 = Swap16(entry->unk_78);
            entry->unk_7A = Swap16(entry->unk_7A);
            entry->unk_7C = Swap32(entry->unk_7C);
            entry->unk_80 = Swap32(entry->unk_80);
        }
        switch (ov112_021FFB24.unk1C) {
        case 0x60:
            ov112_021FFB24.unk1D = 0x4C;
            ov112_021E5EC4((u8 *)0xDE24, ov112_021FFAA4.unk_30 + 0x224, 0x1568);
            ov112_021E6134();
            return;
        case 0xB0:
        case 0xB2:
        case 0xB4:
        case 0xB6:
        case 0xB8:
        case 0xBA:
        case 0xBC:
        case 0xBE:
            ov112_021FFB24.unk1D = 0x4A;
            ov112_021E5EC4((u8 *)0xB800, ov112_021FFAA4.unk_34, 4);
            ov112_021E6134();
            return;
        default:
            ov112_021FFB24.unk1D = 0x4A;
            ov112_021E5EC4((u8 *)0xB800, ov112_021FFAA4.unk_34, 0x6C8);
            ov112_021E6134();
            return;
        }

    case 0x4A:
        switch (ov112_021FFB24.unk1C) {
        case 0x52:
            ov112_021E5A68(NULL, 0, 0x24, 1);
            return;
        case 0x40:
            ov112_021FFB24.unk1D = 0x4C;
            ov112_021E5EC4((u8 *)0xDE24, ov112_021FFAA4.unk_30 + 0x224, 0x1568);
            ov112_021E6134();
            return;
        case 0xB0:
        case 0xB2:
        case 0xB4:
        case 0xB6:
            i = (ov112_021FFB24.unk1C - 0xB0) / 2;
            if (IR_BAD(i)) {
                ov112_021E5A68(NULL, 0, 0x9C, 1);
                return;
            }
            ov112_SendBlockIdx(i);
            return;
        case 0xB8:
            ov112_BlockAck(0xB8, 1);
            return;
        case 0xBA:
            ov112_BlockAck(0xBA, 2);
            return;
        case 0xBC:
            ov112_BlockAck(0xBC, 4);
            return;
        case 0xBE:
            ov112_BlockAck(0xBE, 8);
            return;
        default:
            OS_Halt();
            return;
        }

    case 0x4C:
        ov112_021E5A68(NULL, 0, 0x24, 1);
        return;
    }
}
#endif
