#include "global.h"
#include "overlay_102_app_021e937c.h"
#include "sprite_resources_header.h"
#include "bg_window.h"
#include "pokemon_types_def.h"
#include "sys_task.h"
#include "overlay_102_easy_chat_app.h"
#include "sprite.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "overlay_102_easy_chat_sentence_view.h"
#include "overlay_90_unk_struct_ov70_0225_ca20_t.h"
#include "touch_hitbox_controller.h"
#include "overlay_45_unk_struct_ov66_02234798.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"


void ov102_021EA248(Ov102App_021E937C *param_1, void *arg1, s32 arg2);

struct EasyChatApp;
struct EasyChatArgs;
struct EasyChatWordList;
struct SpriteList;
struct TouchHitboxController;
struct EasyChatSentenceView;
struct UnkStruct_ov20_021D3980_t;
struct UnkStruct_ov20_021D4AD4_t;
struct UnkStruct_ov63_0222BE18_t;
struct UnkStruct_ov63_0222BEC0_t;
struct UnkStruct_ov63_0222D848_t;
struct UnkStruct_ov66_02234548_t;
struct UnkStruct_ov66_02234798_t;
struct UnkStruct_ov70_0225C894_t;
struct UnkStruct_ov70_0225CA20_t;
struct UnkStruct_ov70_0225CC54_t;
typedef struct EasyChatWordList EasyChatWordList;
typedef void (*EasyChatTaskFunc)(EasyChatApp *easyChatApp, int *state);
typedef struct UnkStruct_ov20_021D4AD4_t UnkStruct_ov20_021D4AD4;
typedef struct UnkStruct_ov70_0225C894_t UnkStruct_ov70_0225C894;
typedef struct UnkStruct_ov70_0225CA20_t UnkStruct_ov70_0225CA20;
typedef struct UnkStruct_ov70_0225CC54_t UnkStruct_ov70_0225CC54;
typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;
typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;
typedef struct UnkStruct_ov66_02234548_t UnkStruct_ov66_02234548;
typedef struct {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    u32 unk_0C;
} UnkStruct_ov70_0225D220;
typedef struct {
    u8 unk_00;
    u8 unk_01;
    s8 unk_02;
    s8 unk_03;
    s16 unk_04;
    s16 unk_06;
} UnkStruct_ov70_0225D93C;
typedef union {
    struct {
        s16 unk_00;
        s16 unk_02;
    } val1;
    struct {
        UnkStruct_ov70_0225D220 unk_00;
        u32 unk_10;
    } val2;
    struct {
        UnkStruct_ov70_0225D220 unk_00;
        u32 unk_10;
        fx32 unk_14;
    } val3;
    struct {
        s32 unk_00;
        VecFx32 unk_04;
    } val4;
} UnkStruct_ov70_0225CC54_sub1;
struct UnkStruct_ov70_0225CC54_t {
    UnkStruct_ov63_0222BEC0 *unk_00;
    UnkStruct_ov66_02234798 *unk_04;
    u16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
    UnkStruct_ov70_0225CC54_sub1 unk_0C;
    void (*unk_24)(struct UnkStruct_ov70_0225CC54_t *, UnkStruct_ov70_0225CA20 *);
};
u32 ov102_021EA258(Ov102App_021E937C *param0);
void ov102_021EA270(Ov102App_021E937C *param0, SpriteResourcesHeader *param1, u32 param2, u32 param3);

void ov102_021EA248(Ov102App_021E937C *param_1, void *arg1, s32 arg2) {
    ov102_021EAB10(param_1->unk_1E0, arg1, arg2);
    return;
}

u32 ov102_021EA258(Ov102App_021E937C *param0) {
    return ov102_021EB130(param0->unk_1E0);
}

BgConfig *ov102_021EA268(Ov102App_021E937C *param0) {
    return param0->unk_20;
}

SpriteList *ov102_021EA26C(Ov102App_021E937C *param0) {
    return param0->unk_24;
}

void ov102_021EA270(Ov102App_021E937C *param0, SpriteResourcesHeader *param1, u32 param2, u32 param3) {
    param1->imageProxy = &param0->unk_150[param2];
    param1->plttProxy = &param0->unk_198[param2];
    param1->cellData = param0->unk_1C0[param2];
    param1->cellAnim = param0->unk_1C8[param2];
    param1->priority = param3;
    param1->charData = 0L;
    param1->multiCellData = 0L;
    param1->multiCellAnim = 0L;
    param1->flag = 0;
}
