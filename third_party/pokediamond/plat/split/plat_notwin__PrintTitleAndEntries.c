/* PrintTitleAndEntries: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "global/pm_version.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

#include "../notwin/ov60_021D7D18.h"

s32 PrintEntryChoices(void *, u16);

void PrintTitleAndEntries(UnkStruct_PrintTitleAndEntries *arg0)
{
  u16 var_r4;
  String *temp_r0;
  u16 var_r4_2;
  temp_r0 = String_Init(0x28U, arg0->unk_00);
  MessageLoader_GetString(arg0->unk_20, 0U, temp_r0);
  Text_AddPrinterWithParamsAndColor(&arg0->unk_2C, 0U, temp_r0, 2U, 2U, 0U, 0x10200U, (void *) 0);
  String_Clear(temp_r0);
  MessageLoader_GetString(arg0->unk_20, gGameVersion - 9, temp_r0);
  Text_AddPrinterWithParamsAndColor(&arg0->unk_4C, 1U, temp_r0, 4U, 0U, 0U, 0x1020FU, (void *) 0);
  var_r4 = 0;
  do
  {
    String_Clear(temp_r0);
    MessageLoader_GetString(arg0->unk_20, var_r4 + 3, temp_r0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_3C, 0U, temp_r0, 4U, var_r4 * 0x10, 0xFFU, 0x1020FU, (void *) 0);
    var_r4 += 1;
  }
  while (((u32) var_r4) < 7U);
  var_r4_2 = 0;
  do
  {
    PrintEntryChoices(arg0, var_r4_2);
    var_r4_2 += 1;
  }
  while (((u32) var_r4_2) < 7U);
  Window_CopyToVRAM(&arg0->unk_2C);
  Window_CopyToVRAM(&arg0->unk_3C);
  Window_CopyToVRAM(&arg0->unk_4C);
  String_Free(temp_r0);
}
