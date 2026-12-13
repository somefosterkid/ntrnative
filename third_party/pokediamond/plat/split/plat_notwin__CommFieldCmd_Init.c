/* CommFieldCmd_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"

#include "struct_defs/comm_cmd_table.h"
#include "unk_02032798.h"
extern const CommCmdTable UNK_020FD1C4[];

void CommFieldCmd_Init(void *param0) {
    CommCmd_Init(UNK_020FD1C4, 0x6C, param0);
}
