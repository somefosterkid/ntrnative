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

void sub_0206762C(MapObject *param0);

int sub_02067658(MapObject *param0);

int sub_020676D4(MapObject *param0);

void (*const Unk_020EF630[])(MapObject *) = {
    sub_020674A0,
    sub_020674A0,
    sub_020674A0,
    sub_020674A0,
    sub_020674AC,
    sub_0206762C,
    sub_0206762C,
    sub_020674A0,
    sub_020674A0,
    sub_020674A0,
    sub_020674A0,
    sub_020674A0
};

int (*const Unk_020EF660[])(MapObject *) = {
    sub_020674A4,
    sub_020674A4,
    sub_020674A4,
    sub_020674A4,
    sub_020674C4,
    sub_02067658,
    sub_02067658,
    sub_020674A4,
    sub_020674A4,
    sub_020674A4,
    sub_020674A4,
    sub_020674A4
};

int (*const Unk_020EF690[])(MapObject *) = {
    sub_020674A8,
    sub_020674A8,
    sub_020674A8,
    sub_020674A8,
    sub_02067540,
    sub_020676D4,
    sub_020676D4,
    sub_020674A8,
    sub_020674A8,
    sub_020674A8,
    sub_020674A8,
    sub_020674A8
};
