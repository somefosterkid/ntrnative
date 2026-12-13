/* ov05_021E3D70/ov05_021E3DA0: no Platinum/HGSS twin (D/P field BG affine helper, caller ov05_021EB448); hand C, k4o */
#include <nitro.h>

#include "bg_window.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct UnkStruct_ov05_021E3DA0 {
    BgConfig *bgConfig;
    MtxFx22 mtx;
    u32 bgLayer;
    fx32 centerX;
    fx32 centerY;
    fx32 value;
} UnkStruct_ov05_021E3DA0;

void Bg_SetTextDimAndAffineParams(BgConfig *bgConfig, u8 bgId, u32 op, fx32 value, MtxFx22 *mtx, fx32 centerX, fx32 centerY);
void ov05_021E3D70(SysTask *task, void *data);
void ov05_021E3DA0(UnkStruct_ov05_021E3DA0 *affine, BgConfig *bgConfig, u32 bgLayer, fx32 scaleX, fx32 scaleY, u16 angle, fx32 centerX, fx32 centerY, fx32 value);

void ov05_021E3D70(SysTask *task, void *data)
{
    UnkStruct_ov05_021E3DA0 *affine = data;

    Bg_SetTextDimAndAffineParams(affine->bgConfig, affine->bgLayer, 0, affine->value, &affine->mtx, affine->centerX, affine->centerY);
    SysTask_Done(task);
}

void ov05_021E3DA0(UnkStruct_ov05_021E3DA0 *affine, BgConfig *bgConfig, u32 bgLayer, fx32 scaleX, fx32 scaleY, u16 angle, fx32 centerX, fx32 centerY, fx32 value)
{
    MTX_Identity22(&affine->mtx);
    MTX_Rot22(&affine->mtx, FX_SinIdx(angle), FX_CosIdx(angle));
    MTX_ScaleApply22(&affine->mtx, &affine->mtx, FX_Div(FX32_ONE, scaleX), FX_Div(FX32_ONE, scaleY));

    affine->bgConfig = bgConfig;
    affine->bgLayer = bgLayer;
    affine->centerX = centerX;
    affine->centerY = centerY;
    affine->value = value;

    SysTask_ExecuteAfterVBlank(ov05_021E3D70, affine, 1024);
}
