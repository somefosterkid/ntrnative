#include <nitro.h>
#include <nnsys.h>

#include "overlay005/field_effect_manager.h"
#include "notwin/ov06_0224A2AC.h"

extern const u32 ov06_02251ABC[3];

void ov06_0224A2AC(UnkStruct_ov06_0224A2AC *param0)
{
    int i;

    for (i = 0; i < 3; i++) {
        ov05_021E51EC(param0->fieldEffMan, ov06_02251ABC[i], 0, &param0->renderObjs[i], &param0->unk_100[i], &param0->unk_10C[i]);
    }
}
