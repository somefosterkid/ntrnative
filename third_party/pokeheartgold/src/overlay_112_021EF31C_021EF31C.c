#include "global.h"

#include "party.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save_arrays.h"
#include "string_util.h"
#include "unk_020932E0.h"
#include "overlay_112_pokewalker_app.h"

s32 ov112_021EF1F0(PCStorage *, u32, u32, UnkStruct_020932E0_Info *);

void ov112_021EF31C(Ov112PokewalkerLink *arg0, Ov112PokewalkerApp *arg1) {
    UnkStruct_020932E0_Info sp0;
    BoxPokemon *temp_r0_3;
    Pokemon *temp_r0_2;
    SaveData *temp_r0;
    u32 temp_r6;

    if (arg0->unk_14 == 0) {
        temp_r6 = arg0->sel.unk_0;
        temp_r0 = arg1->saveData;
        if (temp_r6 == 0x12) {
            temp_r0_2 = Party_GetMonByIndex(SaveArray_Party_Get(temp_r0), arg0->sel.unk_4);
            arg0->unk_18 = (s16)GetMonData(temp_r0_2, 5, NULL);
            arg0->form = (s8)GetMonData(temp_r0_2, 0x70, NULL);
            GetMonData(temp_r0_2, 0x75, arg0->nickname);
            arg0->shiny = MonIsShiny(temp_r0_2);
            arg0->gender = (s8)GetMonData(temp_r0_2, 0x6F, NULL);
            arg1->unk_1E42C = temp_r0_2;
            arg1->unk_1E430 = NULL;
            return;
        }
        temp_r0_3 = PCStorage_GetMonByIndexPair(SaveArray_PCStorage_Get(temp_r0), temp_r6, (u32) arg0->sel.unk_4);
        if (GetBoxMonData(temp_r0_3, 0xAC, NULL) != 0) {
            arg1->unk_1E430 = temp_r0_3;
            arg1->unk_1E42C = NULL;
        }
        ov112_021EF1F0(SaveArray_PCStorage_Get(arg1->saveData), arg0->sel.unk_0, arg0->sel.unk_4, &sp0);
        arg0->unk_18 = (s16)sp0.species;
        arg0->form = (s8)sp0.form;
        CopyU16StringArrayN(arg0->nickname, sp0.nickname, 0xBU);
        arg0->shiny = (u8)sp0.shiny;
        arg0->gender = (s8)sp0.gender;
    }
}
