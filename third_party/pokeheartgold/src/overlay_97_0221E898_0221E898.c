#include "global.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "unk_020932E0.h"

s32 ov97_0221E898(PCStorage *arg0, u32 arg1, u32 arg2, UnkStruct_020932E0_Info *arg3);

s32 ov97_0221E898(PCStorage *arg0, u32 arg1, u32 arg2, UnkStruct_020932E0_Info *arg3) {
    BoxPokemon *temp_r0;

    temp_r0 = PCStorage_GetMonByIndexPair(arg0, arg1, arg2);
    if (GetBoxMonData(temp_r0, 0xAC, NULL) != 0) {
        arg3->species = GetBoxMonData(temp_r0, 5, NULL);
        arg3->personality = GetBoxMonData(temp_r0, 0, NULL);
        arg3->isEgg = (s16) GetBoxMonData(temp_r0, 0x4C, NULL);
        arg3->form = (s16) GetBoxMonData(temp_r0, 0x70, NULL);
        arg3->heldItem = 0;
        arg3->unk_0E = 0;
        GetBoxMonData(temp_r0, 0x75, arg3->nickname);
        arg3->shiny = (s16) BoxMonIsShiny(temp_r0);
        arg3->gender = (s16) GetBoxMonData(temp_r0, 0x6F, NULL);
        return 1;
    }
    arg3->species = 0U;
    arg3->personality = 0U;
    arg3->isEgg = 0;
    arg3->form = 0;
    arg3->heldItem = 0;
    arg3->unk_0E = 0;
    arg3->shiny = 0;
    arg3->gender = 0;
    return 0;
}

s32 ov97_0221E91C(PCStorage *arg0, u32 arg1, u32 arg2, UnkStruct_020932E0_Info *arg3);

s32 ov97_0221E91C(PCStorage *arg0, u32 arg1, u32 arg2, UnkStruct_020932E0_Info *arg3) {
    BoxPokemon *temp_r0;

    temp_r0 = PCStorage_GetMonByIndexPair(arg0, arg1, arg2);
    if (GetBoxMonData(temp_r0, 0xAC, NULL) != 0) {
        arg3->species = GetBoxMonData(temp_r0, 5, NULL);
        arg3->personality = 0;
        arg3->isEgg = (s16) GetBoxMonData(temp_r0, 0x4C, NULL);
        arg3->form = (s16) GetBoxMonData(temp_r0, 0x70, NULL);
        arg3->heldItem = 0;
        arg3->unk_0E = 0;
        arg3->shiny = 0;
        arg3->gender = 0;
        return 1;
    }
    arg3->species = 0U;
    arg3->personality = 0;
    arg3->isEgg = 0;
    arg3->form = 0;
    arg3->heldItem = 0;
    arg3->unk_0E = 0;
    arg3->shiny = 0;
    arg3->gender = 0;
    return 0;
}
