#ifndef POKEHEARTGOLD_OVERLAY_97_RECEPTION_H
#define POKEHEARTGOLD_OVERLAY_97_RECEPTION_H

#include "bg_window.h"
#include "overlay_97_course_sub_screen.h"
#include "save.h"

typedef struct Ov97ReceptionSel {
    s32 box;
    s32 slot;
} Ov97ReceptionSel;

// Ov97Reception: overlay 97 reception screen state (OverlayManager data), DS size 0x34.
// Passed as the callback argument of sub_02093440, so ov97_0221EC14 reads it too.
typedef struct Ov97Reception {
    BgConfig *unk_0;
    s32 unk_4;
    void *unk_8;
    Ov97CourseSubScreen *unk_C;
    Ov97ReceptionSel unk_10[3];
    s32 unk_28;
    SaveData *unk_2C;
    s32 unk_30;
} Ov97Reception;

#endif
