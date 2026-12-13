/* aliasfix (rn1): D/P `GF_RTC_DateTimeToSec` is NOT Platinum `GetTimestamp` (pair audit: ok). Platinum's prototype of GetTimestamp under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_GF_RTC_DATETIMETOSEC_H
#define DPCALL_GF_RTC_DATETIMETOSEC_H

#include "rtc.h"

s64 GF_RTC_DateTimeToSec(void);

#endif
