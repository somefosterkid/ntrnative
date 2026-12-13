/* aliasfix (rn1): D/P `BufferInterviewQuestion` is NOT Platinum `StringTemplate_SetMoveName` (pair audit: ok). Platinum's prototype of StringTemplate_SetMoveName under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_BUFFERINTERVIEWQUESTION_H
#define DPCALL_BUFFERINTERVIEWQUESTION_H

#include "string_template.h"

void BufferInterviewQuestion(StringTemplate *template, u32 idx, enum Move move);

#endif
