#include "overlay005/field_motion_blur.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "overlay005/motion_blur.h"

#include "gx_layers.h"
#include "heap.h"

FieldMotionBlur *FieldMotionBlur_Start(int coeffA, int coeffB);

void FieldMotionBlur_Stop(FieldMotionBlur **fieldMotionBlur)
{
    MotionBlur_Delete(&(*fieldMotionBlur)->motionBlur, GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetBankForBG(GX_VRAM_BG_128_C);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 1);
    Heap_FreeExplicit(HEAP_ID_FIELD1, *fieldMotionBlur);
}
