#include <nitro.h>
#include <string.h>

#include "generated/object_events_gfx.h"

#include "struct_decls/map_object.h"

#include "overlay005/field_effect_manager.h"
#include "overlay005/object_event_gfx_data.h"
#include "overlay005/ov5_021ECA70.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/ov5_021F10E8.h"
#include "overlay005/ov5_021F23D0.h"
#include "overlay005/struct_ov5_021ED01C.h"

#include "billboard.h"
#include "map_object.h"
#include "math_util.h"
#include "overworld_anim_manager.h"

typedef struct {
    s16 unk_00;
    s8 unk_02;
    s8 unk_03;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
} UnkStruct_ov5_021EB2EC;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    s8 unk_03;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
} UnkStruct_ov5_021EB7F8;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03_0 : 1;
    u8 unk_03_1 : 7;
    Billboard *unk_04;
    UnkStruct_ov5_021ED01C unk_08;
} UnkStruct_ov5_021EBA0C;

#include "../../include/constants/sprites.h"

typedef struct UnkStruct_ov05_021F0880 {
    s16 unk_00;
    s16 unk_02;
    int unk_04;
    Billboard *unk_08;
} UnkStruct_ov05_021F0880;

Billboard *ov05_021F0514(MapObject *mapObj)
{
    int v0 = MapObject_GetGraphicsID(mapObj);

    switch (v0) {
    case SPRITE_HERO:
    case SPRITE_CYCLEHERO:
    case SPRITE_HEROINE:
    case SPRITE_CYCLEHEROINE:
    case SPRITE_SPHERO:
    case SPRITE_SPHEROINE:
    case SPRITE_SWIMHERO:
    case SPRITE_SWIMHEROINE:
    case SPRITE_WATERHERO:
    case SPRITE_WATERHEROINE:
    case SPRITE_CONTESTHERO:
    case SPRITE_CONT_HEROINE:
    case SPRITE_FISHINGHERO:
    case SPRITE_FISH_HEROINE:
    case SPRITE_POKEHERO:
    case SPRITE_POKEHEROINE:
    case SPRITE_SAVEHERO:
    case SPRITE_SAVEHEROINE:
    case SPRITE_BANZAIHERO:
    case SPRITE_BANZAIHEROINE: {
        UnkStruct_ov5_021EBA0C *v1;

        v1 = sub_02062AF0(mapObj);
        return v1->unk_04;
    }
    case SPRITE_KOIKING: {
        UnkStruct_ov5_021EB7F8 *v2;

        v2 = sub_02062AF0(mapObj);
        return v2->unk_04;
    }
    case SPRITE_SPPOKE1:
    case SPRITE_SPPOKE2:
    case SPRITE_SPPOKE3: {
        return ov5_021ECB80(mapObj);
    }
    }

    {
        UnkStruct_ov05_021F0880 *v5;

        v5 = sub_02062AF0(mapObj);
        return v5->unk_08;
    }
}
