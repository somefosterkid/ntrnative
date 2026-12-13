/* ov56_02214120: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "comm_manager.h"
#include "gts_application/application.h"
#include "sound.h"
#include "sprite.h"
#include "system.h"

#include "../notwin/ov56_02214120.h"

s32 NintendoWFC_GetHostFriendIdx(void);
s32 NintendoWFC_IsPlayerSpeaking(void);
s32 ov56_02213C08(void);
s32 ov56_02215EA4(void *, s32, s32);
s32 ov56_022160E4(void *, s32);
s32 sub_02033128(void);
s32 sub_02033250(void);

s32 ov56_02214120(UnkStruct_ov56_02214120 *arg0, s32 arg1) {
    ov56_02213C08();
    Sprite_SetDrawFlag(arg0->unk_338, 0);
    Sprite_SetDrawFlag(arg0->unk_334, 0);
    if (CommManager_GetMatchmakingState() == 5) {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xB, 0);
        arg0->unk_3B0 = 0x1B;
    } else if (CommManager_GetMatchmakingState() == 3) {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xE, 0);
        arg0->unk_3B0 = 0x1B;
    } else if ((CommManager_GetMatchmakingState() == 4) || (sub_02033128() != 0)) {
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        ov56_02215EA4(arg0, 0xF, 0);
        arg0->unk_3B0 = 0x1B;
    } else if (sub_02033250() != 0) {
        Sound_AdjustVolumeForVoiceChat((s32) arg0);
    } else if (3 & gSystem.pressedKeys) {
        ov56_02215EA4(arg0, 0x10, 0);
        arg0->unk_3B0 = 0x19;
    } else if (NintendoWFC_IsPlayerSpeaking() != 0) {
        GTSApplication_SetSpritePosition(arg0->unk_338, 0x20, 0xB0);
        Sprite_SetDrawFlag(arg0->unk_338, 1);
    } else {
        GTSApplication_SetSpritePosition(arg0->unk_334, 0x20, 0xB0);
        Sprite_SetDrawFlag(arg0->unk_334, 1);
    }
    return arg1;
}
