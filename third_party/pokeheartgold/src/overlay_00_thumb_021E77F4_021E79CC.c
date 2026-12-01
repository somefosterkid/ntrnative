#include "global.h"


#include "heap.h"
#include "overlay_00_thumb.h"
#include "voice_chat.h"

void ov00_021E79CC(void);

void ov00_021E79CC(void) {
    VCTSession *v0;
    enum VoiceChatState v1;

    v0 = _0221A684.manager->session;
    if ((v0 == NULL) || (v1 = _0221A684.manager->state, (v1 == VOICE_CHAT_STATE_INIT))) {
        ov00_021E6A4C();
        return;
    }
    if ((v1 == VOICE_CHAT_STATE_CONNECTING) && (VCT_Request(v0, VCT_REQUEST_CANCEL) != 0)) {
        ov00_021E6A4C();
        return;
    }
    if (VCT_Request(_0221A684.manager->session, VCT_REQUEST_BYE) != 0) {
        ov00_021E6A4C();
    }
}

void ov00_021E7A1C(VoiceChatCleanupCallback arg0);

void ov00_021E7A1C(VoiceChatCleanupCallback arg0) {
    _0221A684.manager->cleanupCallback = arg0;
}

void ov00_021E7A30(void);

void ov00_021E7A30(void) {
    VoiceChatCleanupCallback v0;

    if (_0221A684.manager != NULL) {
        v0 = _0221A684.manager->cleanupCallback;
        MIC_StopAutoSampling();
        NNS_SndStrmStop(&_0221A684.manager->soundStream);
        NNS_SndStrmFreeChannel(&_0221A684.manager->soundStream);
        VCT_Cleanup();
        Heap_FreeExplicit(_0221A684.manager->heapID, _0221A684.manager->audioBufferAllocStartPtr);
        Heap_FreeExplicit(_0221A684.manager->heapID, _0221A684.manager->allocStartPtr);
        _0221A684.manager = NULL;
        if (v0 != NULL) {
            v0();
        }
    }
}
