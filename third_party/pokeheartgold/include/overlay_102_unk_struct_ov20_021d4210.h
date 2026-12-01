#ifndef POKEHEARTGOLD_OVERLAY_102_UNK_STRUCT_OV20_021D4210_H
#define POKEHEARTGOLD_OVERLAY_102_UNK_STRUCT_OV20_021D4210_H

#include "global.h"

#include "bg_window.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "pm_string.h"
#include "sprite.h"
#include "sys_task.h"

// Easy Chat view object; every cut file of overlay 102 used to carry its own copy.
struct EasyChatApp;
struct EasyChatWordList;

// The scroll / fade records are the categories context ones (same layout, same callees).
typedef EasyChatCategoriesScroll UnkStruct_ov20_021D4E8C;

typedef EasyChatCategoriesFade UnkStruct_ov20_021D4FF0;

typedef struct UnkStruct_ov20_021D4210_t {
    Ov102App_021E937C *unk_00;
    const struct EasyChatApp *unk_04;
    const struct EasyChatWordList *unk_08;
    BgConfig *unk_0C;
    Window unk_10;
    Window unk_20;
    Sprite *unk_30;
    Sprite *unk_34;
    Sprite *unk_38;
    String *unk_3C;
    UnkStruct_ov20_021D4FF0 unk_40;
    UnkStruct_ov20_021D4E8C unk_60;
    u32 unk_80;
    GXWndPlane unk_84;
    int unk_88;
    int unk_8C;
    int unk_90;
    u32 *unk_94;
} UnkStruct_ov20_021D4210;

UnkStruct_ov20_021D4210 *ov102_021EBC34(Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2);
void ov102_021EBCBC(UnkStruct_ov20_021D4210 *param0);
void ov102_021EBD00(UnkStruct_ov20_021D4210 *param_1);
void ov102_021EBD68(UnkStruct_ov20_021D4210 *param0);
void ov102_021EBF38(UnkStruct_ov20_021D4210 *param_1, u32 param_2);
void ov102_021EBFA0(UnkStruct_ov20_021D4210 *arg0, s32 arg1);
BOOL ov102_021EC05C(UnkStruct_ov20_021D4210 *param0);
void ov102_021EC13C(UnkStruct_ov20_021D4210 *param0, u32 param1, u32 param2);
void ov102_021EC298(UnkStruct_ov20_021D4E8C *param0, BgConfig *param1, u32 param2, int param3, int param4, int param5);
BOOL ov102_021EC2EC(UnkStruct_ov20_021D4E8C *param0);
void ov102_021EBDEC(UnkStruct_ov20_021D4210 *param0);
void ov102_021EBE3C(UnkStruct_ov20_021D4210 *param_1);
s32 ov102_021EBE80(UnkStruct_ov20_021D4210 *arg0);
void ov102_021EBEA4(UnkStruct_ov20_021D4210 *arg0);
u32 ov102_021EBEC8(UnkStruct_ov20_021D4210 *param_1);
void ov102_021EBEF4(UnkStruct_ov20_021D4210 *param_1, s32 param_2);
void ov102_021EC090(UnkStruct_ov20_021D4210 *param0, int param1);
void ov102_021EC11C(UnkStruct_ov20_021D4210 *arg0);
void ov102_021EC37C(UnkStruct_ov20_021D4FF0 *param0, int param1, int param2, int param3, int param4, int param5);
BOOL ov102_021EC3AC(UnkStruct_ov20_021D4FF0 *param0);

#endif // POKEHEARTGOLD_OVERLAY_102_UNK_STRUCT_OV20_021D4210_H
