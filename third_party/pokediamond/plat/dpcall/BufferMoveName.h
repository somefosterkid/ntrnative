/* aliasfix (rn1): D/P `BufferMoveName` is NOT Platinum `StringTemplate_SetItemName` (pair audit: mixed). Platinum's prototype of StringTemplate_SetItemName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERMOVENAME_H
#define DPCALL_BUFFERMOVENAME_H

#include "string_template.h"

void BufferMoveName(StringTemplate *template, u32 idx, u32 item);

#endif
