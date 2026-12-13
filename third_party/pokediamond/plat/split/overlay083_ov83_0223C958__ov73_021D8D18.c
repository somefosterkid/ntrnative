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
void ov83_0223CF2C(UnkStruct_ov83_0223B784 *param0);
void ov83_0223D068(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C958(UnkStruct_ov83_0223B784 *param0);

void ov83_0223CAA4(UnkStruct_ov83_0223B784 *param0);

int ov83_0223CB5C(UnkStruct_ov83_0223B784 *param0, int *param1);

void ov73_021D875C(UnkStruct_ov83_0223B784 *param0);

int ov73_021D8810(UnkStruct_ov83_0223B784 *param0, int *param1);

void ov73_021D8A84(UnkStruct_ov83_0223B784 *param0, NARC *param1);

void ov73_021D8BDC(UnkStruct_ov83_0223B784 *param0);

void ov73_021D8D18(UnkStruct_ov83_0223B784 *param0)
{
    int v0;

    String_Free(param0->unk_15E0.unk_34);
    String_Free(param0->unk_15E0.unk_30);
    String_Free(param0->unk_15E0.unk_20);
    String_Free(param0->unk_15E0.unk_1C);
    String_Free(param0->unk_15E0.unk_18);
    String_Free(param0->unk_15E0.unk_14);
    String_Free(param0->unk_15E0.unk_10);
    String_Free(param0->unk_15E0.unk_0C);
    String_Free(param0->unk_15E0.unk_24);
    String_Free(param0->unk_15E0.unk_28);
    String_Free(param0->unk_15E0.unk_2C);

    for (v0 = 0; v0 < 5; v0++) {
        String_Free(param0->unk_15E0.unk_38[v0]);
    }

    for (v0 = 0; v0 < 10; v0++) {
        String_Free(param0->unk_15E0.unk_4C[v0]);
    }

    String_Free(param0->unk_15E0.unk_08);
    StringTemplate_Free(param0->unk_15E0.unk_04);
    MessageLoader_Free(param0->unk_15E0.unk_00);
}
