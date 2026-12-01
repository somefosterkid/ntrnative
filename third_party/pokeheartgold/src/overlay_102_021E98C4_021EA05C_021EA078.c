#include "global.h"
#include "overlay_102_app_021eb1e0.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_easy_chat_sentence_view.h"

s32 ov102_021E9090(const EasyChatApp *);

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov102_021EB0C0(EasyChatSentenceView *, u8);
#else
s32 ov102_021EB0C0(EasyChatSentenceView *, s32);
#endif


s32 ov102_021EB50C(void *);

void ov102_021EA078(s32 arg0, UnkStruct_ov102_021E978C *arg1);

void ov102_021EA078(s32 arg0, UnkStruct_ov102_021E978C *arg1) {
    Ov102App_021E937C *v0;

    v0 = arg1->unk_0;
    ov102_021EAE40(v0->unk_1E0, 2);
    ov102_021EB2EC(arg1->unk_0->unk_1E4, 0, 0);
    if (v0->unk_1F4 == 1) {
        ov102_021EB50C(v0->unk_1E4);
    } else {
        ov102_021EAF44(v0->unk_1E0);
    }
    ov102_021EB0C0(v0->unk_1E0, ov102_021E9090(arg1->unk_4));
    ov102_021E94A4(arg1);
}

void ov102_021EA0D0(s32 arg0, UnkStruct_ov102_021E978C *arg1);

void ov102_021EA0D0(s32 arg0, UnkStruct_ov102_021E978C *arg1) {
    Ov102App_021E937C *v0;

    v0 = arg1->unk_0;
    ov102_021EAE40(v0->unk_1E0, 3);
    ov102_021EB2EC(arg1->unk_0->unk_1E4, 0, 0);
    if (v0->unk_1F4 == 1) {
        ov102_021EB50C(v0->unk_1E4);
    } else {
        ov102_021EAF44(v0->unk_1E0);
    }
    ov102_021EB0C0(v0->unk_1E0, ov102_021E9090(arg1->unk_4));
    ov102_021E94A4(arg1);
}
