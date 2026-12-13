#include <nitro.h>

#include "mystery_gift.h"
#include "savedata.h"
#include "savedata/save_table.h"

int ov83_022332B4(SaveData *saveData, MysteryGiftEventHeader *header);

int ov83_022332B4(SaveData *saveData, MysteryGiftEventHeader *header)
{
    u32 validGames;
    MysteryGift *mysteryGift = SaveData_GetMysteryGift(saveData);

    validGames = header->validGames;

    if ((validGames == 0xFFFFFFFF) && (header->id == 0xFFFF)) {
        MysteryGift_Init(mysteryGift);
        SaveData_SaveBlock(saveData, 0);

        OS_ResetSystem(0);
    }

    if (validGames == 0) {
        validGames = ~0;
    }

#ifdef DIAMOND
    if ((validGames & (1 << 10)) == 0) {
#else
    if ((validGames & (1 << 11)) == 0) {
#endif
        return 1;
    }

    if ((header->unique == 1) && (MysteryGift_GetWcIDReceived(mysteryGift, header->id) == 1)) {
        return 2;
    }

    if ((header->hasWonderCard == 1) && (MysteryGift_CheckFreeWcSlotExists(mysteryGift) == 0)) {
        return 4;
    }

    if (MysteryGift_CheckFreePgtSlotExists(mysteryGift) == 0) {
        return 3;
    }

    if (header->fromSharing == 1) {
        return 5;
    }

    return 0;
}
