#include "global.h"
#include "voice_chat.h"

extern void VCT_Main(void);

extern int ov00_021E6964(void);

extern BOOL ov00_021E74A8(u8 arg);

extern BOOL ov00_021E74FC(int arg);

extern u32 _u32_div_f(u32 a, u32 b);



void ov00_021E765C(void);

void ov00_021E765C(void) {
    u64 tick = OS_GetTick();

    _0221A684.timeToProcess += (s32)((((u32)tick - (u32)_0221A684.previousTick) * 0xFA00) / 0x82EA - 0x411A);
    if (_0221A684.timeToProcess < -10000) {
        _0221A684.timeToProcess = 0;
    }

    _0221A684.previousTick = tick;
    VCT_Main();

    while (_0221A684.timeToProcess >= 0x411A) {
        VCT_Main();
        _0221A684.timeToProcess -= 0x411A;
    }

    if (_0221A684.manager->shouldUpdateGain != 0) {
        switch (_0221A684.manager->gain) {
        case 0:
            PM_SetAmpGain(PM_AMPGAIN_160);
            break;
        case 1:
            PM_SetAmpGain(PM_AMPGAIN_80);
            break;
        case 2:
            PM_SetAmpGain(PM_AMPGAIN_40);
            break;
        case 3:
            PM_SetAmpGain(PM_AMPGAIN_20);
            break;
        }
        _0221A684.manager->shouldUpdateGain = 0;
    }

    if (_0221A684.manager->mode != 3) {
        switch (_0221A684.manager->state) {
        case 0:
            if (ov00_021E6964() == 0) {
                if (ov00_021E74A8(1)) {
                    _0221A684.manager->state = VOICE_CHAT_STATE_CONNECTING;
                    _0221A684.manager->timeout = 60;
                }
            } else if (ov00_021E6964() == 1) {
                if (ov00_021E74FC(0)) {
                    _0221A684.manager->state = VOICE_CHAT_STATE_CONNECTED;
                }
            }
            break;
        case 1:
            _0221A684.manager->timeout = _0221A684.manager->timeout - 1;
            if (_0221A684.manager->timeout == 0) {
                _0221A684.manager->state = VOICE_CHAT_STATE_INIT;
            }
            break;
        case 2:
            break;
        }
    }
}
