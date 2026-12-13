#include "unk_020673B8.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "map_header_data.h"
#include "map_object.h"
#include "unk_020655F4.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s8 unk_02;
    s8 unk_03;
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
    s8 unk_07;
    s8 unk_08;
} UnkStruct_020674AC;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    s8 unk_02;
    s8 unk_03;
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
    s8 unk_07;
    s8 unk_08;
} UnkStruct_0206762C;

static void sub_020673E4(MapObject *param0);
static int sub_02067400(MapObject *param0);
static int sub_0206741C(MapObject *param0);
static int sub_02067438(MapObject *param0);
static int sub_0206746C(MapObject *param0);
static void sub_020674A0(MapObject *param0);
static int sub_020674A4(MapObject *param0);
static int sub_020674A8(MapObject *param0);
static void sub_020674AC(MapObject *param0);
static int sub_020674C4(MapObject *param0);
int sub_02067540(MapObject *param0);
static void sub_0206762C(MapObject *param0);
static int sub_02067658(MapObject *param0);
static int sub_020676D4(MapObject *param0);

extern void (*const Unk_020EF630[])(MapObject *);
extern int (*const Unk_020EF660[])(MapObject *);
extern int (*const Unk_020EF690[])(MapObject *);

void sub_020673B8(MapObject *param0);

int sub_020673C0(MapObject *param0);

void sub_020673E4(MapObject *param0);

int sub_02067400(MapObject *param0);

int sub_0206741C(MapObject *param0);

int sub_02067438(MapObject *param0);

int sub_0206746C(MapObject *param0);

void sub_020674A0(MapObject *param0);

int sub_020674A4(MapObject *param0);

int sub_020674A8(MapObject *param0);

void sub_020674AC(MapObject *param0);

int sub_020674C4(MapObject *param0);

int sub_02067540(MapObject *param0)
{
    UnkStruct_020674AC *v0 = sub_02062AA0(param0);

    switch (v0->unk_01) {
    case 0: {
        int v1[4] = { 0, 0, 1, 1 };
        int v2 = MapObject_GetFacingDir(param0);

        v0->unk_04 = v2;
        v0->unk_05 = v1[v2];
        v0->unk_01++;
    }
    case 1: {
        int v3[2][2] = {
            { 2, 3 },
            { 0, 1 },
        };
        int v4 = v3[v0->unk_05][v0->unk_06];
        int v5 = MovementAction_TurnActionTowardsDir(v4, MOVEMENT_ACTION_FACE_NORTH);

        sub_02065668(param0, v5);
        v0->unk_01++;
    }
    case 2: {
        if (sub_020658DC(param0) == 0) {
            return 1;
        }

        v0->unk_01++;
    }
    case 3: {
        v0->unk_08++;

        if (v0->unk_08 < 8) {
            return 1;
        }

        v0->unk_08 = 0;
        v0->unk_07++;

        if (v0->unk_07 < 4) {
            v0->unk_06 = (v0->unk_06 + 1) & 0x1;
            v0->unk_01 = 1;
            return 1;
        }

        MapObject_TryFace(param0, v0->unk_04);

        v0->unk_01++;
        v0->unk_07 = 0;
        v0->unk_00 = 0;
    }
    }

    return 0;
}

void sub_0206762C(MapObject *param0);

int sub_02067658(MapObject *param0);

int sub_020676D4(MapObject *param0);

extern void (*const Unk_020EF630[12])(MapObject *);

extern int (*const Unk_020EF660[12])(MapObject *);

extern int (*const Unk_020EF690[12])(MapObject *);
