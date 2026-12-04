#include "global.h"

#include "constants/heap.h"

#include "error_handling.h"
#include "heap.h"
#include "overlay_00_thumb.h"
#include "player_data.h"
#include "unk_02078DD8.h"

WifiStatusData *WifiStatusData_New(PlayerProfile *profile, enum HeapID heapID) {
    WifiStatusData *statusData;

    statusData = Heap_Alloc(heapID, sizeof(WifiStatusData));
    memset(statusData, 0, sizeof(WifiStatusData));
    statusData->activity = 28;
    statusData->gender = PlayerProfile_GetTrainerGender(profile);
    statusData->avatar = PlayerProfile_GetAvatar(profile);
    statusData->version = PlayerProfile_GetVersion(profile);
    statusData->language = PlayerProfile_GetLanguage(profile);
    if (ov00_021E6D60(statusData, sizeof(WifiStatusData)) != 1) {
        GF_AssertFail();
    }
    return statusData;
}
