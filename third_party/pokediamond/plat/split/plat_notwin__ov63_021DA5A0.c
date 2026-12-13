/* ov63_021DA5A0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov63_game_opening_dp.h"
#include "gx_layers.h"
#include "inlines.h"

extern u8 ov63_021DBF40[4];
extern u8 ov63_021DBF44[4];
extern u8 ov63_021DBF48[4];
void ov63_021D9EA8(NNSG2dPaletteData *, int, int, int, u8);

void ov63_021DA5A0(UnkStruct_ov77_021D5308 *titleData)
{
    UnkStruct_ov77_021D5308_sub1 *v0 = &titleData->unk_18;

    if (v0->unk_00 != 0) {
        if (v0->unk_03 >= ov63_021DBF40[v0->unk_01]) {
            ov63_021D9EA8(titleData->unk_14, 0, 1, (ov63_021DBF48[v0->unk_01] & 0xF) << 4, 0);
            ov63_021D9EA8(titleData->unk_14, 0, 1, (ov63_021DBF44[v0->unk_01] & 0xF) << 4, 0x20);
            ov63_021D9EA8(titleData->unk_14, 1, 1, (ov63_021DBF44[v0->unk_01] & 0xF) << 4, 0x20);

            v0->unk_03 = 0;
            v0->unk_01++;

            if (v0->unk_01 >= 4) {
                v0->unk_00 = 0;
            }
        } else {
            v0->unk_03++;
        }

        if (v0->unk_01 == 0 && v0->unk_03 >= ov63_021DBF40[0]) {
            GXLayers_EngineAToggleLayers(1, 0);
        }
    }
}
