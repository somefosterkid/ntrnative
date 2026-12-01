#include "global.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "sys_task_api.h"
#include "system.h"
#include "unk_02009D48.h"
#include "unk_0200B150.h"
#include "sprite.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_easy_chat_app.h"

void *ov102_021E8F68(void *);

s32 ov102_021E9198(void *);

SysTask *ov102_021E93D4(s32 *, void *, s32);

void ov102_021E93DC(SysTask *task, void *data);

extern s32 ov102_021E93E0;


void ov102_021E91BC(void *);

Ov102App_021E937C *ov102_021E909C(struct EasyChatApp *arg0, struct EasyChatWordList *arg1) {
    s32 v1;
    Ov102App_021E937C *v0;

    v0 = Heap_Alloc(HEAP_ID_35, sizeof(Ov102App_021E937C));
    Main_SetVBlankIntrCB(NULL, NULL);
    HBlankInterruptDisable();
    v0->unk_18 = arg0;
    v0->unk_1C = arg1;
    v0->unk_1F8 = ov102_021E8F68(arg0);
    ov102_021E9198(v0);
    NNS_G2dInitOamManagerModule();
    OamManager_Create(1, 0x7F, 0, 0x20, 0, 0x7F, 0, 0x20, HEAP_ID_35);
    v0->unk_24 = G2dRenderer_Init(0x80, &v0->unk_28, HEAP_ID_35);
    v0->unk_20 = BgConfig_Alloc(HEAP_ID_35);
    v0->unk_0 = SysTask_CreateOnMainQueue(ov102_021E93DC, v0, 2U);
    v0->unk_4 = ov102_021E93D4(&ov102_021E93E0, v0, 1);
    v1 = 0;
    do {
        v0->unk_8[v1] = NULL;
        v1++;
    } while (v1 < 4);
    FontID_Alloc(FONT_UNK_4, HEAP_ID_35);
    return v0;
}

void ov102_021E9144(Ov102App_021E937C *ptr) {
    SysTask *task;
    s32 v0;

    if (ptr != NULL) {
        Main_SetVBlankIntrCB(NULL, NULL);
        FontID_Release(FONT_UNK_4);
        v0 = 0;
        do {
            task = ptr->unk_8[v0];
            if (task != NULL) {
                SysTask_Destroy(task);
            }
            v0++;
        } while (v0 < 4);
        SysTask_Destroy(ptr->unk_0);
        SysTask_Destroy(ptr->unk_4);
        OamManager_Free();
        SpriteList_Delete(ptr->unk_24);
        ov102_021E91BC(ptr);
        Heap_Free(ptr->unk_20);
        Heap_Free(ptr);
    }
}
