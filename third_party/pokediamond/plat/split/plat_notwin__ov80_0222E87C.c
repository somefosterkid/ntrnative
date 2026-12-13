/* GTSApplication_CountBoxPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "pc_boxes.h"

#include "../notwin/ov80_0222E868.h"

void GTSApplication_CountBoxPokemon(UnkStruct_ov80_0222E87C *arg0) {
    u16 temp_r1;

    temp_r1 = arg0->unk_100A;
    if (temp_r1 != 0) {
        arg0->unk_1008 = (u16) (arg0->unk_1008 + PCBoxes_CountMonsInBox(arg0->unk_00->unk_0C, temp_r1 - 1));
        arg0->unk_100A = (u16) (arg0->unk_100A + 1);
        if (arg0->unk_100A == 0x13) {
            arg0->unk_100A = 0U;
        }
    }
}
