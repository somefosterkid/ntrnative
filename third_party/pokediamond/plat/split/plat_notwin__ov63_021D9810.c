#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"
#include "notwin/ov84_end_credits.h"

#include "camera.h"
#include "easy3d.h"
#include "heap.h"
#include "narc.h"

void NARC_Delete(NARC *narc);

extern const u32 ov63_021DBB90[6];
extern const VecFx32 ov63_021DBAE4;
extern const CameraAngle ov63_021DBB80;
extern const VecFx32 ov63_021DBB08;

void ov63_021D9810(UnkStruct_ov77_021D37C0 *param0);

void ov63_021D9810(UnkStruct_ov77_021D37C0 *param0)
{
    u8 v0;
    NARC *v1;
    BOOL v2;
    NNSG3dResMdlSet *v3;
    NNSG3dResMdl *v4;

    param0->unk_3C.unk_00 = NARC_AllocAndReadWholeMemberByIndexPair(128, 70, 76);
    param0->unk_3C.unk_04 = NNS_G3dGetTex((NNSG3dResFileHeader *)param0->unk_3C.unk_00);

    {
        BOOL v5;

        v5 = Easy3D_UploadTextureToVRam(param0->unk_3C.unk_04);
        GF_ASSERT(v5);
    }

    {
        u8 *v6;
        u32 v7;

        GF_ASSERT(param0->unk_3C.unk_04->texInfo.ofsTex != 0);

        v6 = (u8 *)param0->unk_3C.unk_04 + param0->unk_3C.unk_04->texInfo.ofsTex;
        v7 = (u32)(v6 - (u8 *)param0->unk_3C.unk_00);

        Heap_Realloc(param0->unk_3C.unk_00, v7);
    }

    v1 = NARC_ctor(128, 76);

    for (v0 = 0; v0 < 6; v0++) {
        param0->unk_3C.unk_0C[v0].unk_54 = NARC_AllocAndReadWholeMember(v1, ov63_021DBB90[v0], 76);

        v2 = Easy3D_BindTextureToResource(param0->unk_3C.unk_0C[v0].unk_54, param0->unk_3C.unk_04);
        GF_ASSERT(v2);

        v3 = NNS_G3dGetMdlSet(param0->unk_3C.unk_0C[v0].unk_54);
        GF_ASSERT(v3->dict.numEntry == 1);

        v3 = NNS_G3dGetMdlSet(param0->unk_3C.unk_0C[v0].unk_54);
        v4 = DP_G3D_FIRST_MDL(v3);
        GF_ASSERT(v4);

        NNS_G3dRenderObjInit(&param0->unk_3C.unk_0C[v0].unk_00, v4);
        NNS_G3dMdlUseGlbDiff(v4);
        NNS_G3dMdlUseGlbAmb(v4);
        NNS_G3dMdlUseGlbSpec(v4);
        NNS_G3dMdlUseGlbEmi(v4);
        NNS_G3dMdlUseGlbLightEnableFlag(v4);
    }

    NARC_Delete(v1);

    param0->unk_3C.camera = Camera_Alloc(76);

    {
        VecFx32 v8 = ov63_021DBAE4;

        Camera_InitWithTarget(&v8, 0x29AEC1, &ov63_021DBB80, 0x5C1, 0, 0, param0->unk_3C.camera);
        Camera_SetFOV(0x981, param0->unk_3C.camera);

        {
            VecFx32 v9 = ov63_021DBB08;

            Camera_Move(&v9, param0->unk_3C.camera);
        }

        Camera_SetAsActive(param0->unk_3C.camera);
    }

    param0->unk_04 = 1;
}
