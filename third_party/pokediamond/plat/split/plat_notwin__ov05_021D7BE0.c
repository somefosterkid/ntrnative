/* ov05_021D7BE0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "camera.h"
#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "inlines.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/gx/g3.h"
#include "nnsys/g3d/glbstate.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/land_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/struct_ov5_021D1A94_decl.h"
#include "pokeradar.h"
#include "unk_0202419C.h"

extern GXBufferMode gG3dDepthBufferingMode;
void ov05_021D7FD0(UnkStruct_ov5_021D1A94 *param0);
void ov05_021E4BA0(FieldEffectManager *fieldEffMan);

void ov05_021D7BE0(FieldSystem *fieldSystem)
{
    MtxFx44 v0, v1;

    G3_ResetG3X();
    Camera_ComputeViewMatrix();
    PokeRadar_ClearIfAllOutOfView(fieldSystem);
    LandDataManager_RenderLoadedMaps(fieldSystem->landDataMan, fieldSystem->areaModelAttrs);
    MapPropManager_Render2(fieldSystem->mapPropManager, fieldSystem->areaDataManager);

    {
        const MtxFx44 *v2;

        v2 = NNS_G3dGlbGetProjectionMtx();
        v0 = *v2;
        v1 = v0;
        v1._32 += FX_MulInline(v1._22, 4 * FX32_ONE);

        NNS_G3dGlbSetProjectionMtx(&v1);
        NNS_G3dGlbFlush();
    }

    ov05_021E4BA0(fieldSystem->fieldEffMan);
    BillboardLists_Draw();

    {
        NNS_G3dGlbSetProjectionMtx(&v0);
        NNS_G3dGlbFlush();
    }

    ov05_021D7FD0(fieldSystem->unk_04->unk_04); /* unk_04: FieldSystem_sub2_t */
    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, gG3dDepthBufferingMode);
}
