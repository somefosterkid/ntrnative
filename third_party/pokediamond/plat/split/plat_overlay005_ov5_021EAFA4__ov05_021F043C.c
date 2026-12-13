#include "overlay005/ov5_021EAFA4.h"

#include <nitro.h>
#include <string.h>

#include "camera.h"
#include "heap.h"

void ov5_021EB0E0(UnkStruct_ov5_021EB0E0 *param0, Camera *const camera);

VecFx32 ov5_GetPositionFromTouchCoordinates(u16 touchX, u16 touchY, const UnkStruct_ov5_021EB0E0 *param2);

UnkStruct_ov5_021EB0E0 *ov5_021EB0C8(Camera *const camera)
{
    UnkStruct_ov5_021EB0E0 *v0 = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UnkStruct_ov5_021EB0E0));
    ov5_021EB0E0(v0, camera);

    return v0;
}

void ov5_021EB0E0(UnkStruct_ov5_021EB0E0 *param0, Camera *const camera);

void ov5_021EB184(UnkStruct_ov5_021EB0E0 **param0);
