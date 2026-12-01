#include "global.h"
#include "voice_chat.h"

extern void ov00_021E73E4(void);



void ov00_021E73E8(int status, u32 numOtherClients, void **receiveBuffers, u32 bufferSize, int unused, void *_sendBuffer);

void ov00_021E73E8(int status, u32 numOtherClients, void **receiveBuffers, u32 bufferSize, int unused, void *_sendBuffer) {
    u8 *sendBuffer = (u8 *)_sendBuffer;
    u32 i;

    if (status == 0) {
        for (i = 0; i < numOtherClients; i++) {
            MI_CpuFill8(receiveBuffers[i], 0, bufferSize);
        }
        return;
    }

    if (_0221A684.manager->shouldStartSampling) {
        MIC_StartAutoSamplingAsync(&_0221A684.manager->microphone, (void *)ov00_021E73E4, 0L);
        _0221A684.manager->shouldStartSampling = 0;
    }

    if ((u32)((u8 *)MIC_GetLastSamplingAddress() - sendBuffer) < bufferSize) {
        sendBuffer += bufferSize;
    }

    if ((*(vu16 *)HW_BUTTON_XY_BUF & 0x8000) >> 15) {
        sendBuffer = _0221A684.manager->emptyVoiceBuffer;
    }

    if (_0221A684.manager->disabled == 0) {
        VCT_SendAudio(sendBuffer, bufferSize);
    }

    for (i = 0; i < numOtherClients; i++) {
        VCT_ReceiveAudio(receiveBuffers[i], bufferSize, 0L);
    }

    _0221A684.manager->unused_1A58 = 2;
}
