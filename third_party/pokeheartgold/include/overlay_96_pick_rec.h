#ifndef POKEHEARTGOLD_OVERLAY_96_PICK_REC_H
#define POKEHEARTGOLD_OVERLAY_96_PICK_REC_H

// One participant-pick record of the PokeathlonCourse data copy area (0x28 bytes each, built by ov96_021EDA58).
// Bit layout read from the asm masks (little-endian bitfields, LSB first).
typedef struct Ov96PickRec {
    u8 unk_00[4];
    u32 mode : 3;        // 0x04 bits 0-2
    u32 maxFlags : 12;   // bits 3-14
    u32 emptyFlags : 12; // bits 15-26
    u32 unk_04_27 : 5;
    u32 maxValue : 16;   // 0x08 bits 0-15
    u32 topFlags : 12;   // bits 16-27
    u32 unk_08_28 : 4;
    u8 unk_0C;
    u8 order[4];         // 0x0D
    u8 unk_11[0x17];
} Ov96PickRec;

#endif // POKEHEARTGOLD_OVERLAY_96_PICK_REC_H
