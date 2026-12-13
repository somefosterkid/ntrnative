#include "overlay083/ov83_0223C958.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"

#include "overlay083/ov83_0223D6A8.h"
#include "overlay083/struct_ov83_0223B784.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "software_sprite.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "unk_0202419C.h"

void ov83_0223CC30(BgConfig **param0, enum HeapID heapID);
void ov83_0223CCCC(BgConfig **param0);
void ov83_0223CCF8(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CD1C(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CD28(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CD54(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CD64(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CDC0(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CDD0(UnkStruct_ov83_0223B784 *param0, NARC *param1);
void ov83_0223CE7C(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CE9C(UnkStruct_ov83_0223B784 *param0);
void ov83_0223CF20(UnkStruct_ov83_0223B784 *param0);
void ov73_021D8BDC(UnkStruct_ov83_0223B784 *param0);
void ov83_0223D068(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C958(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CAA4(UnkStruct_ov83_0223B784 *param0);

int ov83_0223CB5C(UnkStruct_ov83_0223B784 *param0, int *param1);

int ov83_0223CB8C(UnkStruct_ov83_0223B784 *param0, int *param1);

void ov83_0223CBA4(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CBFC(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CC10(void);

void ov83_0223CC30(BgConfig **param0, enum HeapID heapID);

void ov83_0223CCCC(BgConfig **param0);

void ov83_0223CCF8(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD1C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD28(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD54(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CD64(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CDC0(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CDD0(UnkStruct_ov83_0223B784 *param0, NARC *param1);

void ov83_0223CE7C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CE9C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CF20(UnkStruct_ov83_0223B784 *param0);

void ov73_021D8BDC(UnkStruct_ov83_0223B784 *param0)
{
    int v0;

    param0->unk_15E0.unk_00 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x19D, param0->heapID);
    param0->unk_15E0.unk_04 = StringTemplate_New(4, 64, param0->heapID);
    param0->unk_15E0.unk_08 = String_Init(64, param0->heapID);
    param0->unk_15E0.unk_0C = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 0);
    param0->unk_15E0.unk_10 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 1);
    param0->unk_15E0.unk_14 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 2);
    param0->unk_15E0.unk_18 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 20);
    param0->unk_15E0.unk_1C = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 21);
    param0->unk_15E0.unk_20 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 22);
    param0->unk_15E0.unk_24 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 23);
    param0->unk_15E0.unk_28 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 24);
    param0->unk_15E0.unk_2C = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 25);
    param0->unk_15E0.unk_30 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 8);
    param0->unk_15E0.unk_34 = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 9);

    for (v0 = 0; v0 < 5; v0++) {
        param0->unk_15E0.unk_38[v0] = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 3 + v0);
    }

    for (v0 = 0; v0 < 10; v0++) {
        param0->unk_15E0.unk_4C[v0] = MessageLoader_GetNewString(param0->unk_15E0.unk_00, 10 + v0);
    }
}


void ov83_0223D068(UnkStruct_ov83_0223B784 *param0);
