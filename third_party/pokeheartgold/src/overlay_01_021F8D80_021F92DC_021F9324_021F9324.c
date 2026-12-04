#include "global.h"
#include "map_object.h"


extern const ObjectEventGfxRenderDetailsEntry ov01_02206D00[];

const ObjectEventGfxRenderDetailsEntry *ov01_021F9324(u32 spriteId) {
    ObjectEventGraphicsInfo *temp_r0;
    temp_r0 = ObjectEvent_GetGraphicsInfo(spriteId);
    if (temp_r0 == 0L) {
        return 0L;
    }
    return &ov01_02206D00[temp_r0->unk4_0];
}
