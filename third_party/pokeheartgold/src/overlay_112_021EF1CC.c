#include "global.h"

#include "unk_0200B150.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "unk_020932E0.h"

void ov112_021EF1CC(void *unused0);

s32 ov112_021EF1F0(PCStorage *arg0, u32 arg1, u32 arg2, UnkStruct_020932E0_Info *arg3);

s32 ov112_021EF298(PCStorage *arg0, u32 arg1, u32 arg2, UnkStruct_020932E0_Info *arg3);

void ov112_021EF1CC(void *unused0) {
    NNS_G2dInitOamManagerModule();
    OamManager_Create(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, HEAP_ID_154);
}

s32 ov112_021EF1F0(PCStorage *storage, u32 boxno, u32 slotno, UnkStruct_020932E0_Info *arg3) {
    BoxPokemon *boxMon;

    boxMon = PCStorage_GetMonByIndexPair(storage, boxno, slotno);
    if (GetBoxMonData(boxMon, 0xAC, NULL) != 0) {
        arg3->species = GetBoxMonData(boxMon, 5, NULL);
        arg3->personality = GetBoxMonData(boxMon, 0, NULL);
        arg3->isEgg = (s16)GetBoxMonData(boxMon, 0x4C, NULL);
        arg3->form = (s16)GetBoxMonData(boxMon, 0x70, NULL);
        arg3->heldItem = (s16)GetBoxMonData(boxMon, 6, NULL);
        arg3->unk_0E = 0;
        GetBoxMonData(boxMon, 0x75, arg3->nickname);
        arg3->shiny = (s16)BoxMonIsShiny(boxMon);
        arg3->gender = (s16)GetBoxMonData(boxMon, 0x6F, NULL);
        arg3->level = (s16)GetBoxMonData(boxMon, 0xA1, NULL);
        arg3->markings = (s16)GetBoxMonData(boxMon, 0xB, NULL);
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

s32 ov112_021EF298(PCStorage *storage, u32 boxno, u32 slotno, UnkStruct_020932E0_Info *arg3) {
    BoxPokemon *boxMon;

    boxMon = PCStorage_GetMonByIndexPair(storage, boxno, slotno);
    if (GetBoxMonData(boxMon, 0xAC, NULL) != 0) {
        arg3->species = GetBoxMonData(boxMon, 5, NULL);
        arg3->personality = 0;
        arg3->isEgg = (s16)GetBoxMonData(boxMon, 0x4C, NULL);
        arg3->form = (s16)GetBoxMonData(boxMon, 0x70, NULL);
        arg3->heldItem = 0;
        arg3->unk_0E = 0;
        arg3->shiny = 0;
        arg3->gender = 0;
        arg3->level = 0;
        arg3->markings = 0;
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
    arg3->level = 0;
    arg3->markings = 0;
    return 0;
}
