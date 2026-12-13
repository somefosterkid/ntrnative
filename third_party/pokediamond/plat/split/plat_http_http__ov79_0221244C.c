#include "http/http.h"

#include <dwc.h>

#include "http/http_b64.h"

#define HASH_SIZE 20

extern struct {
    int readyState;
    int requestHandle;
    int errorCode;
    int responseLength;
    int dwcProfileID;
    void *data;
    int dataSize;
    void *response;
    int maxResponseLength;
    char *url;
    char *hashStr;
    char *b64DataStr;
    int encodedDataSize;
} sHttpData;

void HTTP_SetErrorCode(int requestHandle);

void HTTP_RequestCompletedCallback(const char *responseText, int length, DWCGHTTPResult result, void *unused);

void HTTP_Init(void);

int HTTP_PrepareRequest(const u8 *url, int dwcProfileID, const void *data, int dataSize, u8 *response, int maxResponseLength);

int HTTP_GetRequestStatus(void);

void HTTP_Shutdown(void)
{
    if (sHttpData.url != NULL) {
        DWC_Free((DWCAllocType)10, sHttpData.url, (u32)0);
        sHttpData.url = NULL;
    }

    DWC_ShutdownGHTTP();

    sHttpData.readyState = 1;
    return;
}

int HTTP_GetErrorCode(void)
{
    return (int)sHttpData.errorCode;
}

int HTTP_GetResponseLength(void)
{
    return sHttpData.responseLength;
}
