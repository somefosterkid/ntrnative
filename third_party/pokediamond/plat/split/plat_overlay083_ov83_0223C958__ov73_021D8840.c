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

int ov83_0223CB8C(UnkStruct_ov83_0223B784 *param0, int *param1)
{
    ov83_0223DC1C(&param0->unk_3C0, &param0->unk_2C);
    return param0->unk_0C + 1;
}

void ov83_0223CBA4(UnkStruct_ov83_0223B784 *param0)
{
    G3_ResetG3X();

    NNS_G3dGePushMtx();

    {
        NNS_G3dGeFlushBuffer();
        NNS_G2dSetupSoftwareSpriteCamera();

        if (param0->unk_320) {
            SoftwareSpriteManager_DrawVisible(param0->unk_320);
        }
    }

    NNS_G3dGePopMtx(1);
    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);

    if (param0->unk_31C) {
        if (param0->unk_2C.unk_00) {
            SpriteList_Update(param0->unk_2C.unk_00);
        }
    }
}

void ov83_0223CBFC(UnkStruct_ov83_0223B784 *param0)
{
    RenderOam_Transfer();

    if (param0->unk_20) {
        Bg_RunScheduledUpdates(param0->unk_20);
    }
}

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

void ov83_0223CF2C(UnkStruct_ov83_0223B784 *param0);

void ov83_0223D068(UnkStruct_ov83_0223B784 *param0);
