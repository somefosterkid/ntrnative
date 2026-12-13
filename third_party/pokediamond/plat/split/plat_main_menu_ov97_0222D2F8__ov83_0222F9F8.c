#include "main_menu/ov97_0222D2F8.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/comm_cmd_table.h"

#include "main_menu/ov97_0222D04C.h"

#include "unk_02032798.h"

extern const CommCmdTable Unk_ov97_0223D704[2];

void ov97_0222D2F8(void *param0)
{
    int v0 = sizeof(Unk_ov97_0223D704) / sizeof(CommCmdTable);
    CommCmd_Init(Unk_ov97_0223D704, v0, param0);
}
