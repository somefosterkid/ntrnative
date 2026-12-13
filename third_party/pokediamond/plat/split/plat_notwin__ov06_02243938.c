/* ov06_02243938: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "party.h"
#include "savedata.h"
#include "struct_defs/battle_tower.h"
#include "struct_defs/pokemon.h"
#include "tv_segment.h"

void ov06_02243938(BattleTower *battleTower, SaveData *saveData, u16 streak)
{
  int new_var4;
  Party *temp_r0_2;
  int new_var2;
  Pokemon *new_var;
  s32 new_var3;
  u8 temp_r0;
  int new_var5;
  temp_r0 = battleTower->challengeMode;
  new_var5 = 1;
  if ((temp_r0 == 0) || (temp_r0 == new_var5))
  {
    temp_r0_2 = SaveData_GetParty((SaveData *) saveData->fullSaveRequired);
    if (battleTower->challengeMode == (new_var2 = 0))
    {
      new_var = Party_GetPokemonBySlotIndex(temp_r0_2, new_var3 = (s32) battleTower->partySlots[0]);
      TVSegment_Save_BattleTowerMaster(saveData, (u32) streak, new_var, new_var5);
      return;
    }
    new_var4 = new_var2;
    TVSegment_Save_BattleTowerMaster(saveData, (u32) streak, Party_GetPokemonBySlotIndex(temp_r0_2, (s32) battleTower->partySlots[new_var4]), 0);
  }
}
