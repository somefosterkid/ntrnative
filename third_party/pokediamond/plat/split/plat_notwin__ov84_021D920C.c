/* ov84_021D920C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/fx/fx.h"
#include "sprite.h"
#include "sys_task_manager.h"

#include "../notwin/ov84_021D90C4.h"

extern const fx32 gSineTable[];

void ov84_021D920C(SysTask *task, UnkStruct_ov84_021D920C *data)
{
    if (data->state == 1) {
        data->angle += data->angleSpeed;
        if (data->angle >= (360 << 12)) {
            data->angle -= (360 << 12);
        }
        data->pos.y = data->baseY + gSineTable[data->angle >> 12] * data->amplitude;
        data->pos.x -= data->speedX;
        Sprite_SetPosition(data->sprite1, &data->pos);
        Sprite_SetPosition(data->sprite0, &data->pos);
        if ((data->pos.x >> 12) < -56) {
            data->state = 0;
        }
    }
}
