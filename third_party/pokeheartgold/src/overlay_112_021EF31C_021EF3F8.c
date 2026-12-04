#include "global.h"

#include "overlay_112_pokewalker_app.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save_arrays.h"
#include "string_util.h"

struct BoxPokemon;

struct CAPSULE;

struct Mail;

struct MailMessage;

struct PC_Box;

struct Party;

struct PartyPokemon;

struct PokemonStorageSystem;

struct SEAL;

struct SaveData;

typedef struct CAPSULE {
    SEAL seals[8];
} CAPSULE;

s32 ov112_021EF1F0(PCStorage *storage, u32 boxno, u32 slotno, UnkStruct_020932E0_Info *arg3);

void ov112_021EF3F8(s32 box, s32 slot, void *arg) {
    Ov112PokewalkerApp *work = arg;
    Ov112SubScreenCard data;
    UnkStruct_020932E0_Info res;
    Ov112PokewalkerLink *sub = &work->link;
    u8 i;
    if ((box != (-1)) && (slot != (-1))) {
        data.unk9 = 2;
        if (box == 0x12) {
            Pokemon *mon = Party_GetMonByIndex(SaveArray_Party_Get(work->saveData), slot);
            int bits;
            data.personality = GetMonData(mon, 0, 0L);
            data.species = GetMonData(mon, 5, 0L);
            data.form = GetMonData(mon, 0x70, 0L);
            GetMonData(mon, 0x75, data.nickname);
            data.shiny = MonIsShiny(mon);
            data.gender = GetMonData(mon, 0x6F, 0L);
            bits = GetMonData(mon, 0xB, 0L);
            for (i = 0; i < 6; i++) {
                if ((bits >> i) & 1) {
                    data.markings[i] = 1;
                } else {
                    data.markings[i] = 0;
                }
            }

            data.item = GetMonData(mon, 6, 0L);
            data.level = GetMonData(mon, 0xA1, 0L);
            ov112_021F04DC(sub->subScreen, &data);
            return;
        }
        ov112_021EF1F0(SaveArray_PCStorage_Get(work->saveData), box, slot, &res);
        data.personality = res.personality;
        data.species = res.species;
        data.form = res.form;
        CopyU16StringArrayN(data.nickname, res.nickname, 11);
        data.shiny = res.shiny;
        data.gender = res.gender;
        {
            int bits = res.markings;
            for (i = 0; i < 6; i++) {
                if ((bits >> i) & 1) {
                    data.markings[i] = 1;
                } else {
                    data.markings[i] = 0;
                }
            }
        }
        data.item = res.heldItem;
        data.level = res.level;
        ov112_021F04DC(sub->subScreen, &data);
    } else {
        data.unk9 = 0;
        ov112_021F04DC(sub->subScreen, &data);
    }
}
