/* CanUseExplorerKit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "map_header_data.h"
#include "map_tile_behavior.h"
#include "player_avatar.h"
#include "savedata.h"

#include "../notwin/sub_0205D170.h"

typedef struct SaveVarsFlags SaveVarsFlags;
typedef struct UnkStruct_CanUseExplorerKit {
    u32 mapId;
    u8 unk_04[0xA];
    u16 unk_0E;
    u8 unk_10[4];
    PlayerAvatar *playerAvatar;
    UnkStruct_CanUseExplorerKit_sub *fieldSystem;
} UnkStruct_CanUseExplorerKit;
u16 MapHeader_GetMapSec(u32 mapno);
BOOL MapHeader_MapIsOnMainMatrix(u32 mapno);
BOOL PlayerAvatar_CheckBikeStateLocked(PlayerAvatar *avatar);
SaveVarsFlags *Save_VarsFlags_Get(SaveData *saveData);
BOOL Save_VarsFlags_CheckSafariSysFlag(SaveVarsFlags *state);
BOOL Save_VarsFlags_CheckPalParkSysFlag(SaveVarsFlags *state);
s32 PlayerAvatar_GetState(PlayerAvatar *avatar);
BOOL TileBehavior_IsBridge(u8 behavior);
u32 PlayerAvatar_GetXCoord(PlayerAvatar *avatar);
u32 PlayerAvatar_GetZCoord(PlayerAvatar *avatar);

u32 CanUseExplorerKit(UnkStruct_CanUseExplorerKit *arg0)
{
    u16 x;
    u16 z;

    if (MapHeader_GetMapSec(arg0->mapId) == 0) {
        return 0xFFFFFFFF;
    }
    if (MapHeader_MapIsOnMainMatrix(arg0->mapId) == 0) {
        return 0xFFFFFFFF;
    }
    if (PlayerAvatar_CheckBikeStateLocked(arg0->playerAvatar) == 1) {
        return 0xFFFFFFFF;
    }
    if (Save_VarsFlags_CheckSafariSysFlag(Save_VarsFlags_Get(arg0->fieldSystem->saveData)) == 1 || Save_VarsFlags_CheckPalParkSysFlag(Save_VarsFlags_Get(arg0->fieldSystem->saveData)) == 1) {
        return 0xFFFFFFFF;
    }
    if (PlayerAvatar_GetState(arg0->playerAvatar) == 2) {
        return 0xFFFFFFFF;
    }
    if (TileBehavior_IsBridge(arg0->unk_0E) == 1) {
        return 0xFFFFFFFF;
    }
    x = PlayerAvatar_GetXCoord(arg0->fieldSystem->playerAvatar);
    z = PlayerAvatar_GetZCoord(arg0->fieldSystem->playerAvatar);
    if (MapHeaderData_IsPosFreeOfObjectEvents((FieldSystem *)arg0->fieldSystem, x, z) == 0) {
        return 0xFFFFFFFF;
    }
    return 0;
}
