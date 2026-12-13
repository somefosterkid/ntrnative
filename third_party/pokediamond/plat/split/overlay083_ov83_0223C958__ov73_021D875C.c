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

void ov73_021D875C(UnkStruct_ov83_0223B784 *param0)
{
    ov83_0223E760(&param0->unk_6A0);
    ov83_0223DF10(&param0->unk_5B0);
    ov83_0223E438(&param0->unk_608);
    ov83_0223CE7C(param0);
    ov83_0223E2C8(&param0->unk_5E4);
    ov83_0223E2C8(&param0->unk_5F0);
    ov83_0223E2C8(&param0->unk_5FC);
    ov83_0223E63C(&param0->unk_680);
    ov83_0223ED78(&param0->unk_6D8);
    ov83_0223F348(&param0->unk_AEC);
    ov83_0223F510(&param0->unk_B6C);

    ov83_0223CCCC(&(param0->unk_20));
    ov83_0223CD1C(param0);
    ov83_0223CDC0(param0);
    ov83_0223CD54(param0);
    ov83_0223CF20(param0);

    ov83_0223D068(param0);
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();
}

int ov73_021D8810(UnkStruct_ov83_0223B784 *param0, int *param1)
{
    ov83_0223DB4C(&param0->unk_3C0, &param0->unk_1494.unk_6C, &param0->unk_2C, param0->unk_1CC, param0->heapID);
    return param0->unk_0C + 1;
}

void ov73_021D8A84(UnkStruct_ov83_0223B784 *param0, NARC *param1);

void ov73_021D8BDC(UnkStruct_ov83_0223B784 *param0);

void ov73_021D8D18(UnkStruct_ov83_0223B784 *param0);
