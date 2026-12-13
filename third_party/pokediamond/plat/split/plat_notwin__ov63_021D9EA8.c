#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "camera.h"
#include "easy3d.h"

extern const MtxFx33 ov63_021DBD4C;
extern const VecFx32 ov63_021DBAFC;

void ov63_021D9980(UnkStruct_ov77_021D37C0 *param0);
void ov63_021D9EA8(NNSG2dPaletteData *param0, int param1, int param2, int param3, u8 param4);

void ov63_021D9980(UnkStruct_ov77_021D37C0 *param0);

void ov63_021D9EA8(NNSG2dPaletteData *param0, int param1, int param2, int param3, u8 param4)
{
    u16 *v0;

    DC_FlushRange(param0->pRawData, param2 * 32);
    v0 = param0->pRawData;

    if (param1 == 0) {
        GX_LoadBGPltt(v0 + param3, param4, param2 * 32);
    } else {
        GXS_LoadBGPltt(v0 + param3, param4, param2 * 32);
    }
}
