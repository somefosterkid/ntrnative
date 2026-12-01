#include "global.h"
#include "voice_chat.h"

struct _VCTVADInfo;

void VCT_GetVADInfo(VCTVADInfo *outInfo);


BOOL ov00_021E7AA4(void);

BOOL ov00_021E7AA4(void) {
    if (_0221A684.manager) {
        VCTVADInfo vadInfo;

        VCT_GetVADInfo(&vadInfo);

        if (vadInfo.scale > 2) {
            return vadInfo.activity;
        }
    }

    return FALSE;
}
