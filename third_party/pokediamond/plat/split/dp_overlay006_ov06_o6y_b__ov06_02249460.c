#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "notwin/ov06_0224B0D4.h"
#include "notwin/ov06_02249388.h"

void ov06_02249460(UnkStruct_ov06_02249460 *param0)
{
    ov05_021E51EC(param0->fieldEffMan, 17, FALSE, &param0->renderObj[0], &param0->model[0], &param0->modelData[0]);
    ov05_021E51EC(param0->fieldEffMan, 18, FALSE, &param0->renderObj[1], &param0->model[1], &param0->modelData[1]);
    ov05_021E51EC(param0->fieldEffMan, 19, FALSE, &param0->renderObj[2], &param0->model[2], &param0->modelData[2]);
}
