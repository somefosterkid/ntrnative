/* ov05_021E5260: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/fnd/allocator.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/binres/res_struct_accessor_anm.h"
#include "nnsys/g3d/kernel.h"
#include "nnsys/g3d/mem.h"

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"


void ov05_021E5260(FieldEffectManager *fieldEffMan, Easy3DAnim *anim, const Easy3DModel *model, NNSFndAllocator *allocator, u32 memberIndex, BOOL allocAtEnd) {
    anim->data = FieldEffectManager_AllocAndReadNARCWholeMember(fieldEffMan, memberIndex, allocAtEnd);
    anim->anim = NNS_G3dGetAnmByIdx(anim->data, 0);
    anim->animObj = NNS_G3dAllocAnmObj(allocator, anim->anim, model->model);
    NNS_G3dAnmObjInit(anim->animObj, anim->anim, model->model, model->texture);
}
