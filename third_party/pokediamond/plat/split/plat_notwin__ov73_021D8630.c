/* ov73_021D8630: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum ov83 source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/graphics.h"
#include "gx_layers.h"
#include "inlines.h"
#include "software_sprite.h"
#include "system.h"

#include "../notwin/ov73_021D7AAC.h"

void ov73_021D8B4C(void);
void ov73_021D88E4(BgConfig **, s32);
void ov73_021D8A18(UnkStruct_ov73_021D7AAC_1 *);
void ov73_021D89AC(UnkStruct_ov73_021D7AAC_1 *);
void ov73_021D89DC(UnkStruct_ov73_021D7AAC_1 *);
void ov73_021D8A84(UnkStruct_ov73_021D7AAC_1 *);
void ov73_021D8BDC(UnkStruct_ov73_021D7AAC_1 *);
void ov73_021D9A68(void *, BgConfig *, s32);
void ov73_021DA254(void *, BgConfig *, s32);
void ov73_021D9EA8(void *, SoftwareSpriteManager *, s32);
void ov73_021D9DCC(void *, void *, void *, s32, int, int);
void ov73_021DA118(void *, void *, void *, s32);
void ov73_021DA84C(void *, void *, void *, s32);
void ov73_021DADA0(void *, void *, s32);
void ov73_021DAFA8(void *, void *, void *, s32);

void ov73_021D8630(UnkStruct_ov73_021D7AAC_1 *param0)
{
    ov73_021D8B4C();
    ov73_021D88E4(&param0->unk_20, param0->unk_00);
    ov73_021D8A18(param0);
    ov73_021D89AC(param0);
    ov73_021D89DC(param0);
    ov73_021D8A84(param0);
    ov73_021D9A68(param0->unk_54C, param0->unk_20, param0->unk_00);
    ov73_021DA254(param0->unk_63C, param0->unk_20, param0->unk_00);
    ov73_021D9EA8(param0->unk_5A4, param0->unk_2BC, param0->unk_00);
    ov73_021D9DCC(param0->unk_580, param0->unk_2C, param0->unk_168, param0->unk_00, 0, 0);
    ov73_021D9DCC(param0->unk_598, param0->unk_2C, param0->unk_168, param0->unk_00, 0, 2);
    ov73_021D9DCC(param0->unk_58C, param0->unk_2C, param0->unk_168, param0->unk_00, 5, 0);
    ov73_021DA118(param0->unk_61C, param0->unk_2C, param0->unk_168, param0->unk_00);
    ov73_021DA84C(param0->unk_670, param0->unk_2C, param0->unk_168, param0->unk_00);
    ov73_021DADA0(param0->unk_A84, param0->unk_2C, param0->unk_00);
    ov73_021DAFA8(param0->unk_B04, param0->unk_2C, param0->unk_168, param0->unk_00);
    ov73_021D8BDC(param0);
    gSystem.whichScreenIs3D = DS_SCREEN_SUB;
    GXLayers_SwapDisplay();
}
