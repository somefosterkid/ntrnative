/* ov06_02249CC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hv1), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay005/field_effect_manager.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/kernel.h"

typedef struct UnkStruct_ov06_02249D88_sub {
    NNSG3dRenderObj unk_00;
} UnkStruct_ov06_02249D88_sub;
typedef struct UnkStruct_ov06_02249D88 {
    FieldEffectManager *unk_00;
    UnkStruct_ov06_02249D88_sub unk_04[10];
    UnkStruct_ov06_02249D88_sub unk_34C[10];
    NNSG3dResMdl *unk_694[10];
    NNSG3dResMdl *unk_6BC[10];
    void *unk_6E4[10];
    void *unk_70C[10];
} UnkStruct_ov06_02249D88;

extern const u32 ov06_022519C4[10];
extern const u32 ov06_022519EC[10];
void ov05_021E51EC(FieldEffectManager *fieldEffMan, u32 memberIndex, BOOL allocAtEnd, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model, void **modelData);

void ov06_02249CC8(UnkStruct_ov06_02249D88 *arg0)
{
    int i;

    for (i = 0; i < 10; i++) {
        ov05_021E51EC(arg0->unk_00, ov06_022519EC[i], 0, &arg0->unk_04[i].unk_00, &arg0->unk_694[i], &arg0->unk_6E4[i]);
        ov05_021E51EC(arg0->unk_00, ov06_022519C4[i], 0, &arg0->unk_34C[i].unk_00, &arg0->unk_6BC[i], &arg0->unk_70C[i]);
    }
}
