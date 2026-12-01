#include "global.h"
#include "overlay_102_app_021e937c.h"

#include "bg_window.h"
#include "overlay_102_easy_chat_sentence_view.h"


void ov102_021EA644(void *view_) {
    EasyChatSentenceView *view = view_;
    BgConfig *bgConfig;

    bgConfig = ov102_021EA268(view->parent);
    if ((s32) * &reg_GX_VCOUNT < 0x30) {
        BgSetPosTextAndCommit(bgConfig, 0U, BG_POS_OP_SET_XSCALE, (s32) view->scrollX);
        return;
    }
    BgSetPosTextAndCommit(bgConfig, 0U, BG_POS_OP_SET_XSCALE, 0);
}
