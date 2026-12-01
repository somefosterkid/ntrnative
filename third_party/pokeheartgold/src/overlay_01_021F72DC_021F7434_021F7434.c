#include "global.h"

#include "map_object.h"
#include "overlay_01_021F944C.h"

void ov01_021F7434(LocalMapObject *arg0);

void ov01_021F7434(LocalMapObject *arg0) {
    MapObjectBillboardWorkA *work;

    work = (MapObjectBillboardWorkA *)sub_0205F40C(arg0);
    if (ov01_021FA2D4(arg0) != 1) {
        if (work->billboard == NULL) {
            ov01_021F9510(arg0, &work->billboard);
        }
        if (work->billboard != NULL) {
            ov01_021F9630(work->billboard, &work->animState);
            ov01_021FA3E8(arg0, work->billboard);
            MapObject_ClearFlagsBits(arg0, MAPOBJECTFLAG_UNK21);
        }
    }
}

void ov01_021F7478(LocalMapObject *arg0);

void ov01_021F7478(LocalMapObject *object) {
    MapObjectBillboardWorkB *work;

    work = (MapObjectBillboardWorkB *)sub_0205F3E8(object, sizeof(MapObjectBillboardWorkB));
    work->unk_10 = -1;
    ov01_021F9510(object, &work->billboard);
    work->unk_15 = 0;
    work->flags = (u8)(work->flags & ~2);
    work->flags = (u8)(work->flags & ~1);
    if (work->billboard != NULL) {
        sub_0205F484(object);
    }
}

void ov01_021F74B4(LocalMapObject *arg0);

void ov01_021F74B4(LocalMapObject *object) {
    ov01_021F95A8(object, &((MapObjectBillboardWorkB *)sub_0205F40C(object))->billboard);
}

void ov01_021F74C8(LocalMapObject *arg0);

void ov01_021F74C8(LocalMapObject *object) {
    Billboard *billboard;
    MapObjectBillboardWorkB *work;

    work = (MapObjectBillboardWorkB *)sub_0205F40C(object);
    billboard = work->billboard;
    if (billboard != NULL) {
        ov01_021F9610(billboard, &work->animState);
    }
    work->flags = (u8)(work->flags & ~2);
    work->flags = (u8)(work->flags & ~1);
    ov01_021F95A8(object, &work->billboard);
    MapObject_SetFlagsBits(object, MAPOBJECTFLAG_UNK21);
}

#if defined(SDK_PORT) || defined(NONMATCHING)
#include "field_system.h"
#include "follow_mon.h"
#include "overlay_01_022053EC.h"
#include "party.h"
#include "pokemon.h"
#include "script_pokemon_util.h"
#include "unk_02062108.h"

s32 ov01_02205564(LocalMapObject *object);
void ov01_021F8E70(LocalMapObject *object, u32 direction, VecFx32 *vec);
void ov01_02205808(s32, LocalMapObject *, Billboard *);
s32 ov01_0220589C(s32, LocalMapObject *, void *);

void ov01_021F7504(LocalMapObject *arg0) {
    MapObjectBillboardWorkB *work = (MapObjectBillboardWorkB *)sub_0205F40C(arg0);
    FieldSystem *fieldSystem;
    Pokemon *mon;
    u32 species;
    u32 form;
    u8 gender;
    u8 shiny;
    u32 spriteId;
    u32 x;
    u32 z;
    VecFx32 pos;
    VecFx32 facingDelta;
    VecFx32 facing;

    if (!(work->flags & 2) && MapObject_GetID(arg0) == 0xFD) {
        fieldSystem = MapObjectManager_GetFieldSystem(MapObject_GetManager(arg0));
        mon = GetFirstAliveMonInParty_CrashIfNone(SaveArray_Party_Get(fieldSystem->saveData));
        species = GetMonData(mon, MON_DATA_SPECIES, NULL);
        form = GetMonData(mon, MON_DATA_FORM, NULL);
        gender = GetMonGender(mon);
        spriteId = FollowMon_GetSpriteID(species, form, gender);
        shiny = MonIsShiny(mon);
        work->flags |= 2;
        FollowMon_SetObjectParams(arg0, species, form, shiny);
        MapObject_SetSpriteID(arg0, spriteId);
        sub_0205FCD4(arg0);
        MapObject_SetFlagsBits(arg0, MAPOBJECTFLAG_START_MOVEMENT);
        MapObject_CopyPositionVector(arg0, &pos);
        x = MapObject_GetXCoord(arg0);
        pos.x = (x << 16) + 0x8000;
        MapObject_SetPreviousX(arg0, x);
        MapObject_SetPreviousY(arg0, MapObject_GetYCoord(arg0));
        z = MapObject_GetZCoord(arg0);
        pos.z = (z << 16) + 0x8000;
        MapObject_SetPreviousZ(arg0, z);
        MapObject_SetPositionVector(arg0, &pos);
        MapObject_ClearHeldMovement(arg0);
        if (fieldSystem->followMon.species != species || fieldSystem->followMon.form != form || fieldSystem->followMon.shiny != shiny
            || fieldSystem->followMon.gender != gender) {
            FieldSystem_SetFollowerPokeParam(fieldSystem, species, form, shiny, gender);
            MapObject_SetFacingDirectionDirect(arg0, 1);
        }
        FieldSystem_UnkSub108_Set(fieldSystem->unk108, mon, species, GetMonData(mon, MON_DATA_PERSONALITY, NULL));
    }
    if (ov01_021FA2D4(arg0) != 1) {
        if (work->billboard == NULL) {
            ov01_021F9510(arg0, &work->billboard);
        }
        if (work->billboard != NULL) {
            work->flags = (work->flags & ~1) | 1;
            facingDelta.x = 0;
            facingDelta.y = 0;
            facingDelta.z = 0;
            MapObject_CopyFacingVector(arg0, &facing);
            MapObject_GetSpriteID(arg0);
            ov01_021F8E70(arg0, MapObject_GetFacingDirection(arg0), &facingDelta);
            facing.x = facingDelta.x;
            facing.z = facingDelta.z;
            MapObject_SetFacingVector(arg0, &facing);
            if (ov01_02205564(arg0) != 0) {
                ov01_0220589C(1, arg0, work->billboard);
            } else if (ov01_0220553C(arg0) != 0) {
                ov01_02205808(1, arg0, work->billboard);
            }
            ov01_021F9630(work->billboard, &work->animState);
            ov01_021FA3E8(arg0, work->billboard);
            MapObject_ClearFlagsBits(arg0, MAPOBJECTFLAG_UNK21);
            sub_0205F484(arg0);
        }
    }
}
#endif
