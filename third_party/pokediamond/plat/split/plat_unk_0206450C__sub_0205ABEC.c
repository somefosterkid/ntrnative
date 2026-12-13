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

void sub_020647A0(MapObject *mapObj, UnkStruct_020647A0 *param1);

int sub_0206489C(MapObject *mapObj, int param1);

void sub_020648F4(MapObject *mapObj, int param1);

void sub_02064918(MapObject *mapObj);

void sub_0206493C(MapObject *mapObj);

void sub_02064948(MapObject *mapObj);

void sub_02064954(MapObject *mapObj);

void sub_02064960(MapObject *mapObj);

void sub_0206496C(MapObject *mapObj, int param1);

void sub_02064990(MapObject *mapObj);

void sub_0206499C(MapObject *mapObj);

void sub_020649A8(MapObject *mapObj);

int sub_020649CC(MapObject *mapObj, UnkStruct_0206496C *param1);

int sub_02064A00(MapObject *mapObj, UnkStruct_0206496C *param1);

int sub_02064A1C(MapObject *mapObj, UnkStruct_0206496C *param1);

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

int sub_02065448(MapObject *mapObj, int param1, int param2)
{
    const int *v0 = sub_02065358(param1);
    int v1 = sub_020652EC(v0, param2);

    if (v1 == 1) {
        return -1;
    }

    {
        int v2;

        v2 = sub_0206537C(mapObj);

        if (v2 == -1) {
            return v2;
        }

        {
            int v3 = 0;

            do {
                if (v0[v3] == v2) {
                    return v2;
                }

                v3++;
            } while (v3 < v1);

            {
                int v4 = -1, v5 = -1;
                int v6 = MapObject_GetX(mapObj);
                int v7 = MapObject_GetZ(mapObj);
                FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
                PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(fieldSystem);
                int v10 = PlayerAvatar_GetXPos(playerAvatar);
                int v11 = PlayerAvatar_GetZPos(playerAvatar);

                if (v6 > v10) {
                    v4 = 2;
                } else if (v6 < v10) {
                    v4 = 3;
                }

                if (v7 > v11) {
                    v5 = 0;
                } else if (v7 < v11) {
                    v5 = 1;
                }

                v3 = 0;

                if (v4 == -1) {
                    do {
                        if (v0[v3] == v5) {
                            return v5;
                        }

                        v3++;
                    } while (v3 < v1);
                } else if (v5 == -1) {
                    do {
                        if (v0[v3] == v4) {
                            return v4;
                        }

                        v3++;
                    } while (v3 < v1);
                } else {
                    do {
                        if (v0[v3] == v4) {
                            return v4;
                        }

                        if (v0[v3] == v5) {
                            return v5;
                        }

                        v3++;
                    } while (v3 < v1);
                }
            }
        }
    }

    return -1;
}

extern const int Unk_020EEAB0[2][4];

int sub_0206553C(MapObject *mapObj)
{
    int v0 = MapObject_GetTrainerType(mapObj);

    if ((v0 == 0x7) || (v0 == 0x8)) {
        return 1;
    }

    return 0;
}

void sub_02065550(MapObject *mapObj, UnkStruct_02065550 *param1)
{
    if (MapObject_GetTrainerType(mapObj) == 0x7) {
        param1->unk_01 = 0;
    } else {
        param1->unk_01 = 1;
    }
}

void sub_02065568(MapObject *mapObj, UnkStruct_02065550 *param1)
{
    int v0, v1 = MapObject_GetFacingDir(mapObj);

    for (v0 = 0; (v0 < 4 && v1 != Unk_020EEAB0[param1->unk_01][v0]); v0++) {
        (void)0;
    }

    GF_ASSERT(v0 < 4);

    param1->unk_00 = v1;

    v0 = (v0 + 1) % 4;
    v1 = Unk_020EEAB0[param1->unk_01][v0];

    if (MapObject_CheckStatus(mapObj, MAP_OBJ_STATUS_LOCK_DIR)) {
        param1->unk_02 = 1;
    } else {
        param1->unk_02 = 0;
    }

    MapObject_TryFace(mapObj, v1);
    MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_LOCK_DIR);
}

void sub_020655E4(MapObject *mapObj, UnkStruct_02065550 *param1)
{
    if (param1->unk_02 == 0) {
        MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_LOCK_DIR);
    }
}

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
