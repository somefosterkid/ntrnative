#include "../notwin/ov84_end_credits.h"

#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "sys_task.h"

int ov84_021D8444(DpEndCreditsApp *app);
void *ov84_021D8450(DpEndCreditsApp *app);
Sprite *ov84_021D82AC(DpEndCreditsApp *app);
void ov84_021D9278(SysTask *task, void *data);
void ov84_021DA388(DpEndCreditsPetalScene *scene);

DpEndCreditsFlowerScene *ov84_021D8C54(DpEndCreditsApp *app, BgConfig *bgConfig);

DpEndCreditsPetalScene *ov84_021D9C1C(DpEndCreditsApp *app, BgConfig *bgConfig)
{
    DpEndCreditsPetalScene *scene = Heap_Alloc(75, sizeof(DpEndCreditsPetalScene));

    if (scene != NULL) {
        scene->app = app;
        scene->bgConfig = bgConfig;
        scene->unk_EC = 0;
        scene->unk_F0 = 0;
        scene->sprite = ov84_021D82AC(app);
        scene->unk_14 = 0;
        scene->unk_18 = 0;
        scene->unk_54 = 0;
        scene->unk_08 = 0;
        scene->unk_0C = 0;
        scene->unk_60 = 0;
        scene->unk_64 = 0;
        scene->plttBuffer = Graphics_GetPlttData(127, 65, &scene->pltt, 75);

        if (scene->plttBuffer != NULL) {
            DC_FlushRange(scene->pltt->pRawData, 0x180);
        }

        ov84_021DA388(scene);
    }

    return scene;
}
