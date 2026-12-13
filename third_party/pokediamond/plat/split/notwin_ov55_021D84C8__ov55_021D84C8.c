/* ov55_021D84C8: no Platinum/HGSS twin; hand-decompiled (k2c) */
#include <nitro.h>

#include "heap.h"
#include "screen_fade.h"
#include "string_gf.h"
#include "trainer_info.h"

#include "../notwin/ov55_021D868C.h"

/* string_template.h pulls pokemon.h (species.h ALIGN_4 fails under these flags) */
void StringTemplate_SetPlayerName(struct StringTemplate *template, u32 idx, const TrainerInfo *playerInfo);

void ov55_021D93F8(UnkStruct_ov55_021D868C *param0, u64 friendKey);
void ov55_021DA0A4(UnkStruct_ov55_021D868C *param0, int param1);

int ov55_021D84C8(UnkStruct_ov55_021D868C *param0, int param1)
{
    if (IsScreenFadeDone()) {
        BOOL success;
        u64 friendKey = String_AtoI(param0->unk_D8, &success);

        if (success) {
            TrainerInfo *trainerInfo = TrainerInfo_New(52);

            TrainerInfo_SetName(trainerInfo, String_GetData(param0->unk_D4));
            StringTemplate_SetPlayerName(param0->strTemplate, 0, trainerInfo);
            ov55_021D93F8(param0, friendKey);
            ov55_021DA0A4(param0, 25);
            Heap_Free(trainerInfo);
            param0->state = 13;
        } else {
            param0->state = 15;
        }
    }

    return param1;
}
