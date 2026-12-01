#include "global.h"
#include "overlay_102_unk_struct_ov20_021d4210.h"
#include "overlay_102_easy_chat_app.h"

#include "sprite.h"


s32 ov102_021E9050(const EasyChatApp *arg0);

s32 ov102_021E9064(const EasyChatApp *arg0);


void ov102_021EBEF4(UnkStruct_ov20_021D4210 *param_1, s32 param_2) {
    s32 sVar1;

    if (param_2 != 0) {
        Sprite_SetDrawFlag(param_1->unk_30, 1);
        sVar1 = ov102_021E9050(param_1->unk_04);
        Sprite_SetDrawFlag(param_1->unk_34, sVar1);
        sVar1 = ov102_021E9064(param_1->unk_04);
        Sprite_SetDrawFlag(param_1->unk_38, sVar1);
        return;
    }
    Sprite_SetDrawFlag(param_1->unk_30, param_2);
    Sprite_SetDrawFlag(param_1->unk_34, 0);
    Sprite_SetDrawFlag(param_1->unk_38, 0);
    return;
}
