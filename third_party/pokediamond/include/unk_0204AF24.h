#ifndef POKEDIAMOND_UNK_0204AF24_H
#define POKEDIAMOND_UNK_0204AF24_H

#include "nitro/types.h"

#include "task.h"

BOOL sub_0204AF24(struct FieldTask *taskManager);
void FieldTransition_FinishMap(struct FieldTask *taskManager);
BOOL sub_0204AF6C(struct FieldTask *taskManager);
void CallTask_RestoreOverworld(struct FieldTask *taskManager);
BOOL Task_ProcessFade(struct FieldTask *taskManager);
void CallTask_FadeToBlack(struct FieldTask *taskManager);
void CallTask_FadeFromBlack(struct FieldTask *taskManager);
BOOL sub_0204B050(struct FieldTask *taskManager);
void FieldTransition_FadeOutAndFinishMap(struct FieldTask *taskManager);
BOOL sub_0204B0A0(struct FieldTask *taskManager);
void FieldTransition_StartMapAndFadeIn(struct FieldTask *taskManager);

#endif // POKEDIAMOND_UNK_0204AF24_H
