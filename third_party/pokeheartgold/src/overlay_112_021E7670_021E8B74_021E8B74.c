#include "global.h"

#include "constants/heap.h"

#include "struct_defs/personal_narc_structs.h"

#include "gf_rtc.h"
#include "math_util.h"
#include "pokemon.h"

#include "overlay_112_pokewalker_app.h"

extern const Ov112CardEntry ov112_021F4138[];

void ov112_021E8B74(Ov112ProfileMon *arg0, u16 *arg1, u8 *arg2, s32 arg3, u8 *arg4);

void ov112_021E8B74(Ov112ProfileMon *arg0, u16 *arg1, u8 *arg2, s32 arg3, u8 *arg4) {
    s32 i;
    const Ov112CardEntry *entry;
    const Ov112CardMon *mon;
    BASE_STATS *personal;
    s32 idx;
    s32 j;

    entry = &ov112_021F4138[arg3];
    SetLCRNGSeed(GF_RTC_TimeToSec());
    for (i = 0; i < 3; i++) {
        idx = i * 2 + (LCRandom() % 2);
        mon = &entry->mons[idx];
        arg4[i] = idx;
        personal = AllocAndLoadMonPersonal_HandleAlternateForm(mon->species, mon->form, HEAP_ID_154);
        arg0[i].species = mon->species;
        arg0[i].unk_02 = mon->unk_04;
        for (j = 0; j < 4; j++) {
            arg0[i].moves[j] = mon->moves[j];
        }
        arg0[i].unk_0C = mon->level;
        arg0[i].form = mon->form;
        arg0[i].gender = mon->gender;
        arg0[i].unk_0D_7 = 0;
        arg0[i].unk_0E_0 = (u8)GetPersonalAttr(personal, 0x1C);
        arg1[i] = mon->unk_10;
        arg2[i] = mon->unk_12;
        FreeMonPersonal(personal);
    }
}
