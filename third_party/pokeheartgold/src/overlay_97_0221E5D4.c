#include "global.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "constants/heap.h"
#include "overlay_97_reception.h"
#include "unk_020932E0.h"
#include "pokeathlon/pokeathlon.h"

void ov97_0221E98C(Ov97Reception *, PokeathlonReceptionLink *);

void ov97_0221F010(Ov97CourseSubScreen *);


u32 ov97_0221E5D4(OverlayManager *param_1, int *unused1);

u32 ov97_0221E5D4(OverlayManager *param_1, int *unused1) {
  Ov97Reception *pvVar1;
  s32 iVar2;
  BOOL BVar3;
  PokeathlonReceptionLink *pvVar4;
  
  pvVar1 = OverlayManager_GetData(param_1);
  switch(pvVar1->unk_4) {
  case 0:
    pvVar1->unk_4 = 1;
    break;
  case 1:
    BeginNormalPaletteFade
              (FADE_BOTH_SCREENS,FADE_TYPE_BRIGHTNESS_IN,FADE_TYPE_BRIGHTNESS_IN,0,6,1,
               HEAP_ID_POKEATHLON);
    pvVar1->unk_4 = 2;
    break;
  case 2:
    BVar3 = IsPaletteFadeFinished();
    if (BVar3 != 0) {
      pvVar1->unk_4 = 3;
    }
    break;
  case 3:
    iVar2 = sub_020935E0(pvVar1->unk_8);
    if (iVar2 == 2) {
      pvVar1->unk_28 = 0;
      pvVar1->unk_4 = 4;
    }
    else if (iVar2 == 3) {
      pvVar1->unk_28 = 1;
      pvVar1->unk_4 = 4;
    }
    break;
  case 4:
    BeginNormalPaletteFade
              (FADE_BOTH_SCREENS,FADE_TYPE_BRIGHTNESS_OUT,FADE_TYPE_BRIGHTNESS_OUT,0,6,1,
               HEAP_ID_POKEATHLON);
    pvVar1->unk_4 = 5;
    break;
  case 5:
    BVar3 = IsPaletteFadeFinished();
    if (BVar3 != 0) {
      pvVar4 = OverlayManager_GetArgs(param_1);
      ov97_0221E98C(pvVar1,pvVar4);
      return 1;
    }
  }
  sub_02093A40(pvVar1->unk_8);
  ov97_0221F010(pvVar1->unk_C);
  return 0;
}
