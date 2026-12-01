#include "global.h"

#include "constants/sndseq.h"

#include "field/overlay_01_021FB878.h"

#include "field_system_def.h"
#include "field_types_def.h"
#include "heap.h"
#include "overlay_02_02245B80.h"
#include "overlay_02_app_02245e68.h"
#include "player_avatar.h"
#include "task.h"
#include "unk_02005D10.h"

extern const Ov02Field3dEffectSeDesc ov02_02253264[];

#if defined(SDK_PORT) || defined(NONMATCHING)
u16 ov02_02253246[3] = { 7, 8, 9 };

u16 ov02_0225321E[2] = { 4, 5 };

u16 ov02_0225321C[1] = { 0xB };

const Ov02Field3dEffectSeDesc ov02_02253264[3] = {
    {
        .desc = {
            .narcId = 0xAE,
            .fileId = 0xA,
            .animCount = 1,
            .animIds = ov02_0225321C,
        },
        .seqNo = SEQ_SE_GS_DENKI_TRAP,
    },
    {
        .desc = {
            .narcId = 0xAE,
            .fileId = 3,
            .animCount = 2,
            .animIds = ov02_0225321E,
        },
        .seqNo = SEQ_SE_GS_DOKU_TRAP,
    },
    {
        .desc = {
            .narcId = 0xAE,
            .fileId = 6,
            .animCount = 3,
            .animIds = ov02_02253246,
        },
        .seqNo = SEQ_SE_GS_IWA_TRAP,
    },
};
#endif

BOOL ov02_022460FC(TaskManager *param_1);

BOOL ov02_022460FC(TaskManager *param_1) {
    LegendEffectTask *ptr;
    VecFx32 VStack_18;

    ptr = TaskManager_GetEnvironment(param_1);
    switch (ptr->state) {
    case 0:
        ptr->effect = ov02_02245E04(&ov02_02253264[ptr->effectIdx].desc, ptr->heapID);
        PlayerAvatar_CopyPositionVector(ptr->fieldSystem->playerAvatar, &VStack_18);
        Field3dObject_SetPosEx(&ptr->effect->object, VStack_18.x, VStack_18.y, VStack_18.z);
        PlaySE(ov02_02253264[ptr->effectIdx].seqNo);
        ptr->state = ptr->state + 1;
        break;
    case 1:
        if (ov02_02245FD0(ptr->effect) != 0) {
            ptr->state = ptr->state + 1;
        }
        break;
    case 2:
        ov02_02245E68(ptr->effect);
        Heap_Free(ptr);
        return 1;
    }
    return 0;
}
