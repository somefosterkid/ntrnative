#ifndef LAYER_SAVE_DATA_H
#define LAYER_SAVE_DATA_H

#include <nitro/types.h>
#include "save_array_header.h"
#include "save_slot_spec.h"
#include "async_write_manager.h"

struct SaveData {
    /* 0x00 */ BOOL backupExists;
    /* 0x04 */ BOOL dataExists;
    /* 0x08 */ BOOL isNewGameData;
    /* 0x0C */ BOOL fullSaveRequired;
    /* 0x10 */ u32 loadCheckStatus;
    /* 0x14 */ struct MATHCRC16Table crcTable;   /* plat: u16 crcTable[256]; */
    /* 0x214 */ u8 dynamic_region[131072];
    /* 0x20214 */ u32 unk_20214;
    /* 0x20218 */ u32 unk_20218[2];
    /* 0x20220 */ u8 unk_20220[2];
    /* 0x20222 */ u8 filler_20222[2];
    /* 0x20224 */ struct SaveArrayHeader arrayHeaders[36];   /* plat: u32 arrayHeaders[144]; */
    /* 0x20464 */ struct SaveSlotSpec saveSlotSpecs[2];   /* plat: u32 saveSlotSpecs[6]; */
    /* 0x2047C */ struct AsyncWriteManager asyncWriteMan;   /* plat: u32 asyncWriteMan[9]; */
    /* 0x204A0 */ u32 unk_204A0;
    /* 0x204A4 */ u32 unk_204A4;
};

#endif // LAYER_SAVE_DATA_H
