#include "pal_park_transfers.h"

#include <nitro.h>
#include <string.h>

#include "pokemon.h"
#include "rtc.h"
#include "dpcall/GF_RTC_DateTimeToSec.h"

int MigratedPokemon_SaveSize(void)
{
    return sizeof(MigratedPokemon);
}

void PalParkTransfer_Init(MigratedPokemon *transferData)
{
    int i;

    MI_CpuClearFast(transferData, sizeof(MigratedPokemon));

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        Pokemon_Init(&transferData->mons[i]);
        GF_ASSERT(Pokemon_GetValue(&transferData->mons[i], 0xab, NULL) == FALSE);
    }
}

void ClearPalParkTransferPokemonData(MigratedPokemon *transferData)
{
    int i;

    MI_CpuClearFast(transferData->mons, sizeof(Pokemon) * CATCHING_SHOW_MONS);

    for (i = 0; i < CATCHING_SHOW_MONS; i++) {
        Pokemon_Init(&transferData->mons[i]);
        GF_ASSERT(Pokemon_GetValue(&transferData->mons[i], 0xab, NULL) == FALSE);
    }
}

int GetTransferSlotByTrainerID(MigratedPokemon *transferData, u32 param1)
{
    int i, slot;
    s64 temp;

    for (i = 0; i < MAX_GBA_TRANSFER_HISTORY; i++) {
        if (transferData->gbaTrainerIds[i] == param1) {
            return i;
        }
    }

    for (i = 0; i < MAX_GBA_TRANSFER_HISTORY; i++) {
        if (transferData->gbaTrainerIds[i] == 0) {
            return i;
        }
    }

    temp = 0x7FFFFFFF;

    // Return oldest transfer slot if all 20 slots have been filled
    for (i = 0; i < MAX_GBA_TRANSFER_HISTORY; i++) {
        if (transferData->timeStamps[i] < temp) {
            temp = transferData->timeStamps[i];
            slot = i;
        }
    }

    return slot;
}

void BoxMonToTransferData(MigratedPokemon *transfer, BoxPokemon *boxMon, int slot)
{
    Pokemon_FromBoxPokemon(boxMon, &transfer->mons[slot]);
}

void PalParkTransfer_SaveTransferHistory(MigratedPokemon *transferData, u32 gbaTrainerId)
{
    int slot = GetTransferSlotByTrainerID(transferData, gbaTrainerId);

    transferData->gbaTrainerIds[slot] = gbaTrainerId;
    transferData->timeStamps[slot] = GF_RTC_DateTimeToSec();
    transferData->rtcOffset = OS_GetOwnerRtcOffset();

    OS_GetMacAddress(transferData->macAddress);
}

void MigratedPokemon_ConvertToPokemon(const MigratedPokemon *transferData, int slot, Pokemon *mon)
{
    GF_ASSERT(slot < CATCHING_SHOW_MONS);
    *mon = transferData->mons[slot];
}

int GetPalParkTransferMonCount(const MigratedPokemon *transferData);

int PalParkTransfer_GetSecondsSinceLastTransfer(const MigratedPokemon *transferData, u32 gbaTrainerId);

BOOL MacAddressMatchesLastPalParkTransfer(const MigratedPokemon *transferData);

BOOL RtcOffsetMatchesLastPalParkTransfer(const MigratedPokemon *transferData);

BOOL IsPalParkTransferMacAddressUnset(const MigratedPokemon *transferData);
