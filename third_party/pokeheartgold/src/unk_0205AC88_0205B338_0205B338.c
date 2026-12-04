#include "global.h"

#include "mail_message.h"
#include "pm_string.h"
#include "unk_0205C924.h"

void sub_0205B338(UnkStruct_0205C924 *arg0);

void sub_0205B338(UnkStruct_0205C924 *arg0) {
    arg0->unk_00 = String_New(8U, HEAP_ID_87);
    arg0->unk_04 = NULL;
    arg0->unk_08 = NULL;
    MailMsg_Init_WithBank(&arg0->unk_14, 0U);
    arg0->unk_10 = 0;
    arg0->unk_0C = 0;
}
