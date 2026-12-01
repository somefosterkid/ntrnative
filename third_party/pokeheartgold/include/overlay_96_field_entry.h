#ifndef POKEHEARTGOLD_OVERLAY_96_FIELD_ENTRY_H
#define POKEHEARTGOLD_OVERLAY_96_FIELD_ENTRY_H

// One of the 3 entries (0x20 bytes) of a PokeathlonFieldData row; only the words read by ov96_021EDA58 are named.
typedef struct PokeathlonFieldEntry {
    s32 unk_00;
    u32 unk_04; // fieldData[4].entries[0]: score counter, capped at 9999 (ov96_021E8228)
    u32 unk_08;
    u8 unk_0C[4];
    s32 unk_10;
    u8 unk_14[8];
    s32 unk_1C;
} PokeathlonFieldEntry;

#endif // POKEHEARTGOLD_OVERLAY_96_FIELD_ENTRY_H
