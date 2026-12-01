#include "global.h"
#include "voice_chat.h"

void ov00_021E7638(VCTSession *session);

void ov00_021E7638(VCTSession *session) {
    VCT_StopStreaming(session);
    VCT_DeleteSession(session);
    _0221A684.manager->session = NULL;
}
