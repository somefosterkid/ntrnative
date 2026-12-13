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

static enum AutoSamplingOperationResult StartAutoSampling(u32 frequency);
enum AutoSamplingOperationResult StopAutoSampling(void);
static u32 WriteAutoSamplingTouchDataToExternalBuffer(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex, u32 changeThreshold);
static u32 WriteAutoSamplingDataToExternalBuffer(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex);
void OutputAutoSamplingData(TouchPadDataBuffer *outBuffer, u32 lastAutoSamplingIndex);
u32 WriteAutoSamplingData(enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 latestAutoSamplingIndex, u32 changeThreshold);
void UpdateTouchScreenState(enum TouchPadMode touchPadMode, BOOL autoSamplingEnabled, void *externalBuffer, u32 externalBufferSize, u32 currentExternalBufferIndex, u32 autoSamplingBufferSize);
static void ResetTouchPadData(TPData *touchPadDataBuffer, int touchPadDataBufferSize);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern TouchPadState touchPadState __asm__("dp_plat_touch_pad_touchPadState");
#else
extern TouchPadState touchPadState;
#endif

void EnableTouchPad(void);

BOOL InitializeTouchPadWithExternalBuffer(TPData *externalBuffer, u32 externalBufferSize, u32 autoSamplingFrequency);

BOOL InitializeTouchPad(u32 autoSamplingFrequency);

void UpdateTouchScreenState(enum TouchPadMode touchPadMode, BOOL autoSamplingEnabled, void *externalBuffer, u32 externalBufferSize, u32 currentExternalBufferIndex, u32 autoSamplingBufferSize);

void ResetTouchPadData(TPData *touchPadDataBuffer, int touchPadDataBufferSize);

enum AutoSamplingOperationResult StopAutoSampling(void)
{
    u32 errorCount = 0;
    BOOL hasError;

    if (touchPadState.touchPadMode == TOUCH_PAD_MODE_INACTIVE) {
        return AUTO_SAMPLING_OPERATION_RESULT_SUCCESS;
    }

    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(TP_REQUEST_COMMAND_FLAG_AUTO_OFF);

        hasError = TP_CheckError(TP_REQUEST_COMMAND_FLAG_AUTO_OFF);

        if (hasError != FALSE) {
            errorCount++;
        }
    } while ((hasError != FALSE) && (errorCount <= AUTO_SAMPLING_NUM_ERRORS_BEFORE_FAIL));

    if (errorCount > AUTO_SAMPLING_NUM_ERRORS_BEFORE_FAIL) {
        return AUTO_SAMPLING_OPERATION_RESULT_FAILURE;
    }

    return AUTO_SAMPLING_OPERATION_RESULT_SUCCESS;
}

u32 DisableTouchPad(void)
{
    enum AutoSamplingOperationResult autoSamplingResult;

    GF_ASSERT(touchPadState.touchPadDisabled == FALSE);

    autoSamplingResult = StopAutoSampling();

    if (autoSamplingResult == AUTO_SAMPLING_OPERATION_RESULT_SUCCESS) {
        UpdateTouchScreenState(TOUCH_PAD_MODE_INACTIVE, FALSE, NULL, 0, 0, 0);
    }

    return autoSamplingResult;
}

u32 WriteAutoSamplingDataToBuffer(TouchPadDataBuffer *outBuffer, enum TouchPadExternalBufferWriteMethod externalBufferWriteMethod, u32 changeThreshold)
{
    u32 result = AUTO_SAMPLING_OPERATION_RESULT_NO_DATA_WRITTEN;
    u32 latestAutoSamplingIndex;

    GF_ASSERT(touchPadState.touchPadDisabled == FALSE);

    if (touchPadState.touchPadMode != TOUCH_PAD_MODE_INACTIVE) {
        latestAutoSamplingIndex = TP_GetLatestIndexInAuto();

        ConvertTouchPadDataToScreenSpace(touchPadState.autoSamplingBuffer, AUTO_SAMPLING_BUFFER_MAX_SIZE);

        if (outBuffer != NULL) {
            OutputAutoSamplingData(outBuffer, latestAutoSamplingIndex);
        }

        if (touchPadState.touchPadMode == TOUCH_PAD_MODE_ACTIVE_WITH_EXTERNAL_BUFFER) {
            result = WriteAutoSamplingData(externalBufferWriteMethod, latestAutoSamplingIndex, changeThreshold);
        } else {
            result = AUTO_SAMPLING_OPERATION_RESULT_SUCCESS;
        }
    }

    return result;
}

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
