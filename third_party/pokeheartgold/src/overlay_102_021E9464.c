#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "pokepic.h"
#include "sys_task.h"
#include "heap.h"
#include "sys_task_api.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "gf_gfx_planes.h"
#include "overlay_102_easy_chat_app.h"
#include "sprite.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "message_printer.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_easy_chat_sentence_view.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"


struct EasyChatApp;
struct EasyChatWordList;
struct EasyChatCategoriesContext;
struct EasyChatSentenceView;

BOOL ov102_021E9464(Ov102App_021E937C *param0);
BOOL ov102_021E947C(Ov102App_021E937C *param0, int param1);

void ov102_021E91C4(Ov102App_021E937C *view);
void ov102_021E95E0(UnkStruct_ov102_021E978C *arg0, NARC *arg1);
void ov102_021E978C(UnkStruct_ov102_021E978C *param_1);
struct Ov102App_021EB1E0 *ov102_021EB1A4(Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2);
void ov102_021EB1F8(struct Ov102App_021EB1E0 *, NARC *);
struct EasyChatCategoriesContext *ov102_021EB694(Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2);
void ov102_021EB6E0(struct EasyChatCategoriesContext *, NARC *);
void ov102_021E94CC(SysTask *param0, UnkStruct_ov102_021E978C *param1);

BOOL ov102_021E9464(Ov102App_021E937C *param0) {
    for (int i = 0; i < 4; i++) {
        if (param0->unk_8[i] != 0L) {
            return 0;
        }
    }

    return 1;
}

BOOL ov102_021E947C(Ov102App_021E937C *param0, int param1) {
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param0->unk_8[v0] != 0L) {
            UnkStruct_ov102_021E978C *v1 = SysTask_GetData(param0->unk_8[v0]);

            if (v1->unk_C == param1) {
                return 0;
            }
        }
    }

    return 1;
}

void ov102_021E94A4(UnkStruct_ov102_021E978C *ptr) {
    SysTask_Destroy(ptr->unk_0->unk_8[ptr->unk_10]);
    ptr->unk_0->unk_8[ptr->unk_10] = NULL;
    Heap_Free(ptr);
}

void ov102_021E94CC(SysTask *param0, UnkStruct_ov102_021E978C *param1) {
    NARC *narc;

    GfGfx_DisableEngineAPlanes();
    GfGfx_DisableEngineBPlanes();
    *(s32 *)REG_DISPCNT_ADDR &= 0xFFFFE0FF;
    *(s32 *)REG_DB_DISPCNT_ADDR &= 0xFFFFE0FF;
    *(s32 *)REG_DISPCNT_ADDR = 0x100010 | (*(s32 *)REG_DISPCNT_ADDR & 0xFFCFFFEF);
    *(s32 *)REG_DB_DISPCNT_ADDR = 0x10 | (*(s32 *)REG_DB_DISPCNT_ADDR & 0xFFCFFFEF);
    narc = NARC_New(NARC_a_0_7_6, HEAP_ID_35);
    ov102_021E978C(param1);
    ov102_021E95E0(param1, narc);
    ov102_021E91C4(param1->unk_0);
    param1->unk_0->unk_1E0 = ov102_021EA314(param1->unk_0, param1->unk_4, param1->unk_8);
    ov102_021EA41C(param1->unk_0->unk_1E0, narc);
    param1->unk_0->unk_1E4 = ov102_021EB1A4(param1->unk_0, param1->unk_4, param1->unk_8);
    ov102_021EB1F8(param1->unk_0->unk_1E4, narc);
    param1->unk_0->unk_1E8 = ov102_021EB694(param1->unk_0, param1->unk_4, param1->unk_8);
    ov102_021EB6E0(param1->unk_0->unk_1E8, narc);
    param1->unk_0->unk_1EC = ov102_021EBC34(param1->unk_0, param1->unk_4, param1->unk_8);
    ov102_021EBD00(param1->unk_0->unk_1EC);
    param1->unk_0->unk_1F0 = ov102_021EC20C(param1->unk_0, param1->unk_4, param1->unk_8);
    ov102_021EC248(param1->unk_0->unk_1F0, narc);
    GfGfx_EngineATogglePlanes(0x10U, 1U);
    GfGfx_EngineBTogglePlanes(0x10U, 1U);
    GX_DispOn();
    NARC_Delete(narc);
    ov102_021E94A4(param1);
}
