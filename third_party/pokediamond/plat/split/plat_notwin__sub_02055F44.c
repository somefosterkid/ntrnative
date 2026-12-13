/* sub_02055F44: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/fs/file.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "struct_decls/map_object.h"

u32 MapObject_GetNextFacingDirection(MapObject *);
s32 PlayerAvatar_GetPlayerSaveDataUnk0(PlayerAvatar *);
s32 PlayerAvatar_SetFlag0(PlayerAvatar *, s32);
s32 PlayerAvatar_SetFlag7(PlayerAvatar *, s32);
s32 sub_02056B5C(PlayerAvatar *, MapObject *, s32);

s32 sub_02055F44(PlayerAvatar *playerAvatar, s32 dir) {
    MapObject *temp_r4;

    temp_r4 = PlayerAvatar_GetMapObject(playerAvatar);
    MapObject_GetNextFacingDirection(temp_r4);
    if (PlayerAvatar_GetPlayerSaveDataUnk0(playerAvatar) == 1) {
        Sound_PlayEffect(0x656U);
        sub_02056B5C(playerAvatar, temp_r4, 0x5E);
    } else {
        sub_02056B5C(playerAvatar, temp_r4, 0x5C);
    }
    PlayerAvatar_SetFlag0(playerAvatar, 1);
    PlayerAvatar_SetFlag7(playerAvatar, 1);
    return 1;
}
