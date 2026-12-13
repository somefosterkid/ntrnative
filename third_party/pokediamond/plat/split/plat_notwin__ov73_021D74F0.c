/* ov73_021D74F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "game_options.h"
#include "heap.h"
#include "overlay_manager.h"
#include "sound.h"
#include "system.h"
#include "vram_transfer.h"

#include "../notwin/ov73_021D74F0.h"

void ov73_021D74E0(void *);
s32 ov73_021D8DF4(void *, s32);
void Main_SetVBlankIntrCB(Callback cb, void *data);
int Options_GetFrame(const Options *options);
u8 Options_GetTextFrameDelay(const Options *options);
void *OverlayManager_CreateAndGetData(ApplicationManager *appMan, u32 size, enum HeapID heapID);
void *OverlayManager_GetField18(ApplicationManager *appMan);

s32 ov73_021D74F0(ApplicationManager *appMan, s32 *param1)
{
  UnkStruct_ov73_021D74F0 *temp_r4;
  s32 var_r1;
  struct UnkStruct_ov73_021D74F0_2 *new_var;
  UnkStruct_ov73_021D74F0_1 *temp_r0;
  int new_var2;
  temp_r4 = OverlayManager_GetField18(appMan);
  Heap_Create(HEAP_ID_MAIN, HEAP_ID_56, 0x20000U);
  temp_r0 = OverlayManager_CreateAndGetData(appMan, 0x15E8U, HEAP_ID_56);
  memset(temp_r0, 0, 0x15E8U);
  temp_r4->unk_18 = temp_r0;
  temp_r0->unk_00 = 0x38;
  VramTransfer_New(0x10U, HEAP_ID_56);
  if ((1 == ((u8) temp_r4->unk_06)) != 0)
  {
    var_r1 = 1;
  }
  else
  {
    var_r1 = 0;
  }
  temp_r0->unk_1428 = var_r1;
  ov73_021D8DF4(temp_r0, temp_r4->unk_10->unk_10);
  new_var = temp_r4->unk_10;
  new_var2 = Options_GetFrame(new_var->unk_18);
  temp_r0->unk_24 = new_var2;
  temp_r0->unk_28 = (s32) Options_GetTextFrameDelay(temp_r4->unk_10->unk_18);
  temp_r0->unk_2B8 = 1;
  Main_SetVBlankIntrCB(ov73_021D74E0, temp_r4);
  DisableHBlank();
  Sound_SetSceneAndPlayBGM(0xCU, 0x49FU, 1);
  return 1;
}
