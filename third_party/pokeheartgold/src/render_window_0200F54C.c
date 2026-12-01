#include "global.h"

#include "constants/heap.h"

#include "struct_defs/resdat_narc_structs.h"

#include "field/field_sprite_manager.h"

#include "bg_window.h"
#include "gf_3d_loader.h"
#include "pokemon_preview.h"
#include "pokemon_types_def.h"
#include "seal_case.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task.h"
#include "systask_environment.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"








void sub_0200F9DC(PokemonPreview *preview);

void sub_0200F54C(SysTask *task, void *data);

void sub_0200F54C(SysTask *task, void *data) {
    PokemonPreview *preview = data;

    switch (preview->state) {
    case PREVIEW_STATE_REMOVE:
        sub_0200F9DC(preview);
        Sprite_DeleteAndFreeResources(preview->managedSprite);
        FieldSpriteManager_ReleaseWithoutResDat(&preview->spriteManager);
        DestroySysTaskAndEnvironment(task);
        return;

    case PREVIEW_STATE_SET_ANIM:
        preview->state = 3;
        Sprite_SetAnimCtrlSeq(preview->managedSprite->sprite, 1);
        break;

    case PREVIEW_STATE_WAIT_ANIM:
        if (Sprite_GetAnimationFrame(preview->managedSprite->sprite) == 6) {
            preview->state = PREVIEW_STATE_WAIT;
        }
        break;
    }

    Sprite_UpdateAnim(preview->managedSprite->sprite, FX32_ONE);
    SpriteList_RenderAndAnimateSprites(preview->spriteManager.spriteList);
}

PokemonPreview *sub_0200F5C4(BgConfig *bgConfig, u8 bgLayer, u8 x, u8 y, enum HeapID heapID);

PokemonPreview *sub_0200F5C4(BgConfig *bgConfig, u8 bgLayer, u8 x, u8 y, enum HeapID heapID) {
    PokemonPreview *preview = SysTask_GetData(CreateSysTaskAndEnvironment(sub_0200F54C, sizeof(PokemonPreview), 0, heapID));

    preview->state = PREVIEW_STATE_WAIT;
    preview->bgConfig = bgConfig;
    preview->bgLayer = bgLayer;
    preview->x = x;
    preview->y = y;
    return preview;
}
