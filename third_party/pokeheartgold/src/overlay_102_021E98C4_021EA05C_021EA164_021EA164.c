#include "global.h"
#include "overlay_102_app_021eb1e0.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_easy_chat_app.h"
#include "overlay_102_easy_chat_sentence_view.h"



s32 ov102_021EB518(void *);

void ov102_021EA164(s32 arg0, UnkStruct_ov102_021E978C *arg1);

void ov102_021EA164(s32 arg0, UnkStruct_ov102_021E978C *arg1) {
    Ov102App_021E937C *v0;

    v0 = arg1->unk_0;
    ov102_021EAE40(v0->unk_1E0, 0);
    if (v0->unk_1F4 == 1) {
        ov102_021EB2EC(v0->unk_1E4, 1, 1);
        ov102_021EB518(v0->unk_1E4);
    } else {
        ov102_021EB2EC(v0->unk_1E4, 1, 0);
        ov102_021EAF50(v0->unk_1E0);
    }
    ov102_021E94A4(arg1);
}
