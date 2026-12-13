#include "http/http.h"

#include <dwc.h>

#include "http/http_b64.h"

#define HASH_SIZE 20

struct {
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
} sHttpData = { 1, 0, 0, 0 };

void HTTP_SetErrorCode(int requestHandle);

void HTTP_RequestCompletedCallback(const char *responseText, int length, DWCGHTTPResult result, void *unused);

void HTTP_Init(void);

int HTTP_PrepareRequest(const u8 *url, int dwcProfileID, const void *data, int dataSize, u8 *response, int maxResponseLength)
{
    if (sHttpData.readyState != 2) {
        return HTTP_PREPARE_STATUS_NOT_READY;
    }

    sHttpData.dwcProfileID = dwcProfileID;
    sHttpData.data = (void *)data;
    sHttpData.dataSize = dataSize;
    sHttpData.response = response;
    sHttpData.maxResponseLength = maxResponseLength;
    sHttpData.url = (char *)DWC_Alloc((DWCAllocType)10, strlen((const char *)url) + (2 * HASH_SIZE) + 28 + HTTPB64_CalcEncodedSize(8 + (u32)dataSize) + 1);

    if (sHttpData.url == NULL) {
        return HTTP_PREPARE_STATUS_ALLOC_FAILED;
    }

    sprintf(sHttpData.url, "%s?pid=%d", url, dwcProfileID);

    sHttpData.hashStr = sHttpData.url + strlen(sHttpData.url) + strlen("&hash=");
    sHttpData.b64DataStr = sHttpData.hashStr + (2 * HASH_SIZE) + strlen("&data=");
    sHttpData.encodedDataSize = (int)(HTTPB64_CalcEncodedSize(8 + (u32)dataSize) + 1);
    sHttpData.readyState = 3;

    return HTTP_PREPARE_STATUS_SUCCESS;
}

int HTTP_GetRequestStatus(void);

void HTTP_Shutdown(void);

int HTTP_GetErrorCode(void);

int HTTP_GetResponseLength(void);
