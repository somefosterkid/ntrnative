#include "overlay005/ov5_021ECA70.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/map_object.h"

#include "overlay005/ov5_021ECE40.h"
#include "overlay005/struct_ov5_021ECB8C_decl.h"
#include "overlay005/struct_ov5_021ED01C.h"

#include "billboard.h"
#include "map_object.h"

typedef struct UnkStruct_ov5_021ECB8C_t {
    Billboard *unk_00;
    UnkStruct_ov5_021ED01C unk_04;
};

void ov5_021ECB90(MapObject *param0);
void ov5_021ECBA4(MapObject *param0);
void ov5_021ECBCC(MapObject *param0, Billboard *param1);
void ov5_021ECC0C(MapObject *param0);

void ov5_021ECA70(MapObject *param0);

void ov5_021ECA90(MapObject *param0);

void ov5_021ECABC(MapObject *param0);

void ov5_021ECAC4(MapObject *param0);

void ov5_021ECAF0(MapObject *param0);

void ov5_021ECB34(MapObject *param0);

void ov5_021ECB58(MapObject *param0);

void ov5_021ECB78(MapObject *param0);

Billboard *ov5_021ECB80(MapObject *param0);

Billboard *ov5_021ECB8C(UnkStruct_ov5_021ECB8C *param0);

void ov5_021ECB90(MapObject *param0);

void ov5_021ECBA4(MapObject *param0);

void ov5_021ECBCC(MapObject *param0, Billboard *param1)
{
    int v0 = 1;

    if (MapObject_CheckStatusFlag(param0, MAP_OBJ_STATUS_HIDE) == 1) {
        v0 = 0;
    }

    if (MapObject_CheckStatusFlag(param0, MAP_OBJ_STATUS_12) == 1) {
        if (!MapObject_CheckStatusFlag(param0, MAP_OBJ_STATUS_13)) {
            v0 = 0;
        }
    }

    Billboard_SetDrawFlag(param1, v0);
}

void ov5_021ECC0C(MapObject *param0)
{
    UnkStruct_ov5_021ECB8C *v0 = sub_02062AF0(param0);
    ov5_021ECFA4(param0, &v0->unk_00);
}
