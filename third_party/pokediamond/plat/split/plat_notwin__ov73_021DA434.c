/* ov73_021DA434: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "error_handling.h"
#include "gx_layers.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#include "../notwin/ov73_021DA434.h"

void ov73_021DA408(SysTask *task, void *data);
void GF_AssertFail(void);
void GF_AssertFail(void);

void ov73_021DA434(UnkStruct_ov73_021DA434 *arg0, s32 arg1)
{
    if (arg0->unk_2C != NULL) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_2C = SysTask_Start(ov73_021DA408, arg0, 0x400);
    arg0->unk_30 = 0;
    Window_FillTilemap(arg0->unk_08, 0);
    Text_AddPrinterWithParamsAndColor(arg0->unk_08, 1, arg0->unk_1C->unk_38[arg1], 0, 0, 0, 0x1020F, NULL);
    Window_CopyToVRAM(arg0->unk_08);
    GXLayers_EngineAToggleLayers(2, 1);
    GXLayers_EngineAToggleLayers(4, 1);
}
