#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"

#include "bg_window.h"
#include "overlay_102_easy_chat_categories_context.h"


void ov102_021EBB50(EasyChatCategoriesContext *arg0);

void ov102_021EBB50(EasyChatCategoriesContext *arg0) {
    ov102_021EC37C(&arg0->unk_1C, 2, 0x3F, 0x7C, 0, 0xC);
}


s32 ov102_021EBB6C(EasyChatCategoriesContext *arg0);

s32 ov102_021EBB6C(EasyChatCategoriesContext *arg0) {
    if (ov102_021EC3AC(&arg0->unk_1C) != 0) {
        ToggleBgLayer(1U, 0U);
        return 1;
    }
    return 0;
}

void ov102_021EBB88(EasyChatCategoriesContext *arg0);

void ov102_021EBB88(EasyChatCategoriesContext *arg0) {
    G2_SetBlendAlpha(2, 0x3F, 0, 0x10);
    ToggleBgLayer(1U, 1U);
    ov102_021EC37C(&arg0->unk_1C, 2, 0x3F, 0, 0x7C, 0xC);
}
