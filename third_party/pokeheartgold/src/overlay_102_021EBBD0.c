#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"
#include "overlay_102_easy_chat_app.h"
#include "simple3dmodel.h"
struct EasyChatCategoriesContext;

#include "bg_window.h"
#include "overlay_102_easy_chat_categories_context.h"


void ov102_021EBBD0(struct EasyChatCategoriesContext *arg0);

BOOL ov102_021EBC28(EasyChatCategoriesContext *param0);

void ov102_021EBBD0(EasyChatCategoriesContext *arg0) {
    s32 val;

    if (ov102_021E8F7C(arg0->easyChatApp) == 0) {
        val = -4;
    } else {
        val = 0xFC;
    }
    BgSetPosTextAndCommit(arg0->bgConfig, 1U, BG_POS_OP_SET_ROT, val);
}


void ov102_021EBBF4(EasyChatCategoriesContext *arg0);

void ov102_021EBBF4(EasyChatCategoriesContext *arg0) {
    s32 v0;

    if (ov102_021E8F7C(arg0->easyChatApp) == 0) {
        v0 = -0x100;
    } else {
        v0 = 0x100;
    }
    ov102_021EC298(&arg0->unk_3C, arg0->bgConfig, 1, 0, v0, 0x10);
}

BOOL ov102_021EBC28(EasyChatCategoriesContext *param0) {
    return ov102_021EC2EC(&param0->unk_3C);
}
