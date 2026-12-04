#ifndef POKEHEARTGOLD_UNK_02078DD8_H
#define POKEHEARTGOLD_UNK_02078DD8_H

#include "global.h"
#include "constants/heap.h"
#include "player_data.h"

// DWC friend status data (0x24 bytes): the player's own copy is published through
// ov00_021E6D60 (DWC_SetOwnStatusData); the Wi-Fi Club keeps one per friend
// (UnkStruct_ov44_0223197C: own + 32 friends, same layout as UnkStruct_ov44_02231958).
typedef struct WifiStatusData {
    u16 unk_00[6];
    u16 unk_0C[6];
    u8 version;  // 0x18: PlayerProfile_GetVersion
    u8 language; // 0x19: PlayerProfile_GetLanguage
    u8 unk_1A;
    u8 activity; // 0x1B: what the player is doing (Wi-Fi Plaza = 28; Wi-Fi Club pairs in sub_02078D24)
    u8 unk_1C;
    u8 avatar;   // 0x1D: PlayerProfile_GetAvatar
    u8 gender;   // 0x1E: PlayerProfile_GetTrainerGender
    u8 unk_1F;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
} WifiStatusData;

WifiStatusData *WifiStatusData_New(PlayerProfile *profile, enum HeapID heapID);
void WifiStatusData_Free(WifiStatusData *statusData);

#endif // POKEHEARTGOLD_UNK_02078DD8_H
