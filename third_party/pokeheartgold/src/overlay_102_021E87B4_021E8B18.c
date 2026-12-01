#include "global.h"
#include "overlay_102_easy_chat_app.h"
struct EasyChatApp;

u32 ov102_021E7A58(EasyChatApp *, void *);

s32 ov102_021E8820(void *, void *);

void ov102_021E8A34(EasyChatApp *, int *);

void ov102_021E8B18(EasyChatApp *arg0, int *arg1);

void ov102_021E8B18(EasyChatApp *arg0, int *arg1) {
    if (ov102_021E7A58(arg0, arg1) == 0) {
        if (arg0->unk_74 == 0) {
            ov102_021E8820(arg0, arg1);
            return;
        }
        ov102_021E8A34(arg0, arg1);
    }
}
