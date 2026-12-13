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

void HTTP_SetErrorCode(int requestHandle)
{
    switch (requestHandle) {
    case DWC_GHTTP_IN_ERROR:
        sHttpData.errorCode = 0;
        break;
    case DWC_GHTTP_INVALID_POST:
        sHttpData.errorCode = 1;
        break;
    case DWC_GHTTP_INSUFFICIENT_MEMORY:
        sHttpData.errorCode = 2;
        break;
    case DWC_GHTTP_INVALID_FILE_NAME:
        sHttpData.errorCode = 3;
        break;
    case DWC_GHTTP_INVALID_BUFFER_SIZE:
        sHttpData.errorCode = 4;
        break;
    case DWC_GHTTP_INVALID_URL:
        sHttpData.errorCode = 5;
        break;
    case DWC_GHTTP_UNSPECIFIED_ERROR:
        sHttpData.errorCode = 6;
        break;
    default:
        sHttpData.errorCode = 0;
    }
}

void HTTP_RequestCompletedCallback(const char *responseText, int length, DWCGHTTPResult result, void *unused);

void HTTP_Init(void);

int HTTP_PrepareRequest(const u8 *url, int dwcProfileID, const void *data, int dataSize, u8 *response, int maxResponseLength);

int HTTP_GetRequestStatus(void);

void HTTP_Shutdown(void);

int HTTP_GetErrorCode(void);

int HTTP_GetResponseLength(void);
