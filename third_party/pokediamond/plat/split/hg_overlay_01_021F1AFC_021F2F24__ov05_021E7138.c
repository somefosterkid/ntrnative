#include "global.h"

#include "field_types_def.h"
#include "map_object.h"
#include "overlay_01_021F1AFC.h"
#include "player_avatar.h"
#include "constants/heap.h"
#include "error_handling.h"
#include "field_system.h"
#include "heap.h"
#include "overlay_01.h"
#include "sys_task.h"
#include "sys_task_api.h"


void ov01_021F3030(SysTask *task, void *data);

s32 ov01_021F1B38(PlayerAvatar *);
s32 ov01_021F1C30(PlayerAvatar *);

void ov01_021F2F24(PlayerAvatar *playerAvatar) {
    LocalMapObject *object;
    BOOL BVar1;
    s32 sVar2;
    u32 uVar3;

    object = PlayerAvatar_GetMapObject(playerAvatar);
    BVar1 = sub_0205F73C(object);
    if (((BVar1 != 0) && (sVar2 = PlayerAvatar_GetState(playerAvatar), sVar2 == 0)) && (uVar3 = MapObject_GetSpriteID(object), uVar3 == 0xc4 || (uVar3 == 0xc5))) {
        uVar3 = PlayerAvatar_GetTransitionFlags(playerAvatar);
        Field_PlayerAvatar_OrrTransitionFlags(playerAvatar, 1);
        Field_PlayerAvatar_ApplyTransitionFlags(playerAvatar);
        Field_PlayerAvatar_OrrTransitionFlags(playerAvatar, uVar3);
    }
    return;
}

SysTask *Field_PlayerMovementSavingSet(FieldSystem *fieldSystem);

void Field_PlayerMovementSavingClear(SysTask *task);
