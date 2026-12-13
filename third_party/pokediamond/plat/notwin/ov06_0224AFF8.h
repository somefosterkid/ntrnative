/* D/P directional field effect animation context (ov06_0224AF74..ov06_0224AFF8, 0x24 bytes; Platinum's ov5_021F2974 layout) */
#ifndef DP_NOTWIN_OV06_0224AFF8_H
#define DP_NOTWIN_OV06_0224AFF8_H

#include <nitro.h>

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"

#include "map_object.h"
#include "notwin/ov06_0224B0D4.h"

typedef struct DPDirectionalAnimContext {
    BOOL inactive;
    int direction;
    int counter;
    int unk_0C;
    int unk_10;
    FieldEffectManager *fieldEffMan;
    FieldSystem *fieldSystem;
    DPFieldEffectModelResources *resources;
    MapObject *mapObj;
} DPDirectionalAnimContext;

#endif /* DP_NOTWIN_OV06_0224AFF8_H */
