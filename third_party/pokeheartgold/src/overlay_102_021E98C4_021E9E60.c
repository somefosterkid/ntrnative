#include "global.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_app_021eb1e0.h"

#include "bg_window.h"
#include "pokemon_types_def.h"
#include "sys_task.h"
#include "overlay_102_easy_chat_app.h"
#include "sprite.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "overlay_102_easy_chat_sentence_view.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

struct EasyChatApp;

struct EasyChatArgs;

struct EasyChatWordList;

struct SpriteList;

struct TouchHitboxController;


struct EasyChatSentenceView;

struct UnkStruct_ov20_021D3980_t;


struct UnkStruct_ov20_021D4AD4_t;


typedef struct EasyChatWordList EasyChatWordList;

typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);



void ov102_021EBB1C(EasyChatCategoriesContext *ctx);

void ov102_021EBB2C(EasyChatCategoriesContext *ctx);

BOOL ov102_021EBB44(EasyChatCategoriesContext *ctx);

void ov102_021EBB88(EasyChatCategoriesContext *ctx);

BOOL ov102_021EBBC4(EasyChatCategoriesContext *ctx);

void ov102_021EAA3C(EasyChatSentenceView *param0);



void ov102_021EB524(UnkStruct_ov20_021D3980 *param0, BOOL param1);






typedef struct UnkStruct_ov20_021D4AD4_t UnkStruct_ov20_021D4AD4;


void ov102_021E9E60(SysTask *param0, void *param1);

void ov102_021E9E60(SysTask *param0, void *param1) {
    UnkStruct_ov102_021E978C *v0 = param1;
    Ov102App_021E937C *v1 = v0->unk_0;

    switch (v0->unk_14) {
    case 0:
        ov102_021EB67C(v1->unk_1E4);
        ov102_021EBEF4(v1->unk_1EC, 0);
        ov102_021EC290(v1->unk_1F0, 0);
        ov102_021EBEA4(v1->unk_1EC);
        v0->unk_14++;
        break;
    case 1:
        if (ov102_021EBEC8(v1->unk_1EC)) {
            ov102_021EBB1C(v1->unk_1E8);
            ov102_021EBB88(v1->unk_1E8);
            v0->unk_14++;
        }
        break;
    case 2:
        if (ov102_021EBBC4(v1->unk_1E8)) {
            ov102_021EBB2C(v1->unk_1E8);
            v0->unk_14++;
        }
        break;
    case 3:
        if (ov102_021EBB44(v1->unk_1E8)) {
            ov102_021EAA3C(v1->unk_1E0);
            ov102_021EAF5C(v1->unk_1E0, 0);
            ov102_021EB524(&v1->unk_1E4->unk_0, 1);
            ov102_021E94A4(v0);
        }
    }
}
