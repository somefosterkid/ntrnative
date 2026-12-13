#include <nitro.h>
#include <string.h>

#include "notwin/ov63_game_opening_dp.h"

#include "gx_layers.h"
#include "math_util.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    Sprite *unk_04;
    SysTask *unk_08;
} UnkStruct_ov77_021D6ADC;

struct UnkStruct_ov77_021D6734_t {
    int unk_00;
    UnkStruct_ov77_021D6ADC *unk_04;
};

extern const u8 ov63_021DBE28[4];
extern const int ov63_021DBF64[];
extern const u16 ov63_021DBFA0[16];

UnkStruct_ov77_021D6ADC *ov63_021DB2C8(UnkStruct_ov77_021D6ADC *param0, const int param1);
void ov63_021DB424(SysTask *param0, void *param1);
void ov63_021DAD18(UnkStruct_ov63_021DA6E8 *param0, int param1, int param2);
void ov63_021DB398(UnkStruct_ov77_021D6734 *param0, const u8 param1);

void ov63_021DA640(void);
void ov63_021DA6E8(UnkStruct_ov63_021DA6E8 *param0);
void ov63_021DAC24(UnkStruct_ov63_021DA6E8 *param0, int param1, BOOL param2);
void ov63_021DAC38(UnkStruct_ov63_021DA6E8 *param0, int param1, fx32 param2, fx32 param3);
BOOL ov63_021DACC0(UnkStruct_ov63_021DA6E8 *param0);

void ov63_021DA6E8(UnkStruct_ov63_021DA6E8 *param0);

void ov63_021DAC24(UnkStruct_ov63_021DA6E8 *param0, int param1, BOOL param2);

void ov63_021DAC38(UnkStruct_ov63_021DA6E8 *param0, int param1, fx32 param2, fx32 param3);

BOOL ov63_021DACC0(UnkStruct_ov63_021DA6E8 *param0);

void ov63_021DAD18(UnkStruct_ov63_021DA6E8 *param0, int param1, int param2);

void ov63_021DB398(UnkStruct_ov77_021D6734 *param0, const u8 param1)
{
    u8 v0;
    UnkStruct_ov77_021D6ADC *v1;
    UnkStruct_ov77_021D6ADC *v2;

    v1 = param0->unk_04;

    for (v0 = 0; v0 < param1; v0++) {
        v2 = ov63_021DB2C8(v1, param0->unk_00);

        {
            VecFx32 v3;

            v3 = *Sprite_GetPosition(v2->unk_04);
            v3.x = FX32_ONE * ((16 - 6) + (LCRNG_Next() % 224));
            v3.y = FX32_ONE * (256 + (64 - 6) + (LCRNG_Next() % 56));
            Sprite_SetPosition(v2->unk_04, &v3);
        }

        Sprite_SetAnimateFlag(v2->unk_04, 1);
        Sprite_SetDrawFlag(v2->unk_04, TRUE);
        v2->unk_08 = SysTask_Start(ov63_021DB424, v2, 20);
    }
}
