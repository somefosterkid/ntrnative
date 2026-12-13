#include "unk_02069BE0.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/ov5_021F3D00.h"

#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "overworld_anim_manager.h"
#include "player_avatar.h"
#include "terrain_collision_manager.h"
#include "trainer_encounter.h"
#include "unk_020655F4.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s16 unk_04;
    u16 unk_06;
} UnkStruct_02069CA8;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s16 unk_04;
    u16 unk_06;
    MapObject *unk_08;
} UnkStruct_02069F48;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    OverworldAnimManager *unk_04;
} UnkStruct_0206A0BC;

typedef struct {
    u8 unk_00;
    s8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_0206A23C;

typedef struct {
    u32 unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_0206A47C;

int sub_02069CA8(MapObject *mapObj, UnkStruct_02069CA8 *param1);
void sub_02069CD4(MapObject *mapObj, UnkStruct_02069CA8 *param1);
int sub_02069CFC(MapObject *mapObj, UnkStruct_02069CA8 *param1);
void sub_02069D30(MapObject *mapObj, UnkStruct_02069CA8 *param1);
u32 sub_02069D50(MapObject *mapObj);
int sub_02069D8C(MapObject *mapObj);
int sub_02069F48(MapObject *mapObj, UnkStruct_02069F48 *param1);
void sub_02069FC4(MapObject *mapObj, UnkStruct_02069F48 *param1, MapObject *param2);
int sub_02069FE8(MapObject *mapObj, UnkStruct_02069F48 *param1);
int sub_0206A034(MapObject *mapObj, UnkStruct_02069F48 *param1);
static int sub_0206A630(MapObject *mapObj, UnkStruct_0206A47C *param1, int param2);

extern int (*const Unk_020EF8D4[])(MapObject *, UnkStruct_02069CA8 *);
extern int (*const Unk_020EF8EC[])(MapObject *, UnkStruct_02069F48 *);
extern int (*const Unk_020EF8DC[])(MapObject *, UnkStruct_0206A0BC *);

void sub_02069BE0(MapObject *mapObj)
{
    UnkStruct_02069CA8 *v0 = sub_02062A54(mapObj, (sizeof(UnkStruct_02069CA8)));

    sub_02069CA8(mapObj, v0);
    sub_02062A0C(mapObj, 0);
    sub_02062D10(mapObj);
    sub_02062D80(mapObj, 0);
}

void sub_02069C0C(MapObject *mapObj)
{
    UnkStruct_02069CA8 *v0 = sub_02062A78(mapObj);

    if (sub_02069CA8(mapObj, v0) == 0) {
        return;
    }

    sub_02062D80(mapObj, 0);

    while (Unk_020EF8D4[v0->unk_00](mapObj, v0) == 1) {
        (void)0;
    }
}

void sub_02069C44(MapObject *mapObj)
{
    return;
}

int sub_02069C48(MapObject *mapObj, UnkStruct_02069CA8 *param1)
{
    sub_02062D10(mapObj);
    MapObject_SetEndMovementOff(mapObj);

    if (sub_02069CFC(mapObj, param1) == 1) {
        sub_02069D30(mapObj, param1);

        if (sub_02069D8C(mapObj) == 1) {
            sub_02062D04(mapObj);
            param1->unk_00++;
            return TRUE;
        }
    }

    return FALSE;
}

int sub_02069C8C(MapObject *mapObj, UnkStruct_02069CA8 *param1)
{
    if (sub_020658DC(mapObj) == 1) {
        sub_02062D10(mapObj);
        param1->unk_00 = 0;
    }

    return 0;
}

extern int (*const Unk_020EF8D4[2])(MapObject *, UnkStruct_02069CA8 *);

int sub_02069CA8(MapObject *mapObj, UnkStruct_02069CA8 *param1)
{
    const MapObjectManager *v0 = MapObject_MapObjectManager(mapObj);
    MapObject *v1 = MapObjectMan_GetPlayerMapObject(v0);

    if (v1 == NULL) {
        param1->unk_01 = 0;
        return 0;
    }

    if (param1->unk_01 == 0) {
        sub_02069CD4(mapObj, param1);
    }

    return 1;
}

void sub_02069CD4(MapObject *mapObj, UnkStruct_02069CA8 *param1)
{
    FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(fieldSystem);

    param1->unk_01 = 1;
    param1->unk_02 = PlayerAvatar_GetXPos(playerAvatar);
    param1->unk_04 = PlayerAvatar_GetZPos(playerAvatar);
    param1->unk_06 = 0xff;
}

int sub_02069CFC(MapObject *mapObj, UnkStruct_02069CA8 *param1)
{
    FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(fieldSystem);

    if (playerAvatar != NULL) {
        int v2 = PlayerAvatar_GetXPos(playerAvatar);
        int v3 = PlayerAvatar_GetZPos(playerAvatar);

        if ((v2 != param1->unk_02) || (v3 != param1->unk_04)) {
            return 1;
        }
    }

    return 0;
}

void sub_02069D30(MapObject *mapObj, UnkStruct_02069CA8 *param1)
{
    FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(fieldSystem);

    param1->unk_02 = PlayerAvatar_GetXPos(playerAvatar);
    param1->unk_04 = PlayerAvatar_GetZPos(playerAvatar);
}

u32 sub_02069D50(MapObject *mapObj)
{
    u32 v0;
    FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(fieldSystem);

    v0 = PlayerAvatar_GetMovementAction(playerAvatar);

    switch (v0) {
    case 0x58:
        v0 = 0x10;
        break;
    case 0x59:
        v0 = 0x11;
        break;
    case 0x5a:
        v0 = 0x12;
        break;
    case 0x5b:
        v0 = 0x13;
        break;
    }

    return v0;
}

int sub_02069D8C(MapObject *mapObj)
{
    FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(fieldSystem);
    int xCur = MapObject_GetX(mapObj);
    int zCur = MapObject_GetZ(mapObj);
    int xPrev = PlayerAvatar_XPosPrev(playerAvatar);
    int zPrev = PlayerAvatar_ZPosPrev(playerAvatar);

    if (xCur != xPrev || zCur != zPrev) {
        u32 v6 = sub_02069D50(mapObj);
        int dir = GetDirectionBetweenPoints(xCur, zCur, xPrev, zPrev);

        v6 = MovementAction_TurnActionTowardsDir(dir, v6);
        sub_02065668(mapObj, v6);

        return 1;
    }

    return 0;
}

void sub_02069DF4(MapObject *mapObj)
{
    UnkStruct_02069F48 *v0 = sub_02062A54(mapObj, (sizeof(UnkStruct_02069F48)));

    sub_02069F48(mapObj, v0);
    sub_02062A0C(mapObj, 0x0);
    sub_02062D10(mapObj);

    v0->unk_01 = 0;
}

void sub_02069E1C(MapObject *mapObj)
{
    UnkStruct_02069F48 *v0 = sub_02062A78(mapObj);

    if (sub_02069F48(mapObj, v0) == 0) {
        return;
    }

    while (Unk_020EF8EC[v0->unk_00](mapObj, v0) == 1) {
        (void)0;
    }
}

void sub_02069E4C(MapObject *mapObj)
{
    return;
}

void sub_02069E50(MapObject *mapObj)
{
    UnkStruct_02069F48 *v0 = sub_02062A78(mapObj);
    v0->unk_01 = 0;
}

int sub_02069E5C(MapObject *mapObj, UnkStruct_02069F48 *param1)
{
    sub_02062D10(mapObj);
    MapObject_SetEndMovementOff(mapObj);

    if (sub_02069FE8(mapObj, param1) == 1) {
        if (sub_0206A034(mapObj, param1) == 1) {
            sub_02062D04(mapObj);
            param1->unk_00++;
            return 1;
        }
    }

    return 0;
}

int sub_02069E98(MapObject *mapObj, UnkStruct_02069F48 *param1)
{
    if (sub_020658DC(mapObj) == 0) {
        return 0;
    }

    sub_02062D10(mapObj);
    param1->unk_00 = 0;
    return 0;
}

extern int (*const Unk_020EF8EC[2])(MapObject *, UnkStruct_02069F48 *);

MapObject *sub_02069EB8(MapObject *mapObj)
{
    int v0 = 0;
    int v1 = MapObject_GetTrainerType(mapObj);
    enum MapHeaderID mapHeaderID = MapObject_GetMapHeaderID(mapObj);
    u32 v3 = MapObject_GetTrainerID(mapObj);
    const MapObjectManager *mapObjMan = MapObject_MapObjectManager(mapObj);
    MapObject *v5;

    switch (v1) {
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
        while (MapObjectMan_FindObjectWithStatus(mapObjMan, &v5, &v0, (1 << 0)) == 1) {
            if ((mapObj != v5) && (MapObject_GetMapHeaderID(v5) == mapHeaderID)) {
                if (MapObject_GetTrainerID(v5) == v3) {
                    return v5;
                }
            }
        }
    }

    return NULL;
}

int sub_02069F48(MapObject *mapObj, UnkStruct_02069F48 *param1)
{
    int v0;
    enum MapHeaderID v1;
    u32 v2;
    MapObject *v3;
    const MapObjectManager *mapObjMan = MapObject_MapObjectManager(mapObj);

    v0 = 0;
    v1 = MapObject_GetMapHeaderID(mapObj);
    v2 = MapObject_GetTrainerID(mapObj);

    while (MapObjectMan_FindObjectWithStatus(mapObjMan, &v3, &v0, (1 << 0)) == 1) {
        if ((mapObj != v3) && (MapObject_GetMapHeaderID(v3) == v1) && (MapObject_GetTrainerID(v3) == v2)) {
            if (param1->unk_01 == 0) {
                sub_02069FC4(mapObj, param1, v3);
            }

            return 1;
        }
    }

    param1->unk_01 = 0;
    return 0;
}

void sub_02069FC4(MapObject *mapObj, UnkStruct_02069F48 *param1, MapObject *param2)
{
    param1->unk_01 = 1;
    param1->unk_02 = MapObject_GetX(param2);
    param1->unk_04 = MapObject_GetZ(param2);
    param1->unk_06 = 0xff;
    param1->unk_08 = param2;
}

int sub_02069FE8(MapObject *mapObj, UnkStruct_02069F48 *param1);

int sub_0206A034(MapObject *mapObj, UnkStruct_02069F48 *param1);

void sub_0206A0BC(MapObject *mapObj, int param1);

void sub_0206A104(MapObject *mapObj);

void sub_0206A110(MapObject *mapObj);

void sub_0206A11C(MapObject *mapObj);

void sub_0206A128(MapObject *mapObj);

void sub_0206A134(MapObject *mapObj);

void sub_0206A158(MapObject *mapObj);

void sub_0206A168(MapObject *mapObj);

int sub_0206A1AC(MapObject *mapObj, UnkStruct_0206A0BC *param1);

int sub_0206A1DC(MapObject *mapObj, UnkStruct_0206A0BC *param1);

extern int (*const Unk_020EF8DC[2])(MapObject *, UnkStruct_0206A0BC *);

void sub_0206A218(MapObject *mapObj, OverworldAnimManager *param1);

OverworldAnimManager *sub_0206A224(MapObject *mapObj);

void sub_0206A230(MapObject *mapObj);

extern int (*const Unk_020EF918[5])(MapObject *, UnkStruct_0206A23C *);

void sub_0206A23C(MapObject *mapObj, int param1, u32 param2);

void sub_0206A25C(MapObject *mapObj);

void sub_0206A268(MapObject *mapObj);

void sub_0206A274(MapObject *mapObj);

void sub_0206A280(MapObject *mapObj);

void sub_0206A28C(MapObject *mapObj);

void sub_0206A298(MapObject *mapObj);

void sub_0206A2A4(MapObject *mapObj);

void sub_0206A2B0(MapObject *mapObj);

void sub_0206A2BC(MapObject *mapObj);

int sub_0206A2E0(MapObject *mapObj, UnkStruct_0206A23C *param1);

int sub_0206A30C(MapObject *mapObj, UnkStruct_0206A23C *param1);

int sub_0206A324(MapObject *mapObj, UnkStruct_0206A23C *param1);

u32 sub_0206A354(MapObject *mapObj, int param1);

void sub_0206A37C(MapObject *mapObj, int param1, int param2, u32 param3);

int sub_0206A3BC(MapObject *mapObj, UnkStruct_0206A23C *param1);

int sub_0206A454(MapObject *mapObj, UnkStruct_0206A23C *param1);

extern int (*const Unk_020EF918[5])(MapObject *, UnkStruct_0206A23C *);

extern int (*const Unk_020EF90C[3])(MapObject *, UnkStruct_0206A47C *);

void sub_0206A47C(MapObject *mapObj, int param1, int param2);

void sub_0206A490(MapObject *mapObj);

void sub_0206A49C(MapObject *mapObj);

void sub_0206A4A8(MapObject *mapObj);

void sub_0206A4B4(MapObject *mapObj);

void sub_0206A4C0(MapObject *mapObj);

int sub_0206A4E4(MapObject *mapObj, UnkStruct_0206A47C *param1);

int sub_0206A4F8(MapObject *mapObj, UnkStruct_0206A47C *param1);

int sub_0206A50C(MapObject *mapObj, UnkStruct_0206A47C *param1);

extern int (*const Unk_020EF90C[3])(MapObject *, UnkStruct_0206A47C *);

extern const int Unk_020EF92C[4][2];

extern const int Unk_020EF94C[4][2];

extern const int Unk_020EF98C[4][2];

extern const int Unk_020EF9AC[4][2];

extern const int Unk_020EF96C[4][2];

extern const int Unk_020EF9CC[4][2];

extern const int Unk_020EF8E4[2];

BOOL sub_0206A524(FieldSystem *fieldSystem, int param1, int param2, int param3, int param4);

BOOL sub_0206A54C(FieldSystem *fieldSystem, int param1, int param2, int param3, int param4);

int sub_0206A574(MapObject *mapObj, int param1, int param2);

int sub_0206A5A4(MapObject *mapObj, int param1, int param2);

int sub_0206A5D4(MapObject *mapObj, int param1, int param2);

u32 sub_0206A60C(MapObject *mapObj, int *param1, int param2);

int sub_0206A630(MapObject *mapObj, UnkStruct_0206A47C *param1, int param2);
