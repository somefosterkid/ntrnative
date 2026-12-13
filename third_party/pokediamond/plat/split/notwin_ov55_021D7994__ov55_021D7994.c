/* ov55_021D7994: no Platinum/HGSS twin; hand-decompiled (k2e) */
#include "pch/global_pch.h"
#include <nitro.h>

#include "message.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021D7994(UnkStruct_ov55_021D868C *param0)
{
    int i;

    param0->strTemplate = StringTemplate_Default(52);
    param0->msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, 26, 593, 52);

    for (i = 0; i < 32; i++) {
        param0->friendNames[i] = String_Init(16, 52);
    }

    param0->unk_D4 = String_Init(16, 52);
    param0->unk_D8 = String_Init(26, 52);
    param0->unk_BC = String_Init(180, 52);

    for (i = 0; i < 4; i++) {
        param0->unk_C4[i] = String_Init(180, 52);
    }

    param0->strBuf = String_Init(180, 52);
    param0->unk_C0 = String_Init(40, 52);
    param0->state = 0;
}

void ov55_021D7A38(UnkStruct_ov55_021D868C *param0)
{
    int i;

    MessageLoader_Free(param0->msgLoader);
    StringTemplate_Free(param0->strTemplate);

    for (i = 0; i < 32; i++) {
        String_Free(param0->friendNames[i]);
    }

    String_Free(param0->strBuf);
    String_Free(param0->unk_BC);
    String_Free(param0->unk_C0);

    for (i = 0; i < 4; i++) {
        String_Free(param0->unk_C4[i]);
    }

    String_Free(param0->unk_D4);
    String_Free(param0->unk_D8);
}
