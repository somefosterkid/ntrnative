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

DpEndCreditsFlowerScene *ov84_021D8C54(DpEndCreditsApp *app, BgConfig *bgConfig)
{
    int i;
    DpEndCreditsFlowerScene *scene = Heap_Alloc(75, sizeof(DpEndCreditsFlowerScene));

    if (scene != NULL) {
        scene->app = app;
        scene->bgConfig = bgConfig;
        scene->unk_DF4 = 0;
        scene->unk_DF8 = 0;
        scene->unk_DFE = 0;
        scene->unk_DFC = LCRNG_Next();
        scene->unk_170 = ov84_021D8444(app);
        scene->unk_16C = ov84_021D8450(app);
        scene->task = SysTask_Start(ov84_021D9278, scene, 0);
        scene->unk_0C = 0;
        scene->unk_08 = 0;

        for (i = 0; i < 6; i++) {
            scene->unk_60[i] = 0;
            scene->unk_48[i] = 0;
            scene->unk_150[i] = 0;
        }
    }

    return scene;
}

DpEndCreditsPetalScene *ov84_021D9C1C(DpEndCreditsApp *app, BgConfig *bgConfig);
