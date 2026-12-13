/* ov73_021DA1D8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay083/ov83_0223D4CC.h"
#include "overlay083/struct_ov83_0223E5C0.h"
#include "sprite.h"

void ov73_021DA1D8(UnkStruct_ov83_0223E5C0 *param0, BOOL param1)
{
    int v0;
    int v1;

    for (v0 = 0; v0 < param0->unk_18; v0++) {
        v1 = param0->unk_14->unk_130[v0];

        if (ov83_0223D570(param0->unk_1C) != v1) {
            Sprite_SetDrawFlag(param0->unk_04[v0], param1);
        }
    }
}
