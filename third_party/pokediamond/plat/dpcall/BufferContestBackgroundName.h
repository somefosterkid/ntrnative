/* aliasfix (rn1): D/P `BufferContestBackgroundName` is NOT Platinum `StringTemplate_SetItemName` (pair audit: mixed). Platinum's prototype of StringTemplate_SetItemName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERCONTESTBACKGROUNDNAME_H
#define DPCALL_BUFFERCONTESTBACKGROUNDNAME_H

#include "string_template.h"

void BufferContestBackgroundName(StringTemplate *template, u32 idx, u32 item);

#endif
