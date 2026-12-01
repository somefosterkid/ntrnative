#include "global.h"
#include "voice_chat.h"

BOOL ov00_021E74A8(u8 id);

BOOL ov00_021E74A8(u8 id) {
    VCTSession *session;
    s32 iVar1;

    session = _0221A684.manager->session;
    if (session == NULL) {
        session = VCT_CreateSession(id);
        if (session == NULL) {
            return 0;
        }
        iVar1 = VCT_Request(session, VCT_REQUEST_INVITE);
    } else {
        iVar1 = VCT_Request(session, VCT_REQUEST_INVITE);
    }
    if (iVar1 != 0) {
        VCT_DeleteSession(session);
        _0221A684.manager->session = NULL;
        return 0;
    }
    _0221A684.manager->session = session;
    return 1;
}
