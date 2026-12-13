/* ov73_021DA8BC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum ov83 source)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "inlines.h"
#include "math_util.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/fx/fx_trig.h"
#include "overlay083/struct_ov83_0223D784.h"
#include "overlay083/struct_ov83_0223D95C.h"
#include "overlay083/struct_ov83_0223ED3C.h"
#include "overlay083/struct_ov83_0223F054.h"

#include "../notwin/ov73_021DA8BC.h"

extern const UnkStruct_ov73_021DA8BC ov73_021DBE7C[];
UnkStruct_ov83_0223F054 *ov73_021DAAD0(UnkStruct_ov83_0223ED3C *);
UnkStruct_ov83_0223F054 *ov73_021DAAF4(UnkStruct_ov83_0223ED3C *);
void ov73_021DAB30(UnkStruct_ov83_0223F054 *);
void ov73_021DAC9C(UnkStruct_ov83_0223F054 *, int, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, fx32, BOOL, int, UnkStruct_ov83_0223D95C *, int, UnkStruct_ov83_0223D784 *, u32, BOOL, u8);

void ov73_021DA8BC(UnkStruct_ov83_0223ED3C *param0, int param1, int param2)
{
    UnkStruct_ov83_0223F054 *v0;
    u16 v1;
    fx32 v2, v3, v4, v5, v6, v7, v8;
    UnkStruct_ov73_021DA8BC v9 = ov73_021DBE7C[param1 * 3 + param2];
    int v10, v11;

    v0 = ov73_021DAAD0(param0);

    if (v0 == NULL) {
        v0 = ov73_021DAAF4(param0);
        if (v0 == NULL) {
            ErrorHandling_AssertFail();
        }
        ov73_021DAB30(v0);
    }

    v1 = MTRNG_Next();
    v10 = v9.unk_10 + (MTRNG_Next() % v9.unk_11);
    v11 = v9.unk_12 + (MTRNG_Next() % v9.unk_13);

    v11 += v10;

    v2 = FX_MulInline(FX_SinIdx(v1), v10 * FX32_ONE);
    v4 = FX_MulInline(FX_CosIdx(v1), v10 * FX32_ONE);
    v3 = FX_MulInline(FX_SinIdx(v1), v11 * FX32_ONE);
    v5 = FX_MulInline(FX_CosIdx(v1), v11 * FX32_ONE);
    v7 = FX_MulInline(FX_SinIdx(v1), v9.unk_0C);
    v8 = FX_MulInline(FX_CosIdx(v1), v9.unk_0C);

    v2 += 128 * FX32_ONE;
    v3 += 128 * FX32_ONE;
    v4 += 96 * FX32_ONE;
    v5 += 96 * FX32_ONE;

    v6 = v9.unk_00 + (MTRNG_Next() % v9.unk_04);
    ov73_021DAC9C(v0, v9.unk_17, v2, v3, v7, v4, v5, v8, FX32_CONST(0.10f), v6, v9.unk_08, v9.unk_18, v9.unk_14, &param0->unk_08[v9.unk_15], v9.unk_16, param0->unk_04, param0->unk_0C, v9.unk_19, v9.unk_1A);
    v0->unk_7C = param0->unk_410;

    param0->unk_410++;
}
