#include "pal_park_transfers.h"

#include <nitro.h>
#include <string.h>

#include "pokemon.h"
#include "rtc.h"
#include "dpcall/GF_RTC_DateTimeToSec.h"

int MigratedPokemon_SaveSize(void);

void PalParkTransfer_Init(MigratedPokemon *transferData);

void ClearPalParkTransferPokemonData(MigratedPokemon *transferData);

int GetTransferSlotByTrainerID(MigratedPokemon *transferData, u32 param1);

void BoxMonToTransferData(MigratedPokemon *transfer, BoxPokemon *boxMon, int slot);

void PalParkTransfer_SaveTransferHistory(MigratedPokemon *transferData, u32 gbaTrainerId);

void MigratedPokemon_ConvertToPokemon(const MigratedPokemon *transferData, int slot, Pokemon *mon);

int GetPalParkTransferMonCount(const MigratedPokemon *transferData);

int PalParkTransfer_GetSecondsSinceLastTransfer(const MigratedPokemon *transferData, u32 gbaTrainerId)
{
    s64 currentTime = GF_RTC_DateTimeToSec();

    for (int i = 0; i < MAX_GBA_TRANSFER_HISTORY; i++) {
        if (transferData->gbaTrainerIds[i] == gbaTrainerId) {
            return currentTime - transferData->timeStamps[i];
        }
    }

    return 0;
}

BOOL MacAddressMatchesLastPalParkTransfer(const MigratedPokemon *transferData)
{
    u8 currMacAddress[6];

    OS_GetMacAddress(currMacAddress);

    for (int i = 0; i < 6; i++) {
        if (currMacAddress[i] != transferData->macAddress[i]) {
            return FALSE;
        }
    }

    return TRUE;
}

BOOL RtcOffsetMatchesLastPalParkTransfer(const MigratedPokemon *transferData)
{
    return transferData->rtcOffset == OS_GetOwnerRtcOffset();
}

BOOL IsPalParkTransferMacAddressUnset(const MigratedPokemon *transferData)
{
    int i;
    u8 v1;

    for (v1 = 0, i = 0; i < 6; i++) {
        v1 |= transferData->macAddress[i];
    }

    if (v1 == 0) {
        return TRUE;
    }

    return FALSE;
}
