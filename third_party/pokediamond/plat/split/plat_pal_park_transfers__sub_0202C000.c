#include "pal_park_transfers.h"

#include <nitro.h>
#include <string.h>

#include "pokemon.h"
#include "rtc.h"

int MigratedPokemon_SaveSize(void);

void PalParkTransfer_Init(MigratedPokemon *transferData);

void ClearPalParkTransferPokemonData(MigratedPokemon *transferData);

int GetTransferSlotByTrainerID(MigratedPokemon *transferData, u32 param1);

void BoxMonToTransferData(MigratedPokemon *transfer, BoxPokemon *boxMon, int slot);

void PalParkTransfer_SaveTransferHistory(MigratedPokemon *transferData, u32 gbaTrainerId);

void MigratedPokemon_ConvertToPokemon(const MigratedPokemon *transferData, int slot, Pokemon *mon);

int GetPalParkTransferMonCount(const MigratedPokemon *transferData)
{
    int i, count;

    for (count = 0, i = 0; i < CATCHING_SHOW_MONS; i++) {
        if (Pokemon_GetValue((Pokemon *)&transferData->mons[i], 0xab, NULL)) {
            count++;
        }
    }

    return count;
}

int PalParkTransfer_GetSecondsSinceLastTransfer(const MigratedPokemon *transferData, u32 gbaTrainerId);

BOOL MacAddressMatchesLastPalParkTransfer(const MigratedPokemon *transferData);

BOOL RtcOffsetMatchesLastPalParkTransfer(const MigratedPokemon *transferData);

BOOL IsPalParkTransferMacAddressUnset(const MigratedPokemon *transferData);
