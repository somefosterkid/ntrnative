#include "global.h"

#include "sound_02004A44.h"

BOOL sub_02004EB4(u16 arg0);

BOOL sub_02004EB4(u16 seqNo) {
    return Sound_SetSceneAndPlayBGM(4U, seqNo, 1);
}
