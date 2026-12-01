#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "heap.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "sprite.h"
#include "sys_task.h"
#include "overlay_102_easy_chat_app.h"
#include "mail_misc.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

u32 *ov102_021E8F68(const EasyChatApp *);


struct EasyChatApp;
struct EasyChatWordList;


struct EasyChatApp;
struct EasyChatArgs;
struct EasyChatWordList;
struct TouchHitboxController;
typedef struct EasyChatWordList EasyChatWordList;
typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);

UnkStruct_ov20_021D4210 *ov102_021EBC34(Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2) {
    UnkStruct_ov20_021D4210 *v0;

    v0 = Heap_Alloc(HEAP_ID_35, sizeof(UnkStruct_ov20_021D4210));
    v0->unk_00 = arg0;
    v0->unk_04 = arg1;
    v0->unk_08 = arg2;
    v0->unk_0C = ov102_021EA268(arg0);
    v0->unk_3C = String_New(0x20U, HEAP_ID_35);
    AddWindowParameterized(v0->unk_0C, &v0->unk_10, 2U, 4U, 0U, 0x1AU, 0x20U, 0xCU, 1U);
    AddWindowParameterized(v0->unk_0C, &v0->unk_20, 2U, 0U, 0U, 0xCU, 4U, 0xCU, 1U);
    v0->unk_30 = NULL;
    v0->unk_34 = NULL;
    v0->unk_38 = NULL;
    v0->unk_94 = ov102_021E8F68(v0->unk_04);
    return v0;
}

void ov102_021EBCBC(UnkStruct_ov20_021D4210 *param0) {
    if (param0->unk_30) {
        Sprite_Delete(param0->unk_30);
    }

    if (param0->unk_34) {
        Sprite_Delete(param0->unk_34);
    }

    if (param0->unk_38) {
        Sprite_Delete(param0->unk_38);
    }

    if (param0->unk_3C) {
        String_Delete(param0->unk_3C);
    }

    RemoveWindow(&(param0->unk_20));
    RemoveWindow(&(param0->unk_10));
    Heap_Free(param0);
}
