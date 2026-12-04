#include "global.h"

#include "constants/heap.h"

#include "filesystem_files_def.h"
#include "msgdata.h"
#include "pm_version.h"
#include "pokemon.h"
#include "scrcmd_9.h"
#include "unk_0204A3F4.h"
#include "overlay_80_02236450.h"
#include "overlay_80_battle_tower.h"

typedef enum HeapID HeapID;



extern const u16 ov80_0223C048[];

void ov80_02229EF4(FrontierPokemonBase *param_1, s32 param_2, NarcId param_3);

u32 ov80_02236734(BattleTower *battleTower, FrontierPokemon *dto, u16 setID, u32 otID, u32 givenPersonality, u8 ivs, u8 partyIndex, int giveReservedItem, u32 heapID);

u32 ov80_02236734(BattleTower *battleTower, FrontierPokemon *dto, u16 setID, u32 otID, u32 givenPersonality, u8 ivs, u8 partyIndex, int giveReservedItem, u32 heapID) {
    FrontierPokemonBase monData;
    u32 friendship;
    u32 personality;
    u32 value;
    int i;
    int evs;
    int count;
    int ability;

    MI_CpuFill8(dto, 0, sizeof(FrontierPokemon));
    ov80_02229EF4(&monData, setID, (NarcId)(ov80_02236AF0(battleTower->challengeMode)));

    dto->species = monData.species;
    dto->form = monData.form;
    if (giveReservedItem != 0) {
        dto->item = ov80_0223C048[partyIndex];
    } else {
        dto->item = monData.item;
    }

    friendship = 0xff;
    for (i = 0; i < 4; i++) {
        dto->moves[i] = monData.moves[i];
        if (monData.moves[i] == 0xda) {
            friendship = 0;
        }
    }

    dto->otID = otID;

    if (givenPersonality == 0) {
        do {
            u32 lo = FrontierFieldSystem_0204B510(battleTower);
            u32 hi = FrontierFieldSystem_0204B510(battleTower);
            personality = lo | (hi << 16);
        } while (monData.nature != GetNatureFromPersonality(personality) || CalcShininessByOtIdAndPersonality(otID, personality) == 1);
        dto->personality = personality;
    } else {
        personality = givenPersonality;
        dto->personality = personality;
    }

    dto->hpIV = ivs;
    dto->atkIV = ivs;
    dto->defIV = ivs;
    dto->speedIV = ivs;
    dto->spAtkIV = ivs;
    dto->spDefIV = ivs;

    count = 0;
    for (i = 0; i < 6; i++) {
        value = MaskOfFlagNo(i);
        if (value & monData.evFlags) {
            count++;
        }
    }
    evs = 0x1fe / count;
    if (evs > 0xff) {
        evs = 0xff;
    }
    for (i = 0; i < 6; i++) {
        value = MaskOfFlagNo(i);
        if (value & monData.evFlags) {
            dto->evList[i] = evs;
        }
    }

    dto->combinedPPUps = 0;
    dto->language = gGameLanguage;

    ability = GetMonBaseStat(dto->species, 0x19);
    if (ability != 0) {
        if (dto->personality & 1) {
            dto->ability = ability;
        } else {
            dto->ability = GetMonBaseStat(dto->species, 0x18);
        }
    } else {
        dto->ability = GetMonBaseStat(dto->species, 0x18);
    }

    dto->friendship = friendship;
    GetSpeciesNameIntoArray(dto->species, (HeapID)(heapID), dto->nickname);
    return personality;
}
