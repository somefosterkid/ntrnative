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
int sub_02067540(MapObject *param0);
void sub_0206762C(MapObject *param0);
int sub_02067658(MapObject *param0);
int sub_020676D4(MapObject *param0);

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

int sub_02067540(MapObject *param0);

void sub_0206762C(MapObject *param0)
{
    int v0;
    UnkStruct_0206762C *v1 = sub_02062A7C(param0, (sizeof(UnkStruct_0206762C)));
    v1->unk_03 = MapObject_GetDataAt(param0, 1);

    v0 = MapObject_GetTrainerType(param0);

    if (v0 == 0x5) {
        v0 = 0;
    } else {
        v0 = 1;
    }

    v1->unk_05 = v0;
}

int sub_02067658(MapObject *param0)
{
    UnkStruct_0206762C *v0 = sub_02062AA0(param0);

    switch (v0->unk_00) {
    case 0:
        if (sub_02067438(param0) == 1) {
            v0->unk_00++;
        }

        break;
    case 1:
        if (sub_0206746C(param0) == 0) {
            break;
        }

        v0->unk_02++;

        if (v0->unk_02 < v0->unk_03) {
            v0->unk_00 = 0;
            break;
        }

        v0->unk_00++;
    case 2:
        if (MapObject_IsMoving(param0) == 1) {
            break;
        }

        v0->unk_00++;
        v0->unk_02 = 0;
        v0->unk_01 = 0;
    case 3:
        return 1;
    }

    return 0;
}

int sub_020676D4(MapObject *param0);

extern void (*const Unk_020EF630[12])(MapObject *);

extern int (*const Unk_020EF660[12])(MapObject *);

extern int (*const Unk_020EF690[12])(MapObject *);
