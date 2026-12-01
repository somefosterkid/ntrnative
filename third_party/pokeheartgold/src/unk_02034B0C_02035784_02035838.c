#include "global.h"

#include "comm_server_client.h"

void sub_02035838(MailMessage *param0);

void sub_02035838(MailMessage *param0) {
    MI_CpuCopy8(param0, &_021D4134.sCommServerClient->unk_D68, 8);
    return;
}
