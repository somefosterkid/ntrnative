#ifndef POKEHEARTGOLD_VOICE_CHAT_H
#define POKEHEARTGOLD_VOICE_CHAT_H

#include "global.h"
#include "constants/heap.h"
#include <vct.h>

typedef void (*VoiceChatCleanupCallback)(void);

enum VoiceChatState {
    VOICE_CHAT_STATE_INIT,
    VOICE_CHAT_STATE_CONNECTING,
    VOICE_CHAT_STATE_CONNECTED,
};

typedef struct VoiceChatManager {
    u8 sendBuffer[((8000 * 68 * 2 * 2) / 1000)];
    void *allocStartPtr;
    u8 *audioBuffer;
    u8 *audioBufferAllocStartPtr;
    u8 receiveBuffer[((8000 * 68 * 2 * 2) / 1000)];
    u8 emptyVoiceBuffer[((8000 * 68 * 2 * 2) / 1000)];
    VoiceChatCleanupCallback cleanupCallback;
    VCTSession otherConfMembersSessions[4 - 1];
    BOOL occupiedConfSeats[4];
    VCTMode mode;
    enum VoiceChatState state;
    int disabled;
    enum HeapID heapID;
    struct NNSSndStrm soundStream;
    VCTSession *session;
    u8 unused_1A58;
    u8 shouldStartSampling;
    u16 timeout;
    MICAutoParam microphone;
    int unused_1A78;
    int gain;
    BOOL shouldUpdateGain;
    int unused_1A84;
    int unused_1A88;
    u16 unused_1A8C[16];
    int unused_1AAC;
} VoiceChatManager;

typedef struct VoiceChatGlobals {
    s32 timeToProcess;
    VoiceChatManager *manager;
    u64 previousTick;
} VoiceChatGlobals;

extern VoiceChatGlobals _0221A684;

#endif // POKEHEARTGOLD_VOICE_CHAT_H
