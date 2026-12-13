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

int HTTP_PrepareRequest(const u8 *url, int dwcProfileID, const void *data, int dataSize, u8 *response, int maxResponseLength);

int HTTP_GetRequestStatus(void)
{
    BOOL v0;

    switch (sHttpData.readyState) {
    case HTTP_STATUS_NONE:
        break;
    case HTTP_STATUS_IDLE:
        break;
    case HTTP_STATUS_INITIALIZED:
        break;
    case HTTP_STATUS_TOKEN_READY:
        sHttpData.requestHandle = DWC_GetGHTTPData(sHttpData.url, HTTP_RequestCompletedCallback, &sHttpData);
        HTTP_SetErrorCode(sHttpData.requestHandle);

        if (sHttpData.requestHandle >= 0) {
            sHttpData.readyState = 4;
        } else {
            sHttpData.readyState = 1;
        }
        break;
    case HTTP_STATUS_TOKEN_PENDING:
        v0 = DWC_ProcessGHTTP();

        if (!v0) {
            sHttpData.readyState = 1;
            break;
        }
        break;
    case HTTP_STATUS_REQUEST_READY:
        sHttpData.requestHandle = DWC_GetGHTTPData(sHttpData.url, HTTP_RequestCompletedCallback, &sHttpData);
        HTTP_SetErrorCode(sHttpData.requestHandle);

        if (sHttpData.requestHandle >= 0) {
            sHttpData.readyState = 6;
        } else {
            sHttpData.readyState = 1;
        }
        break;
    case HTTP_STATUS_REQUEST_PENDING:
        v0 = DWC_ProcessGHTTP();

        if (!v0) {
            sHttpData.readyState = 1;
            break;
        }
        break;
    case HTTP_STATUS_COMPLETE:
        break;
    }

    return sHttpData.readyState;
}

void HTTP_Shutdown(void);

int HTTP_GetErrorCode(void);

int HTTP_GetResponseLength(void);
