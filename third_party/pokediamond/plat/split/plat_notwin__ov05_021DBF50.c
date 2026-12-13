/* ov05_021DBF50: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard_vram_transfer.h"
#include "inlines.h"
#include "nitro/std/string.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor.h"
#include "system.h"

#include "../notwin/ov05_021DBF50.h"

extern const char ov05_021FD2BC[];

int ov05_021DBF50(UnkStruct_ov05_021DBEF4 *param0, NNSG3dResTex *param1, const char *param2, int param3)
{
    int i;
    char path[0x28];

    if (param0 == NULL) {
        return -1;
    }

    for (i = 0; i < 11; i++) {
        if (param0->entries[i].unk_0C == NULL) {
            break;
        }
    }

    if (i == 11 || param1 == NULL) {
        return -1;
    }

    param0->entries[i].unk_00 = GetTextureDataBufferFromResourceName(param1, param2);

    if (param0->entries[i].unk_00 == 0) {
        return -1;
    }

    param0->entries[i].unk_04 = CalcTextureDataSizeFromResourceName(param1, param2);
    STD_TSPrintf(path, ov05_021FD2BC, param3);
    param0->entries[i].unk_10 = ReadFileToHeap(4, path);
    param0->entries[i].unk_0C = OpenFileCached(param0->entries[i].unk_10, 4);
    param0->entries[i].unk_08 = NNS_G3dGetTex(param0->entries[i].unk_0C);
    return i;
}
