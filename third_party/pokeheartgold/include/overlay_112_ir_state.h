#ifndef POKEHEARTGOLD_OVERLAY_112_IR_STATE_H
#define POKEHEARTGOLD_OVERLAY_112_IR_STATE_H

// The ov112_021E5A68 unit's static data (Pokewalker IR link). mwcc reaches the unit's statics through two pooled
// base addresses, ov112_021FFAA4 and ov112_021FFB24, so the cut files see them as two objects. The other labels in
// this range are members: ov112_021FFAC0 = Ov112IrState.msgArray, ov112_021FFAF0 = &unk_4C, ov112_021FFAF8 = &unk_54;
// ov112_021FFB08 (OSMutex) and ov112_021FFB20 (OSMessageQueue) follow unk_60.
// Address slots hold RAM pointers or (cast) Pokewalker EEPROM addresses: they are pointers so they stay whole on 64-bit.

typedef struct Ov112IrLink {
    s8 unk_00;
    u8 pad_01[3];
    u32 unk_04;
    s32 unk_08;
    void *unk_0C; // callback (ov112_021E6A6C), set by ov112_021E5D38
    s32 unk_10;
    void *unk_14; // callback (ov112_021E6BDC), set by ov112_021E5D50
    s32 unk_18;
    void *unk_1C; // callback (ov112_021E6F60), set by ov112_021E5D44
    u32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u64 unk_30;
} Ov112IrLink;

// sizeof(Ov112IrLink) == 0x38 (_021FF9E0, the unit's first static block)

typedef struct Ov112IrPeer {
    u32 unk_00;
    u32 unk_04;
    u16 unk_08;
    u16 unk_0A;
    u32 unk_0C;
    u32 unk_10[2]; // OS_GetOwnerRtcOffset() low, high
    u32 unk_18[4]; // OS_GetLowEntropyData(&unk_10[2])
    u8 unk_28[0x33];
    u8 unk_5B_0 : 1;
    u8 unk_5B_1 : 1;
    u8 pad_5C;
    u8 unk_5D;
    u8 pad_5E[2];
    u32 unk_60;
    u8 pad_64[4];
} Ov112IrPeer;

// sizeof(Ov112IrPeer) == 0x68

typedef struct Ov112IrPacket {
    u8 cmd;
    u8 arg;
    u8 crcLo;
    u8 crcHi;
    u32 id;
    u8 payload[1]; // 0x08, size - 8 bytes
} Ov112IrPacket;

typedef struct Ov112IrState {
    u16 unk_00;
    u8 pad_02[2];
    u32 unk_04;
    u8 *unk_08;
    void *unk_0C;
    u8 *unk_10;
    s32 unk_14; // error code
    BOOL unk_18;
    void *msgArray[1];
    Ov112IrPeer *unk_20;
    Ov112IrPeer *unk_24;
    u8 *unk_28;
    u8 *unk_2C;
    u8 *unk_30;
    u8 *unk_34;
    u8 *unk_38;
    u64 unk_3C; // OS_GetTick() at the last packet
    u8 *unk_44;
    u8 *unk_48;
    u8 *unk_4C;
    u8 *unk_50;
    u8 *unk_54;
    u8 *unk_58;
    u8 *unk_5C;
    u8 *unk_60;
} Ov112IrState;

// sizeof(Ov112IrState) == 0x64 (mwcc: u64 is 4-aligned)

typedef struct Ov112IrXfer {
    u8 pad_00[0x1C]; // not reached through this base (ov112_021FFB20's message queue)
    u8 unk1C;
    u8 unk1D;
    u8 pad_1E[2];
    u8 *unk20; // source address (RAM pointer or Pokewalker address)
    u8 *unk24;
    u8 *unk28; // destination address
    u8 *unk2C;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 unk36;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    u8 pad_3E[2];
} Ov112IrXfer;

// sizeof(Ov112IrXfer) == 0x40

typedef struct Ov112IrEntry {
    u32 unk_00; // big-endian on the wire
    u8 pad_04[0x74];
    u16 unk_78;
    u16 unk_7A;
    u32 unk_7C;
    u32 unk_80;
    u8 pad_84[4];
} Ov112IrEntry;

// sizeof(Ov112IrEntry) == 0x88

// The received Pokewalker header (ov112_021FFAA4.unk_38, 0xD4C bytes), byte-swapped in place by ov112_021E6164.
typedef struct Ov112IrHeader {
    u32 unk_00;
    u32 unk_04;
    u8 pad_08[2];
    u16 unk_0A;
    u8 pad_0C[0x64];
    u32 unk_70[7];
    Ov112IrEntry entries[0x18];
} Ov112IrHeader;

// sizeof(Ov112IrHeader) == 0xD4C

extern Ov112IrState ov112_021FFAA4;
extern Ov112IrPacket ov112_021FFA18;
extern Ov112IrXfer ov112_021FFB24;
extern Ov112IrLink _021FF9E0;

#endif // POKEHEARTGOLD_OVERLAY_112_IR_STATE_H
