#include "touch_pad.h"

#include <nitro.h>
#include <string.h>

#include "inlines.h"
#include "system.h"

#define AUTO_SAMPLING_NUM_FRAMES_TO_STORE    2
#define AUTO_SAMPLING_BUFFER_MAX_SIZE        (SPI_TP_SAMPLING_FREQUENCY_MAX * AUTO_SAMPLING_NUM_FRAMES_TO_STORE) + 1 // + 1 for the active sample
#define AUTO_SAMPLING_FREQUENCY_LIMIT        SPI_TP_SAMPLING_FREQUENCY_MAX + 1
#define AUTO_SAMPLING_NUM_ERRORS_BEFORE_FAIL 5

enum TouchPadMode {
    TOUCH_PAD_MODE_INACTIVE = 0,
    TOUCH_PAD_MODE_ACTIVE_WITH_EXTERNAL_BUFFER,
    TOUCH_PAD_MODE_ACTIVE,
};

typedef struct {
    TPData *externalBuffer;
    u32 externalBufferSize;
    u32 autoSamplingBufferSize;
    TPData autoSamplingBuffer[AUTO_SAMPLING_BUFFER_MAX_SIZE];
    u32 currentExternalBufferIndex;
    u16 touchPadMode;
    u16 touchPadDisabled;
} TouchPadState;

enum AutoSamplingOperationResult StartAutoSampling(u32 frequency);
static enum AutoSamplingOperationResult StopAutoSampling(void);
static u32 WriteAutoSamplingTouchDataToExternalBuffer(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex, u32 changeThreshold);
static u32 WriteAutoSamplingDataToExternalBuffer(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex);
static void OutputAutoSamplingData(TouchPadDataBuffer *outBuffer, u32 lastAutoSamplingIndex);
static u32 WriteAutoSamplingData(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex, u32 changeThreshold);
void UpdateTouchScreenState(enum TouchPadMode touchPadMode, BOOL autoSamplingEnabled, void *externalBuffer, u32 externalBufferSize, u32 currentExternalBufferIndex, u32 autoSamplingBufferSize);
void ResetTouchPadData(TPData *touchPadDataBuffer, int touchPadDataBufferSize);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern TouchPadState touchPadState __asm__("dp_plat_touch_pad_touchPadState");
#else
extern TouchPadState touchPadState;
#endif

void EnableTouchPad(void)
{
    GF_ASSERT(touchPadState.touchPadDisabled == FALSE);

    touchPadState.touchPadMode = TOUCH_PAD_MODE_INACTIVE;
    touchPadState.touchPadDisabled = FALSE;
}

BOOL InitializeTouchPadWithExternalBuffer(TPData *externalBuffer, u32 externalBufferSize, u32 autoSamplingFrequency);

BOOL InitializeTouchPad(u32 autoSamplingFrequency)
{
    GF_ASSERT(touchPadState.touchPadDisabled == FALSE);

    if (autoSamplingFrequency >= AUTO_SAMPLING_FREQUENCY_LIMIT || autoSamplingFrequency <= 0) {
        return FALSE;
    }

    if (touchPadState.touchPadMode != TOUCH_PAD_MODE_INACTIVE) {
        return FALSE;
    }

    enum AutoSamplingOperationResult autoSamplingResult = StartAutoSampling(autoSamplingFrequency);

    if (autoSamplingResult != AUTO_SAMPLING_OPERATION_RESULT_SUCCESS) {
        return autoSamplingResult;
    }

    UpdateTouchScreenState(TOUCH_PAD_MODE_ACTIVE, TRUE, NULL, 0, 0, autoSamplingFrequency * AUTO_SAMPLING_NUM_FRAMES_TO_STORE);

    return TRUE;
}

void UpdateTouchScreenState(enum TouchPadMode touchPadMode, BOOL autoSamplingEnabled, void *externalBuffer, u32 externalBufferSize, u32 currentExternalBufferIndex, u32 autoSamplingBufferSize)
{
    touchPadState.touchPadMode = touchPadMode;
    gSystem.touchAutoSampling = autoSamplingEnabled;
    touchPadState.externalBuffer = externalBuffer;
    touchPadState.externalBufferSize = externalBufferSize;
    touchPadState.autoSamplingBufferSize = autoSamplingBufferSize;
    touchPadState.currentExternalBufferIndex = currentExternalBufferIndex;

    ResetTouchPadData(touchPadState.autoSamplingBuffer, AUTO_SAMPLING_BUFFER_MAX_SIZE);
}

void ResetTouchPadData(TPData *touchPadDataBuffer, int touchPadDataBufferSize);

enum AutoSamplingOperationResult StopAutoSampling(void);

u32 DisableTouchPad(void);

u32 WriteAutoSamplingDataToBuffer(TouchPadDataBuffer *outBuffer, enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 changeThreshold);

void ConvertTouchPadDataToScreenSpace(TPData *touchPadDataBuffer, u32 touchPadDataBufferSize);

void AfterSleep(void);

void BeforeSleep(void);

enum AutoSamplingOperationResult StartAutoSampling(u32 frequency);

u32 WriteAutoSamplingData(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex, u32 changeThreshold);

static inline int CalcAbsDifference(int int1, int int2)
{
    return (int1 >= int2) ? (int1 - int2) : (int2 - int1);
}

u32 WriteAutoSamplingTouchDataToExternalBuffer(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex, u32 changeThreshold);

u32 WriteAutoSamplingDataToExternalBuffer(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex);

void OutputAutoSamplingData(TouchPadDataBuffer *outBuffer, u32 lastAutoSamplingIndex);
