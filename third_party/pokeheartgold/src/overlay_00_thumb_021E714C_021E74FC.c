#include "global.h"
#include "voice_chat.h"

s32 ov00_021E74FC(int);

s32 ov00_021E74FC(int unused0) {
    VCTSession *v0;

    v0 = _0221A684.manager->session;
    if ((v0 != NULL) && (v0->state == VCT_STATE_INCOMING)) {
        if (VCT_Response(v0, VCT_RESPONSE_OK) != 0) {
            return 0;
        }
        if (VCT_StartStreaming(_0221A684.manager->session) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}
