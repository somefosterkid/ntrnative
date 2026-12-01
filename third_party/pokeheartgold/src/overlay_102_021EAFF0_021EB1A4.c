#include "global.h"

#include "heap.h"
#include "msgdata.h"
#include "overlay_102_app_021eb1e0.h"

BgConfig *ov102_021EA268(struct Ov102App_021E937C *);

struct EasyChatApp;
struct EasyChatWordList;

Ov102App_021EB1E0 *ov102_021EB1A4(struct Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2);

Ov102App_021EB1E0 *ov102_021EB1A4(struct Ov102App_021E937C *arg0, struct EasyChatApp *arg1, struct EasyChatWordList *arg2) {
    Ov102App_021EB1E0 *v0;

    v0 = Heap_Alloc(HEAP_ID_35, sizeof(Ov102App_021EB1E0));
    v0->unk_0.unk_00 = arg0;
    v0->unk_0.unk_04 = arg1;
    v0->unk_0.unk_08 = arg2;
    v0->unk_0.unk_0C = NULL;
    v0->unk_64 = NULL;
    v0->unk_10 = ov102_021EA268(v0->unk_0.unk_00);
    v0->unk_14 = NewMsgDataFromNarc(MSGDATA_LOAD_DIRECT, NARC_msgdata_msg, 0x11C, HEAP_ID_35);
    return v0;
}
