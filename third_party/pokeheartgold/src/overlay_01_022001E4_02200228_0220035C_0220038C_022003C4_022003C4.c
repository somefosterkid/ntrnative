#include "global.h"

#include "field_system_def.h"
#include "billboard.h"
#include "unk_02023694.h"

struct FieldEffectManager;
typedef struct FieldEffectManager FieldEffectManager;

Billboard *ov01_021F1740(FieldEffectManager *fieldEffMan, u32 id, const VecFx32 *position);

Billboard *ov01_022003C4(FieldEffectManager *fieldEffMan, int sel, VecFx32 *vec);

Billboard *ov01_022003C4(FieldEffectManager *fieldEffMan, int sel, VecFx32 *vec) {
    int models[2] = { 1, 0xC };
    Billboard *r = ov01_021F1740(fieldEffMan, models[sel], vec);
    NNS_G3dMdlSetMdlFogEnableFlagAll(sub_02023F90(r), 0);
    return r;
}
