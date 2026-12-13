#include "unk_0206450C.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"

#include "map_object.h"
#include "map_object_move.h"
#include "math_util.h"
#include "player_avatar.h"
#include "player_move.h"
#include "trainer_encounter.h"
#include "unk_020655F4.h"

typedef struct {
    int unk_00;
    const int *unk_04;
} UnkStruct_020EEB08;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_020647A0;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_02065550;

typedef struct {
    u16 unk_00;
    s16 unk_02;
    int unk_04;
} UnkStruct_0206450C;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    int unk_04;
    int unk_08;
    int unk_0C;
} UnkStruct_02064668;

typedef struct {
    int unk_00;
    int unk_04;
} UnkStruct_020648F4;

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    s8 unk_03;
    int unk_04;
} UnkStruct_0206496C;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    UnkStruct_02065550 unk_04;
} UnkStruct_02064C28;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    int unk_04;
    UnkStruct_02065550 unk_08;
} UnkStruct_02064D98;

typedef struct {
    u8 unk_00;
    s8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    UnkStruct_02065550 unk_08;
} UnkStruct_0206502C;

void sub_0206450C(MapObject *mapObj, int param1);
void sub_02064668(MapObject *mapObj, int param1, int param2, int param3);
int sub_020652EC(const int *param0, int param1);
int sub_0206530C(const int *param0, int param1);
int sub_02065330(int param0, int param1);
const int *sub_02065358(int param0);
int sub_0206537C(MapObject *mapObj);
int sub_02065448(MapObject *mapObj, int param1, int param2);
void sub_020647A0(MapObject *mapObj, UnkStruct_020647A0 *param1);
int sub_0206489C(MapObject *mapObj, int param1);
void sub_020648F4(MapObject *mapObj, int param1);
void sub_0206496C(MapObject *mapObj, int param1);
void sub_02064D98(MapObject *mapObj, int param1, int param2, int param3);
void sub_0206502C(MapObject *mapObj, int param1, int param2, int param3);
int sub_0206553C(MapObject *mapObj);
void sub_02065550(MapObject *mapObj, UnkStruct_02065550 *param1);
void sub_02065568(MapObject *mapObj, UnkStruct_02065550 *param1);
void sub_020655E4(MapObject *mapObj, UnkStruct_02065550 *param1);

extern int (*const Unk_020EE900[])(MapObject *, UnkStruct_0206496C *);
extern int (*const Unk_020EE870[])(MapObject *, UnkStruct_0206496C *);
extern int (*const Unk_020EE814[])(MapObject *, UnkStruct_02064C28 *);
extern int (*const Unk_020EE7AC[])(MapObject *, UnkStruct_02064D98 *);
extern int (*const Unk_020EE820[])(MapObject *, UnkStruct_0206502C *);
extern const int Unk_020EEAB0[2][4];
extern const int Unk_020EEA88[];
extern const int Unk_020EEA9C[];
extern const int Unk_020EE7B4[];
extern const int Unk_020EE7D8[];
extern const int Unk_020EE7C0[];
extern const int Unk_020EE7E4[];
extern const int Unk_020EE9A0[];
extern const int Unk_020EE960[];
extern const int Unk_020EE970[];
extern const int Unk_020EE990[];
extern const int Unk_020EE808[];
extern const int Unk_020EE7FC[];
extern const int Unk_020EEA10[];
extern const int Unk_020EE7F0[];
extern const int Unk_020EE7CC[];
extern const int Unk_020EE910[];
extern const int Unk_020EE8A0[];
extern const int Unk_020EE8E0[];
extern const int Unk_020EE8F0[];
extern const int Unk_020EE8D0[];
extern const int Unk_020EE8C0[];
extern const int Unk_020EE880[];
extern const int Unk_020EE9F0[];
extern const int Unk_020EE920[];
extern const int Unk_020EE930[];
extern const int Unk_020EE980[];
extern const int Unk_020EE9B0[];
extern const int Unk_020EE940[];
extern const int Unk_020EE840[];
extern const int Unk_020EE830[];
extern const int Unk_020EE9E0[];
extern const int Unk_020EE890[];
extern const int Unk_020EEA00[];
extern const int Unk_020EE950[];
extern const int Unk_020EE9C0[];
extern const int Unk_020EE850[];
extern const int Unk_020EE860[];
extern const int Unk_020EE8B0[];
extern const int Unk_020EE9D0[];
extern const UnkStruct_020EEB08 Unk_020EEB08[40];
extern const int Unk_020EEAD0[];

void sub_0206450C(MapObject *mapObj, int param1);

void sub_0206453C(MapObject *mapObj);

void sub_02064548(MapObject *mapObj);

void sub_02064554(MapObject *mapObj);

void sub_02064560(MapObject *mapObj);

void sub_0206456C(MapObject *mapObj);

void sub_02064578(MapObject *mapObj);

void sub_02064584(MapObject *mapObj);

void sub_02064590(MapObject *mapObj);

void sub_0206459C(MapObject *mapObj);

void sub_020645A8(MapObject *mapObj);

void sub_020645B4(MapObject *mapObj);

void sub_020645C0(MapObject *mapObj);

void sub_02064624(MapObject *mapObj);

void sub_02064628(MapObject *mapObj);

void sub_02064638(MapObject *mapObj);

void sub_02064648(MapObject *mapObj);

void sub_02064658(MapObject *mapObj);

void sub_02064668(MapObject *mapObj, int param1, int param2, int param3);

void sub_02064690(MapObject *mapObj);

void sub_020647A0(MapObject *mapObj, UnkStruct_020647A0 *param1)
{
    int v0, v1, v2, v3, v4;

    v1 = MapObject_GetXInitial(mapObj);
    v2 = MapObject_GetZInitial(mapObj);
    v3 = MapObject_GetMovementRangeX(mapObj);
    v4 = MapObject_GetMovementRangeZ(mapObj);
    v0 = MapObject_GetMovementType(mapObj);

    switch (v0) {
    case 0x6:
        param1->unk_00 = v1 - v3;
        param1->unk_08 = v1;
        param1->unk_04 = v2 - v4;
        param1->unk_0C = v2;
        break;
    case 0x7:
        param1->unk_00 = v1;
        param1->unk_08 = v1 + v3;
        param1->unk_04 = v2 - v4;
        param1->unk_0C = v2;
        break;
    case 0x8:
        param1->unk_00 = v1 - v3;
        param1->unk_08 = v1;
        param1->unk_04 = v2;
        param1->unk_0C = v2 + v4;
        break;
    case 0x9:
        param1->unk_00 = v1;
        param1->unk_08 = v1 + v3;
        param1->unk_04 = v2;
        param1->unk_0C = v2 + v4;
        break;
    case 0xa:
        param1->unk_00 = v1 - v3;
        param1->unk_08 = v1;
        param1->unk_04 = v2 - v4;
        param1->unk_0C = v2 + v4;
        break;
    case 0xb:
        param1->unk_00 = v1;
        param1->unk_08 = v1 + v3;
        param1->unk_04 = v2 - v4;
        param1->unk_0C = v2 + v4;
        break;
    case 0xc:
        param1->unk_00 = v1 - v3;
        param1->unk_08 = v1 + v3;
        param1->unk_04 = v2 - v4;
        param1->unk_0C = v2;
        break;
    case 0xd:
        param1->unk_00 = v1 - v3;
        param1->unk_08 = v1 + v3;
        param1->unk_04 = v2;
        param1->unk_0C = v2 + v4;
        break;
    default:
        GF_ASSERT(FALSE);
    }
}

int sub_0206489C(MapObject *mapObj, int param1)
{
    int v0, v1;
    UnkStruct_020647A0 v2;

    sub_020647A0(mapObj, &v2);

    v0 = MapObject_GetX(mapObj) + MapObject_GetDxFromDir(param1);
    v1 = MapObject_GetZ(mapObj) + MapObject_GetDzFromDir(param1);

    if ((v2.unk_00 > v0) || (v2.unk_08 < v0)) {
        return 0;
    }

    if ((v2.unk_04 > v1) || (v2.unk_0C < v1)) {
        return 0;
    }

    return 1;
}

void sub_020648F4(MapObject *mapObj, int param1)
{
    UnkStruct_020648F4 *v0 = sub_02062A54(mapObj, (sizeof(UnkStruct_020648F4)));
    v0->unk_00 = param1;

    sub_02062A0C(mapObj, 0x0);
    sub_02062D10(mapObj);
    MapObject_UpdateCoords(mapObj);
}

void sub_02064918(MapObject *mapObj)
{
    UnkStruct_020648F4 *v0 = sub_02062A78(mapObj);

    switch (v0->unk_04) {
    case 0:
        MapObject_TryFace(mapObj, v0->unk_00);
        v0->unk_04++;
        break;
    case 1:
        break;
    }
}

void sub_0206493C(MapObject *mapObj)
{
    sub_020648F4(mapObj, 0);
}

void sub_02064948(MapObject *mapObj)
{
    sub_020648F4(mapObj, 1);
}

void sub_02064954(MapObject *mapObj)
{
    sub_020648F4(mapObj, 2);
}

void sub_02064960(MapObject *mapObj)
{
    sub_020648F4(mapObj, 3);
}

void sub_0206496C(MapObject *mapObj, int param1)
{
    UnkStruct_0206496C *v0 = sub_02062A54(mapObj, (sizeof(UnkStruct_0206496C)));
    v0->unk_00 = param1;

    sub_02062A0C(mapObj, 0x0);
    sub_02062D10(mapObj);
    MapObject_UpdateCoords(mapObj);
}

void sub_02064990(MapObject *mapObj)
{
    sub_0206496C(mapObj, 2);
}

void sub_0206499C(MapObject *mapObj)
{
    sub_0206496C(mapObj, 3);
}

void sub_020649A8(MapObject *mapObj)
{
    UnkStruct_0206496C *v0 = sub_02062A78(mapObj);

    while (Unk_020EE900[v0->unk_02](mapObj, v0) == 1) {
        (void)0;
    }
}

int sub_020649CC(MapObject *mapObj, UnkStruct_0206496C *param1)
{
    int v0 = sub_02065448(mapObj, 38, -1);

    if (v0 == -1) {
        v0 = MapObject_GetFacingDir(mapObj);
    }

    v0 = MovementAction_TurnActionTowardsDir(v0, MOVEMENT_ACTION_FACE_NORTH);
    sub_02065668(mapObj, v0);
    param1->unk_02 = 1;

    return 1;
}

int sub_02064A00(MapObject *mapObj, UnkStruct_0206496C *param1)
{
    if (sub_020658DC(mapObj) == 0) {
        return 0;
    }

    param1->unk_04 = 0;
    param1->unk_02 = 2;

    return 1;
}

int sub_02064A1C(MapObject *mapObj, UnkStruct_0206496C *param1)
{
    if (param1->unk_04) {
        if (sub_02065448(mapObj, 38, -1) != -1) {
            param1->unk_02 = 0;
            return 1;
        }
    }

    param1->unk_04++;

    if (param1->unk_04 < 24) {
        return 0;
    }

    param1->unk_02 = 3;
    return 1;
}

int sub_02064A58(MapObject *mapObj, UnkStruct_0206496C *param1);

extern int (*const Unk_020EE900[4])(MapObject *, UnkStruct_0206496C *);

void sub_02064AF0(MapObject *mapObj);

void sub_02064AFC(MapObject *mapObj);

int sub_02064B20(MapObject *mapObj, UnkStruct_0206496C *param1);

int sub_02064B40(MapObject *mapObj, UnkStruct_0206496C *param1);

int sub_02064B5C(MapObject *mapObj, UnkStruct_0206496C *param1);

int sub_02064B74(MapObject *mapObj, UnkStruct_0206496C *param1);

extern int (*const Unk_020EE870[4])(MapObject *, UnkStruct_0206496C *);

void sub_02064C28(MapObject *mapObj);

void sub_02064C48(MapObject *mapObj);

int sub_02064C6C(MapObject *mapObj, UnkStruct_02064C28 *param1);

int sub_02064CA8(MapObject *mapObj, UnkStruct_02064C28 *param1);

int sub_02064D68(MapObject *mapObj, UnkStruct_02064C28 *param1);

extern int (*const Unk_020EE814[3])(MapObject *, UnkStruct_02064C28 *);

void sub_02064D98(MapObject *mapObj, int param1, int param2, int param3);

void sub_02064DC8(MapObject *mapObj);

void sub_02064DD8(MapObject *mapObj);

void sub_02064DE8(MapObject *mapObj);

void sub_02064DF8(MapObject *mapObj);

void sub_02064E08(MapObject *mapObj);

void sub_02064E18(MapObject *mapObj);

void sub_02064E28(MapObject *mapObj);

void sub_02064E38(MapObject *mapObj);

void sub_02064E48(MapObject *mapObj);

void sub_02064E58(MapObject *mapObj);

void sub_02064E68(MapObject *mapObj);

void sub_02064E78(MapObject *mapObj);

void sub_02064E88(MapObject *mapObj);

void sub_02064E98(MapObject *mapObj);

void sub_02064EA8(MapObject *mapObj);

void sub_02064EB8(MapObject *mapObj);

void sub_02064EC8(MapObject *mapObj);

int sub_02064EEC(MapObject *mapObj, UnkStruct_02064D98 *param1);

int sub_02064FFC(MapObject *mapObj, UnkStruct_02064D98 *param1);

extern int (*const Unk_020EE7AC[2])(MapObject *, UnkStruct_02064D98 *);

void sub_0206502C(MapObject *mapObj, int param1, int param2, int param3);

void sub_0206505C(MapObject *mapObj);

void sub_0206506C(MapObject *mapObj);

void sub_0206507C(MapObject *mapObj);

void sub_0206508C(MapObject *mapObj);

void sub_0206509C(MapObject *mapObj);

void sub_020650AC(MapObject *mapObj);

void sub_020650BC(MapObject *mapObj);

void sub_020650CC(MapObject *mapObj);

void sub_020650DC(MapObject *mapObj);

void sub_02065100(UnkStruct_0206502C *param0);

int sub_02065124(MapObject *mapObj, UnkStruct_0206502C *param1);

int sub_02065188(MapObject *mapObj, UnkStruct_0206502C *param1);

int sub_020651A4(MapObject *mapObj, UnkStruct_0206502C *param1);

int sub_020652BC(MapObject *mapObj, UnkStruct_0206502C *param1);

extern int (*const Unk_020EE820[4])(MapObject *, UnkStruct_0206502C *);

int sub_020652EC(const int *param0, int param1);

int sub_0206530C(const int *param0, int param1);

int sub_02065330(int param0, int param1);

const int *sub_02065358(int param0);

int sub_0206537C(MapObject *mapObj);

int sub_02065448(MapObject *mapObj, int param1, int param2);

extern const int Unk_020EEAB0[2][4];

int sub_0206553C(MapObject *mapObj);

void sub_02065550(MapObject *mapObj, UnkStruct_02065550 *param1);

void sub_02065568(MapObject *mapObj, UnkStruct_02065550 *param1);

void sub_020655E4(MapObject *mapObj, UnkStruct_02065550 *param1);

extern const int Unk_020EEA88[5];

extern const int Unk_020EEA9C[5];

extern const int Unk_020EE7B4[3];

extern const int Unk_020EE7D8[3];

extern const int Unk_020EE7C0[3];

extern const int Unk_020EE7E4[3];

extern const int Unk_020EE9A0[4];

extern const int Unk_020EE960[4];

extern const int Unk_020EE970[4];

extern const int Unk_020EE990[4];

extern const int Unk_020EE808[3];

extern const int Unk_020EE7FC[3];

extern const int Unk_020EEA10[5];

extern const int Unk_020EE7F0[3];

extern const int Unk_020EE7CC[3];

extern const int Unk_020EE910[4];

extern const int Unk_020EE8A0[4];

extern const int Unk_020EE8E0[4];

extern const int Unk_020EE8F0[4];

extern const int Unk_020EE8D0[4];

extern const int Unk_020EE8C0[4];

extern const int Unk_020EE880[4];

extern const int Unk_020EE9F0[4];

extern const int Unk_020EE920[4];

extern const int Unk_020EE930[4];

extern const int Unk_020EE980[4];

extern const int Unk_020EE9B0[4];

extern const int Unk_020EE940[4];

extern const int Unk_020EE840[4];

extern const int Unk_020EE830[4];

extern const int Unk_020EE9E0[4];

extern const int Unk_020EE890[4];

extern const int Unk_020EEA00[4];

extern const int Unk_020EE950[4];

extern const int Unk_020EE9C0[4];

extern const int Unk_020EE850[4];

extern const int Unk_020EE860[4];

extern const int Unk_020EE8B0[4];

extern const int Unk_020EE9D0[4];

extern const int Unk_020EEA74[5];

extern const UnkStruct_020EEB08 Unk_020EEB08[40];

extern const int Unk_020EEAD0[14];
