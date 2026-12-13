/* ItemUseContext_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "berry_patch_manager.h"
#include "billboard.h"
#include "field/field_system.h"
#include "item_use_functions.h"
#include "struct_decls/map_object.h"
#include "system_flags.h"
#include "terrain_collision_manager.h"
#include "unk_0203C954.h"

int PlayerAvatar_GetFacingDirection(PlayerAvatar *const playerAvatar);
int PlayerAvatar_GetXCoord(PlayerAvatar *const playerAvatar);
int PlayerAvatar_GetZCoord(PlayerAvatar *const playerAvatar);
VarsFlags *Save_VarsFlags_Get(SaveData *saveData);

void ItemUseContext_Init(FieldSystem *fieldSystem, ItemUseContext *param1) {
    MapObject *sp0;
    s32 var_r6;
    s32 var_r7;
    u32 temp_r0;

    param1->fieldSystem = fieldSystem;
    param1->mapHeaderID = (s32) fieldSystem->location->mapHeaderID;
    param1->hasPartner = SystemFlag_CheckHasPartner(Save_VarsFlags_Get(fieldSystem->saveData));
    param1->playerState = (s32) Billboard_GetRotMatrix((Billboard *) fieldSystem->playerAvatar);
    var_r6 = PlayerAvatar_GetXCoord(fieldSystem->playerAvatar);
    var_r7 = PlayerAvatar_GetZCoord(fieldSystem->playerAvatar);
    param1->currTileBehavior = (u16) TerrainCollisionManager_GetTileBehavior(fieldSystem, var_r6, var_r7);
    temp_r0 = (u32) PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar);
    switch (temp_r0) {
    case 0:
        var_r7 -= 1;
        break;
    case 1:
        var_r7 += 1;
        break;
    case 3:
        var_r6 += 1;
        break;
    case 2:
        var_r6 -= 1;
        break;
    }
    param1->facingTileBehavior = (u16) TerrainCollisionManager_GetTileBehavior(fieldSystem, var_r6, var_r7);
    sub_0203C9D4(fieldSystem, &sp0);
    param1->berryPatchFlags = (u16) BerryPatches_GetPatchFlags(fieldSystem, sp0);
    param1->playerAvatar = fieldSystem->playerAvatar;
}
