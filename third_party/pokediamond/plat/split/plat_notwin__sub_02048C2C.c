/* FieldMapChange_RemoveTerrainCollisionManager: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_02048B90.h"


void FieldMapChange_RemoveTerrainCollisionManager(UnkStruct_sub_02048C2C *arg0) {
    if (arg0->unk_58 == 0) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_58 = 0;
    arg0->unk_18 = 5;
    if (((u32) (*arg0->unk_70 << 0xC) >> 0x1C) != 0) {
        TerrainAttributes_Free(arg0);
    }
    arg0->unk_70 = NULL;
}
