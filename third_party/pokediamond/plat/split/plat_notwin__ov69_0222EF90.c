/* ov69_0222EF90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/hall_of_fame_dp.h"
#include "nitro/fx/fx.h"
#include "nitro/fx/fx_const.h"
#include "nitro/gx/g3.h"
#include "nitro/gx/g3b.h"
#include "sys_task.h"
#include "sys_task_manager.h"

extern BOOL ov69_0222F940;
extern struct { unsigned char unk_00[4]; u32 Unk_ov86_0223D564; } ov69_0222F960;
extern const fx32 gSineTable[];

void ov69_0222EF90(SysTask *task, void *data) {
    if (ov69_0222F940) {
        UnkStruct_ov86_0223CAE4 *v0 = data;
        int v3;
        fx32 v1, v2;

        v0->unk_808 += v0->unk_80C;

        if (v0->unk_80C > 0) {
            if (v0->unk_808 >= 696320) {
                v0->unk_80C *= -1;
            }
        } else {
            if (v0->unk_808 <= 40960) {
                v0->unk_80C *= -1;
            }
        }

        v3 = v0->unk_808 >> FX32_SHIFT;
        v1 = v0->unk_818 + FX_MulInline(gSineTable[v3 + 90], 10240);
        v2 = FX_MulInline(gSineTable[v3], 10240) - FX16_ONE;
        v0->unk_826.x = v1 - 576;
        v0->unk_826.y = v2;
        v0->unk_826.z = 0;
        v0->unk_82C.x = v1 + 576;
        v0->unk_82C.y = v2;
        v0->unk_82C.z = 0;

        G3B_PolygonAttr(v0->info, GX_LIGHTMASK_NONE, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, v0->unk_814, 16, 0);
        G3B_Begin(v0->info, GX_BEGIN_QUADS);

        G3B_Color(v0->info, v0->color);
        G3B_Vtx(v0->info, v0->unk_81A.x, v0->unk_81A.y, v0->unk_81A.z);
        G3B_Vtx(v0->info, v0->unk_820.x, v0->unk_820.y, v0->unk_820.z);
        G3B_Vtx(v0->info, v0->unk_82C.x, v0->unk_82C.y, v0->unk_82C.z);
        G3B_Vtx(v0->info, v0->unk_826.x, v0->unk_826.y, v0->unk_826.z);

        G3B_End(v0->info);
    } else {
        ov69_0222F960.Unk_ov86_0223D564--;
        SysTask_Done(task);
    }
}
