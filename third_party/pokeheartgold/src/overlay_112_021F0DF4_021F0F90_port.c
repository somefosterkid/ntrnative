#include "global.h"

#include "error_handling.h"
#include "gf_rtc.h"
#include "player_data.h"
#include "pokewalker.h"
#include "overlay_112_sprite_app.h"

// ov112_021F0F90 (asm-only on DS): PC form only. Builds the sorted record list of the sprite app from the save's records.
#if defined(SDK_PORT) || defined(NONMATCHING)
typedef struct Ov112RecSortEntry {
    Ov112Record *rec;
    s32 idx;
} Ov112RecSortEntry;

s32 ov112_021F0F70(u32 **arg0, u32 **arg1);
void ov112_021F0F90(Ov112SpriteApp *work);

void ov112_021F0F90(Ov112SpriteApp *work) {
    Ov112RecSortEntry list[24] = { { 0 } };
    u32 minTime;
    Ov112Record *e;
    PlayerProfile *profile;
    s32 i;
    u8 n;
    s32 prevT;
    s32 prevS;
    s32 k;
    s32 t;
    s32 count;
    s32 s;

    minTime = 0xFFFFFFFF;
    if (work == NULL) {
        GF_AssertFail();
    }
    if (work->args->saveData == NULL) {
        GF_AssertFail();
    }
    Save_Pokewalker_Get(work->args->saveData);
    profile = Save_PlayerData_GetProfile(work->args->saveData);
    work->playerGender = PlayerProfile_GetTrainerGender(profile);
    work->playerName = PlayerProfile_GetNamePtr(profile);
    for (i = 0; i < 0x18; i++) {
        e = &work->args->records[i];
        if ((e->unk_8 == 7 || e->unk_8 == 8) && (e->speciesA > 0x1ED || e->speciesB > 0x1ED)) {
            continue;
        }
        switch (e->kind) {
        case 0xC:
            e->kind = 0xB;
            break;
        case 0xE:
            e->kind = 0xD;
            break;
        case 0x1C:
            e->kind = 0xC;
            break;
        case 0x1D:
            e->kind = 0xE;
            break;
        }

        t = e->kind;
        if (t >= 0x1C) {
            t = 0;
        } else if (t >= 1 && t <= 0xA) {
            work->unk_143++;
        } else if (t == 0xC) {
            work->bits144.flag9 = 1;
        } else if (t == 0xE) {
            work->bits144.flag8 = 1;
        } else if (t == 0xB) {
            if (work->unk_13F == 0) {
                work->unk_141++;
                if (work->unk_141 >= 4) {
                    work->unk_13F = i;
                }
            }
        } else if (t == 0xD) {
            if (work->unk_140 == 0) {
                work->unk_142++;
                if (work->unk_142 >= 4) {
                    work->unk_140 = i;
                }
            }
        }
        if (t != 0) {
            if (e->kind == 0) {
                GF_AssertFail();
            }
            if (minTime > e->timestamp) {
                minTime = e->timestamp;
            }
            list[work->count].rec = e;
            list[work->count].idx = i;
            work->count++;
        }
    }

    n = work->count;
    for (i = 0; i < n; i++) {
        if (list[i].rec->kind == 0x19) {
            if (list[i].rec->timestamp > minTime) {
                if (minTime == 0) {
                    GF_AssertFail();
                }
                list[i].rec->timestamp = minTime - 1;
            }
            break;
        }
    }

    MATH_QSort(list, work->count, sizeof(Ov112RecSortEntry), (MATHCompareFunc)ov112_021F0F70, NULL);
    n = work->count;
    if (n < 2) {
        list[n - 1].rec->page = 0;
        list[work->count - 1].rec->timestamp = (u32)GF_RTC_DateTimeToSec();
    } else {
        e = list[n - 2].rec;
        list[n - 1].rec->page = e->page;
        if (e->kind == 0x1B) {
            list[work->count - 1].rec->timestamp = e->timestamp + 0xE10;
        } else {
            list[work->count - 1].rec->timestamp = e->timestamp + 5;
        }
    }
    prevT = 0;
    prevS = 0;
    for (k = 0; k < work->count; k++) {
        e = list[k].rec;
        s = e->unk_78;
        t = e->kind;
        if (t == 0x1B && prevT == 0x1B && s < 0x12C && prevS < 0x12C) {
            e->kind = 0;
        }
        prevT = t;
        prevS = s;
    }

    count = 0;
    for (k = 0; k < work->count; k++) {
        e = list[k].rec;
        if (e->kind != 0) {
            work->records[count] = e;
            count++;
        }
    }

    work->count = count;
}
#endif
