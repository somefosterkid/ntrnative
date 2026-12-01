#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_easy_chat_categories_context.h"


s32 ov102_021EB624(struct Ov102App_021EB1E0 *);

s32 ov102_021EB654(struct Ov102App_021EB1E0 *);

void ov102_021EB98C(struct EasyChatCategoriesContext *, s32);

void ov102_021EB9C0(struct EasyChatCategoriesContext *, u32);

void ov102_021EBB88(struct EasyChatCategoriesContext *);

BOOL ov102_021EBBC4(struct EasyChatCategoriesContext *);

void ov102_021EBBD0(struct EasyChatCategoriesContext *);





void ov102_021E9C70(s32 arg0, UnkStruct_ov102_021E978C *arg1);

void ov102_021E9C70(s32 arg0, UnkStruct_ov102_021E978C *arg1) {
    u32 v0;
    Ov102App_021E937C *v1;

    v0 = arg1->unk_14;
    v1 = arg1->unk_0;
    switch (v0) {
    case 0:
        ov102_021EB624(v1->unk_1E4);
        arg1->unk_14 = (u32)(arg1->unk_14 + 1);
        return;
    case 1:
        ov102_021EBEF4(v1->unk_1EC, 0);
        ov102_021EC290(v1->unk_1F0, 0);
        ov102_021EBEA4(v1->unk_1EC);
        arg1->unk_14 = (u32)(arg1->unk_14 + 1);
        return;
    case 2:
        if (ov102_021EBEC8(v1->unk_1EC) != 0) {
            ov102_021EBBD0(v1->unk_1E8);
            arg1->unk_14 = (u32)(arg1->unk_14 + 1);
            return;
        }
    default:
        return;
    case 3:
        ov102_021EBB88(v1->unk_1E8);
        arg1->unk_14 = (u32)(arg1->unk_14 + 1);
        return;
    case 4:
        if ((ov102_021EBBC4(v1->unk_1E8) != 0) && (ov102_021EB654(v1->unk_1E4) != 0)) {
            ov102_021EB9C0(v1->unk_1E8, ov102_021E8FD0(v1->unk_18));
            ov102_021EB98C(v1->unk_1E8, 1);
            ov102_021E94A4(arg1);
        }
        break;
    }
}
