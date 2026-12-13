/* ov51_02254840: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "field/field_system.h"
#include "font.h"
#include "gx_layers.h"
#include "inlines.h"
#include "sprite.h"
#include "sys_task_manager.h"

#include "../notwin/overlay_51.h"

void ov51_02254B54(BgConfig *param0);
void ov51_022548F0(UnkStruct_ov51_02254840 *param0);
void ov51_02254C80(UnkStruct_ov51_02254840 *param0);
void ov51_02254D50(UnkStruct_ov51_02254840 *param0);
void ov51_02254944(BgConfig *param0, u8 *param1);
void ov51_0225571C(UnkStruct_ov51_02254840 *param0);
void ov51_02255690(UnkStruct_ov51_02254840 *param0);
void ov51_02255030(UnkStruct_ov51_02254840 *param0);
void ov51_022552FC(UnkStruct_ov51_02254840 *param0);
void ov51_02254F30(UnkStruct_ov51_02254840 *param0);
void sub_0201FDEC(SpriteList *param0);

void ov51_02254840(SysTask *param0, void *param1)
{
    UnkStruct_ov51_02254840 *v0 = param1;
    BgConfig *v1 = v0->unk_14;

    if (v0->unk_0C->unk_80 == NULL) {
        return;
    }

    switch (v0->unk_00) {
    case 0:
        ov51_02254B54(v1);
        ov51_022548F0(v0);
        v0->unk_00++;
        break;
    case 1:
        ov51_02254C80(v0);
        ov51_02254D50(v0);
        Font_UseImmediateGlyphAccess(1, 4);
        ov51_02254944(v0->unk_14, v0->unk_1C8);
        GXLayers_EngineBToggleLayers(0x10, 1);
        GXLayers_EngineBToggleLayers(1, 1);
        GXLayers_EngineBToggleLayers(2, 1);
        GXLayers_EngineBToggleLayers(4, 1);
        GXLayers_EngineBToggleLayers(8, 1);
        ov51_0225571C(v0);
        v0->unk_00++;
        break;
    case 2:
        ov51_02255690(v0);
        ov51_02255030(v0);
        ov51_022552FC(v0);
        ov51_02254F30(v0);
        sub_0201FDEC(v0->unk_28);
        break;
    case 3:
        break;
    }
}
