#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "camera.h"
#include "easy3d.h"

extern const MtxFx33 ov63_021DBD4C;
extern const VecFx32 ov63_021DBAFC;

void ov63_021D9980(UnkStruct_ov77_021D37C0 *param0);
void ov63_021D9EA8(NNSG2dPaletteData *param0, int param1, int param2, int param3, u8 param4);

void ov63_021D9980(UnkStruct_ov77_021D37C0 *param0)
{
    u8 v0;
    MtxFx33 v1 = ov63_021DBD4C;
    VecFx32 v2 = ov63_021DBAFC;
    VecFx32 v3 = { 0, 0, 0 };

    G3_ResetG3X();
    Camera_PushLookAtToNNSGlb();

    for (v0 = 0; v0 < 6; v0++) {
        Easy3D_DrawRenderObj(&param0->unk_3C.unk_0C[v0].unk_00, &v3, &v1, &v2);
    }

    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
}

void ov63_021D9EA8(NNSG2dPaletteData *param0, int param1, int param2, int param3, u8 param4);
