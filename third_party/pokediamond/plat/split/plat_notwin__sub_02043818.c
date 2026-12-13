/* sub_02043818: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/moves.h"
#include "save_player.h"
#include "savedata.h"
#include "string_template.h"

#include "../notwin/sub_02043818.h"
#include "dpcall/BufferPoketchAppName.h"

enum Move *GetCurrentPgtData(void *);

void sub_02043818(UnkStruct_sub_02043818 *arg0, s16 *arg1, s16 *arg2)
{
  enum Move *temp_r7;
  temp_r7 = GetCurrentPgtData(arg0->unk_00);
  *arg1 = 0x14C;
  *arg2 = 0x12;
  StringTemplate_SetPlayerName(arg0->unk_04, 0U, SaveData_GetTrainerInfo(arg0->unk_00->unk_0C));
  BufferPoketchAppName(arg0->unk_04, 1U, *temp_r7);
}
