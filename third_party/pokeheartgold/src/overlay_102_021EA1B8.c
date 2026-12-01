#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "pokemon_types_def.h"
#include "sys_task.h"
#include "overlay_102_easy_chat_app.h"
#include "sprite.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_categories_context.h"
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



typedef struct EasyChatSentenceView EasyChatSentenceView;



typedef struct UnkStruct_ov20_021D4AD4_t UnkStruct_ov20_021D4AD4;


void ov102_021EA1B8(SysTask *param0, void *param1);

struct Sprite *ov102_021EAFEC(const EasyChatSentenceView *param0);
u32 ov102_021EADF0(const EasyChatSentenceView *param0);
struct Sprite *ov102_021EA228(Ov102App_021E937C *param0);
u32 ov102_021EA238(Ov102App_021E937C *param0);

void ov102_021EA1B8(SysTask *param0, void *param1) {
    UnkStruct_ov102_021E978C *v0 = param1;
    Ov102App_021E937C *v1 = v0->unk_0;

    ov102_021EC294(v1->unk_1F0, 0, 1);
    ov102_021E94A4(v0);
}

void ov102_021EA1D4(SysTask *param0, void *param1);

void ov102_021EA1D4(SysTask *param0, void *param1) {
    UnkStruct_ov102_021E978C *v0 = param1;
    Ov102App_021E937C *v1 = v0->unk_0;

    ov102_021EC294(v1->unk_1F0, 1, 1);
    ov102_021E94A4(v0);
}

void ov102_021EA1F0(SysTask *param0, void *param1);

void ov102_021EA1F0(SysTask *param0, void *param1) {
    UnkStruct_ov102_021E978C *v0 = param1;
    Ov102App_021E937C *v1 = v0->unk_0;

    ov102_021EC294(v1->unk_1F0, 0, 0);
    ov102_021E94A4(v0);
}

void ov102_021EA20C(SysTask *param0, void *param1);

void ov102_021EA20C(SysTask *param0, void *param1) {
    UnkStruct_ov102_021E978C *v0 = param1;
    Ov102App_021E937C *v1 = v0->unk_0;

    ov102_021EC294(v1->unk_1F0, 1, 0);
    ov102_021E94A4(v0);
}

struct Sprite *ov102_021EA228(Ov102App_021E937C *param0) {
    return ov102_021EAFEC(param0->unk_1E0);
}

u32 ov102_021EA238(Ov102App_021E937C *param0) {
    return ov102_021EADF0(param0->unk_1E0);
}
