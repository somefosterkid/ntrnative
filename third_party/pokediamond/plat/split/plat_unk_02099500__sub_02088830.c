#include "unk_02099500.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/comm_cmd_table.h"

#include "underground/manager.h"
#include "underground/mining.h"
#include "underground/pc.h"
#include "underground/player.h"
#include "underground/player_talk.h"
#include "underground/records.h"
#include "underground/secret_bases.h"
#include "underground/spheres.h"
#include "underground/traps.h"

#include "comm_player_manager.h"
#include "field_comm_manager.h"
#include "scrcmd_battle_arcade.h"
#include "scrcmd_battle_castle.h"
#include "scrcmd_battle_hall.h"
#include "trainer_case.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_02032798.h"
#include "unk_0205A0D8.h"

int CommPacketSizeOf_TrainerCase(void);
int sub_02099548(void);
int sub_0209954C(void);

int CommPacketSizeOf_3Bytes_Unused(void);

int sub_02099504(void);

int sub_02099508(void);

extern const CommCmdTable Unk_020F68A4[113];

void sub_02099510(int param0, int param1, void *param2, void *param3);

void CommFieldCmd_Init(void *param0);

int CommPacketSizeOf_TrainerCase(void)
{
    return sizeof(TrainerCase);
}

int sub_02099530(void)
{
    return 3000 + 8;
}

int sub_02099538(void)
{
    return 1008;
}

int sub_02099540(void)
{
    return 10;
}

int sub_02099544(void)
{
    return 10 * 5;
}

int sub_02099548(void)
{
    return 4;
}

int sub_0209954C(void)
{
    return 4;
}
