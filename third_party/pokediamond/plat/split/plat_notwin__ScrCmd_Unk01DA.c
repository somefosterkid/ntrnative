/* ScrCmd_Unk01DA: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_tower.h"

#include "../notwin/scrcmd_10.h"

s32 ScrCmd_Unk01DA(UnkStruct_ScrCmd_Unk01DA *arg0)
{
  BattleTower_SetNull(arg0->unk_80 + 0xA8);
  return 0;
}
