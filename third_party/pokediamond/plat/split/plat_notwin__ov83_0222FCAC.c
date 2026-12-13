/* ov83_0222FCAC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "main_menu/main_menu_util.h"
#include "sound_playback.h"

#include "../notwin/ov83_0222FCAC.h"

void ov83_0222FCAC(UnkStruct_ov83_0222FCAC *arg0) {
    if (arg0->unk_2990 == 1) {
        arg0->unk_298C = 0;
    }
    if ((u32) (MainMenuUtil_SaveState() - 2) <= 1U) {
        Sound_PlayEffect(0x61BU);
        arg0->unk_298C = 0;
    }
}
