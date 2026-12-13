/* ov80_02236910: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_connectinet.h"
#include "base/dwc_error.h"
#include "base/dwc_nasfunc.h"
#include "comm_manager.h"

#include "../notwin/ov80_02236910.h"

s32 ov04_021DD718(s32 *, u32 *);
s32 ov04_021EB550(void);
s32 ov80_0222E8D8(void *);

s32 ov80_02236910(UnkStruct_ov80_02236910 *arg0)
{
  s32 sp4;
  int new_var2;
  u32 sp0;
  s32 temp_r0;
  s32 new_var;
  new_var = DWC_NASLoginProcess();
  temp_r0 = new_var;
  new_var2 = 0xFFFFB1E0;
  switch (temp_r0)
  {
    case DWC_NASLOGIN_STATE_SUCCESS:
      arg0->unk_2C = 6;
      break;

    case DWC_NASLOGIN_STATE_ERROR:

    case DWC_NASLOGIN_STATE_CANCELED:
      ov80_0222E8D8(arg0);
      new_var = ov04_021DD718(&sp4, &sp0);
      arg0->unk_40 = new_var;
      arg0->unk_44 = sp4;
      DWC_ClearError();
      DWC_CleanupInet();
      switch (sp0)
    {
      case 1:

      case 2:
        if (1)
      {
        arg0->unk_2C = 0x15;
        break;
      }

      case 4:
        ov04_021EB550();
        arg0->unk_2C = 0x15;
        if (sp4)
      {
      }
        break;

      case 6:
        arg0->unk_2C = 0x15;
        break;

      case 7:
        NetworkError_DisplayGTSCriticalError();
        break;

    }

      new_var = 0xFFFF8AD1;
      if ((sp4 < new_var2) && (sp4 >= new_var))
    {
      arg0->unk_2C = 0x15;
    }
      break;

  }

  return 3;
}
