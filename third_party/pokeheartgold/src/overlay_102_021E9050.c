#include "global.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "pm_string.h"
#include "sprite.h"
#include "sys_task.h"
#include "unk_0200A090.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_app.h"

u16 ov102_021E87AC(const UnkStruct_ov20_021D18BC *);

s32 ov102_021E9050(const EasyChatApp *arg0);

u32 ov102_021E9084(EasyChatApp *app);

u32 ov102_021E8F64(const UnkStruct_ov20_021D1F34 *);
u32 ov102_021E9090(const EasyChatApp *arg0);

s32 ov102_021E9050(const EasyChatApp *arg0) {
    if (ov102_021E87AC(&arg0->unk_54) != 0) {
        return 1;
    }
    return 0;
}

u16 ov102_021E87B0(const UnkStruct_ov20_021D18BC *);

s32 ov102_021E9064(const EasyChatApp *arg0);

s32 ov102_021E9064(const EasyChatApp *arg0) {
    s32 v0;

    v0 = ov102_021E87AC(&arg0->unk_54);
    if (v0 < ov102_021E87B0(&arg0->unk_54)) {
        return 1;
    }
    return 0;
}

u32 ov102_021E9084(EasyChatApp *app) {
    return sub_02090D78(app->args);
}

u32 ov102_021E9090(const EasyChatApp *arg0) {
    return ov102_021E8F64(&arg0->unk_70);
}
