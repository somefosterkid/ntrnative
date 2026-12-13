#include "overlay017/ov17_02243C28.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/move_animation.h"

#include "battle/battle_anim_battler_context.h"
#include "battle_anim/battle_anim_system.h"
#include "overlay017/ov17_0223F7E4.h"
#include "overlay017/ov17_022413D8.h"
#include "overlay017/ov17_0224F18C.h"
#include "overlay017/struct_ov17_02243C28.h"
#include "overlay017/struct_ov17_02243C80.h"
#include "overlay017/struct_ov17_02243D34.h"
#include "overlay017/struct_ov17_02243DCC.h"
#include "overlay017/struct_ov17_02243F10.h"
#include "overlay017/struct_ov17_02244240.h"
#include "overlay017/struct_ov17_022443F8.h"
#include "overlay017/struct_ov17_022444BC.h"
#include "overlay017/struct_ov17_02244970.h"
#include "overlay017/struct_ov17_022449B8.h"
#include "overlay017/struct_ov17_02244BB0.h"
#include "overlay017/struct_ov17_02244C08.h"
#include "overlay017/struct_ov17_02245690.h"
#include "overlay017/struct_ov17_02245C60.h"
#include "overlay017/struct_ov17_02245E14.h"
#include "overlay017/struct_ov17_02246F24.h"
#include "overlay017/struct_ov17_02246F24_sub1.h"
#include "overlay017/struct_ov17_022472F8.h"
#include "overlay017/struct_ov17_0224F30C.h"
#include "overlay017/struct_ov17_0224F3D8.h"
#include "overlay017/struct_ov17_022539E4.h"

#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_02094EDC.h"

int ov17_02243C68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243C80(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243C94(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4);
int ov17_02243CDC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243CF4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243D34(SysTask *param0, void *param1);
int ov17_02243EF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243F10(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243F68(SysTask *param0, void *param1);
int ov17_022440C8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_022440E0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224413C(SysTask *param0, void *param1);
int ov17_02244228(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244240(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022442AC(SysTask *param0, void *param1);
int ov17_022443E0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_022443F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022444BC(SysTask *param0, void *param1);
int ov17_02244958(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244970(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02244BB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int contestantID);
void ov17_022449B8(SysTask *param0, void *param1);
int ov17_02244BD4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244BEC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02244BF0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244C08(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02244C68(SysTask *param0, void *param1);
int ov17_02243C98(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243CB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02245DA4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245DBC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
int ov17_02244D20(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244D38(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02244D98(SysTask *param0, void *param1);
int ov17_02244FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02244FD4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245034(SysTask *param0, void *param1);
int ov17_02245124(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_0224513C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_0224519C(SysTask *param0, void *param1);
int ov17_02245510(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245528(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245588(SysTask *param0, void *param1);
int ov17_02245678(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245690(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022456E8(SysTask *param0, void *param1);
int ov17_02245B48(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245B60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245BC8(SysTask *param0, void *param1);
int ov17_02245E00(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245E14(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245E8C(SysTask *param0, void *param1);
int ov17_02245C4C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245C60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02245CA4(SysTask *param0, void *param1);
int ov17_0224595C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02245974(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_022459D4(SysTask *param0, void *param1);
int ov17_02243DB4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);
void ov17_02243DCC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);
void ov17_02243E2C(SysTask *param0, void *param1);

extern const UnkStruct_ov17_022539E4 Unk_ov17_022539E4[22];

void ov17_02243C28(UnkStruct_ov17_02246F24 *param0)
{
    UnkStruct_ov17_02243C28 v0;

    v0.unk_00 = Unk_ov17_022539E4;
    v0.unk_04 = NELEMS(Unk_ov17_022539E4);
    v0.playerContestantID = param0->unk_00->unk_00.playerContestantID;
    v0.unk_08 = param0->unk_00->unk_00.unk_10C;
    v0.isLinkContest = param0->unk_00->isLinkContest;

    ov17_0224F18C(&param0->unk_BF8, &v0);
}

int ov17_02243C68(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_02243C80(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    ov17_0224F26C(&v0->unk_BF8, param2, NULL, 0);
}

void ov17_02243C94(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int param4)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    return;
}

int ov17_02243C98(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3)
{
    UnkStruct_ov17_02246F24 *v0 = param1;
    int v1 = ov17_0224F1F8(&v0->unk_BF8, 0xff, param2, NULL, 0);
    return v1;
}

void ov17_02243CB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02243CDC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243CF4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02243D34(SysTask *param0, void *param1);

int ov17_02243DB4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243DCC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02243E2C(SysTask *param0, void *param1);

int ov17_02243EF8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02243F10(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02243F68(SysTask *param0, void *param1);

int ov17_022440C8(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_022440E0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224413C(SysTask *param0, void *param1);

int ov17_02244228(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244240(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022442AC(SysTask *param0, void *param1);

int ov17_022443E0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_022443F8(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022444BC(SysTask *param0, void *param1);

int ov17_02244958(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244970(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022449B8(SysTask *param0, void *param1);

void ov17_02244BB0(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, UnkStruct_ov17_0224F3D8 *param3, int contestantID);

int ov17_02244BD4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244BEC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02244BF0(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244C08(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02244C68(SysTask *param0, void *param1);

int ov17_02244D20(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244D38(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02244D98(SysTask *param0, void *param1);

int ov17_02244FBC(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02244FD4(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245034(SysTask *param0, void *param1);

int ov17_02245124(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_0224513C(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_0224519C(SysTask *param0, void *param1);

int ov17_02245510(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245528(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245588(SysTask *param0, void *param1);

int ov17_02245678(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245690(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022456E8(SysTask *param0, void *param1);

int ov17_0224595C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245974(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_022459D4(SysTask *param0, void *param1);

int ov17_02245B48(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245B60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245BC8(SysTask *param0, void *param1);

int ov17_02245C4C(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245C60(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245CA4(SysTask *param0, void *param1);

int ov17_02245DA4(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245DBC(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

int ov17_02245E00(UnkStruct_ov17_0224F30C *param0, void *param1, int param2, void *param3);

void ov17_02245E14(UnkStruct_ov17_0224F30C *param0, void *param1, const UnkStruct_ov17_02243C80 *param2, void *param3);

void ov17_02245E8C(SysTask *param0, void *param1);
