/* aliasfix (rn1): D/P `GF_RTC_CopyTime` is NOT Platinum `RTC_GetCurrentTime` (pair audit: mixed). Platinum's prototype of RTC_GetCurrentTime under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_GF_RTC_COPYTIME_H
#define DPCALL_GF_RTC_COPYTIME_H

#include "rtc.h"

void GF_RTC_CopyTime(RTCTime *time);

#endif
