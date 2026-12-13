/* ov82_0222E708: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_connectinet.h"
#include "base/dwc_error.h"
#include "base/dwc_nasfunc.h"
#include "comm_manager.h"

#include "../notwin/ov82_0222E67C.h"

s32 ov04_021DD718(s32 *, u32 *);
s32 ov04_021EB550(void);
s32 ov82_0222F724(void *);

s32 ov82_0222E708(UnkStruct_ov82_0222E708 *arg0)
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
      arg0->unk_1C = 6;
      break;

    case DWC_NASLOGIN_STATE_ERROR:

    case DWC_NASLOGIN_STATE_CANCELED:
      ov82_0222F724(arg0);
      new_var = ov04_021DD718(&sp4, &sp0);
      arg0->unk_EB8 = new_var;
      arg0->unk_EBC = sp4;
      DWC_ClearError();
      DWC_CleanupInet();
      switch (sp0)
    {
      case 1:

      case 2:
        if (1)
      {
        arg0->unk_1C = 0x35;
        break;
      }

      case 4:
        ov04_021EB550();
        arg0->unk_1C = 0x35;
        if (sp4)
      {
      }
        break;

      case 6:
        arg0->unk_1C = 0x35;
        break;

      case 7:
        NetworkError_DisplayGTSCriticalError();
        break;

    }

      new_var = 0xFFFF8AD1;
      if ((sp4 < new_var2) && (sp4 >= new_var))
    {
      arg0->unk_1C = 0x35;
    }
      break;

  }

  return 3;
}
