#include "global.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_easy_chat_categories_context.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task_api.h"

#include "overlay_102_app_021eb1e0.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov102_021EB570(Ov102App_021EB1E0 *param_1, s8 param_2, s8 param_3);
#else
void ov102_021EB570(Ov102App_021EB1E0 *param_1, u8 param_2, s32 param_3);
#endif

// Task data of ov102_021EB5B8 (Heap_Alloc 0x1C): the unused tail keeps the DS size.
typedef struct Ov102App_021EB5B8Task {
    Ov102App_021EB1E0 *unk_0;
    s32 unk_4;
    u16 unk_8;
    u16 unk_A;
    u16 unk_C;
    u8 unk_E[0xE];
} Ov102App_021EB5B8Task;

void ov102_021EB5B8(SysTask *arg0, void *arg1);

u32 *ov102_021E8F68(EasyChatApp *);
struct EasyChatApp;
struct EasyChatWordList;

EasyChatCategoriesContext *ov102_021EB694(Ov102App_021E937C *arg0, EasyChatApp *arg1, struct EasyChatWordList *arg2);

void ov102_021EB5B8(SysTask *task, void *arg1) {
    Ov102App_021EB5B8Task *ptr = arg1;
    s32 v0;

    v0 = ptr->unk_4;
    switch (v0) {
    case 0:
        ov102_021EB570(ptr->unk_0, (u8)ptr->unk_A, 1);
        ov102_021EB570(ptr->unk_0, (u8)(1 ^ ptr->unk_A), 0);
        ScheduleBgTilemapBufferTransfer(ptr->unk_0->unk_10, 3U);
        ptr->unk_C = (u16)(ptr->unk_C + 1);
        ptr->unk_4 = (s32)(ptr->unk_4 + 1);
        return;
    case 1:
        ptr->unk_8 = (u16)(ptr->unk_8 + 1);
        if ((u32)ptr->unk_8 >= 4U) {
            ptr->unk_0->unk_64 = NULL;
            Heap_Free(ptr);
            SysTask_Destroy(task);
        }
        return;
    }
}


void ov102_021EB624(Ov102App_021EB1E0 *arg0);

void ov102_021EB624(Ov102App_021EB1E0 *arg0) {
    s16 v0;
    Ov102App_021EB5B8Task *data;

    v0 = ov102_021E8F7C(arg0->unk_0.unk_04);
    data = Heap_Alloc(HEAP_ID_35, sizeof(Ov102App_021EB5B8Task));
    data->unk_0 = arg0;
    data->unk_4 = 0;
    data->unk_8 = 0;
    data->unk_A = v0;
    arg0->unk_64 = SysTask_CreateOnMainQueue(ov102_021EB5B8, data, 1U);
}

s32 ov102_021EB654(Ov102App_021EB1E0 *arg0);

s32 ov102_021EB654(Ov102App_021EB1E0 *arg0) {
    if (arg0->unk_64 == NULL) {
        return 1;
    }
    return 0;
}

void ov102_021EB664(Ov102App_021EB1E0 *arg0) {
    ov102_021EB3B4(arg0, 1);
    ov102_021EB2EC(arg0, 0, 0);
}

void ov102_021EB67C(Ov102App_021EB1E0 *arg0) {
    ov102_021EB3B4(arg0, 0);
    ov102_021EB2EC(arg0, 1, 0);
}

EasyChatCategoriesContext *ov102_021EB694(Ov102App_021E937C *arg0, EasyChatApp *arg1, struct EasyChatWordList *arg2) {
    EasyChatCategoriesContext *v0;

    v0 = Heap_Alloc(HEAP_ID_35, sizeof(EasyChatCategoriesContext));
    v0->unk_00 = arg0;
    v0->easyChatApp = arg1;
    v0->unk_08 = arg2;
    v0->bgConfig = ov102_021EA268(arg0);
    v0->unk_10 = 0;
    v0->unk_18 = 0;
    v0->cursorSprite = NULL;
    v0->unk_60 = ov102_021E8F68(v0->easyChatApp);
    return v0;
}
