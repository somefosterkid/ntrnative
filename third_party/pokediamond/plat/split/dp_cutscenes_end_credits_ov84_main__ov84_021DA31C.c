#include "../notwin/ov84_end_credits.h"
#include "../notwin/ov84_021D821C.h"

#include "bg_window.h"
#include "sys_task_manager.h"

void ov84_021D81D4(void *arg0);
void ov84_021D821C(UnkStruct_ov84_021D821C *arg0);
void sub_0201FFC8(void *arg0);
void ov84_021DA5D8(void *arg0);
void ov84_021DA3D8(SysTask *task, void *param);

void ov84_021DA31C(DpEndCreditsPetalScene *scene)
{
    if (scene->unk_60 != NULL) {
        ov84_021DA5D8(scene->unk_60);
    }

    if (scene->unk_64 != NULL) {
        ov84_021DA5D8(scene->unk_64);
    }

    if (scene->unk_14 != NULL) {
        sub_0201FFC8(scene->unk_14);
    }

    if (scene->unk_18 != NULL) {
        sub_0201FFC8(scene->unk_18);
    }

    if (scene->unk_54 != NULL) {
        ov84_021D821C(scene->unk_54);
    }

    if (scene->unk_08 != NULL) {
        ov84_021D81D4(scene->unk_08);
    }

    if (scene->unk_0C != NULL) {
        ov84_021D81D4(scene->unk_0C);
    }

    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_MAIN_2);
    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_MAIN_3);
    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_SUB_2);
    Bg_FreeTilemapBuffer(scene->bgConfig, BG_LAYER_SUB_3);
}

void ov84_021DA3A0(DpEndCreditsPetalScene *scene);
