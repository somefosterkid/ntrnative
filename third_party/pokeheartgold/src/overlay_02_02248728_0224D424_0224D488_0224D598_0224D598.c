#include "global.h"

#include "field/field_3d_object_task.h"

#include "constants/sndseq.h"

#include "field_system.h"
#include "overlay_02_0224D0C8.h"
#include "overlay_02_field3d_effects.h"
#include "unk_02005D10.h"

void ov02_0224D43C(Field3dObjectTask *task, FieldSystem *fieldSystem, void *data);
void ov02_0224D468(Field3dObjectTask *task, FieldSystem *fieldSystem, void *data);
void ov02_0224D488(Field3dObjectTask *task, FieldSystem *fieldSystem, void *data);
void ov02_0224D580(Field3dObjectTask *task, FieldSystem *fieldSystem, void *data);

Field3dObjectTask *ov02_0224D598(FieldSystem *fieldSystem);

Field3dObjectTask *ov02_0224D598(FieldSystem *fieldSystem) {
    static const Field3dObjectTaskTemplate v0 = {
        1024,
        sizeof(UnkStruct_ov6_02248498),
        ov02_0224D43C,
        ov02_0224D468,
        ov02_0224D488,
        ov02_0224D580
    };
    Field3dObjectTask *v1 = Field3dObjectTaskManager_CreateTask(fieldSystem->unk4->field3dObjectTaskManager, &v0);
    return v1;
}

#if defined(SDK_PORT) || defined(NONMATCHING)
extern u8 ov02_022538EC[];
void ov02_0224D0AC(PlayerAvatar *const playerAvatar, Field3dObject *object);
BOOL ov02_0224D178(Field3dAnimatedModel *model);
void ov02_0224D1AC(Field3dAnimatedModel *model);

// Per-frame step of the two-slot effect: state 0 builds the slot models one at a time, 1 hides slot 1 and plays the
// sound, 2 runs slot 0's animation and swaps to slot 1, 3 runs slot 1's animation.
void ov02_0224D488(Field3dObjectTask *task, FieldSystem *fieldSystem, void *data) {
    UnkStruct_ov6_02248498 *work = data;
    Field3dAnimatedModel *models = data;
    u8 files[4];
    u32 idx;
    BOOL done;

    switch (work->unk_1CA) {
    case 0:
        files[0] = ov02_022538EC[4];
        files[1] = ov02_022538EC[5];
        files[2] = ov02_022538EC[2];
        files[3] = ov02_022538EC[3];
        idx = (u8)work->unk_1C8;
        ov02_0224D0C8(&models[idx], files[2 + idx], files[idx], 2, &work->unk_1B8);
        ov02_0224D0AC(fieldSystem->playerAvatar, &models[idx].object);
        work->unk_1C8++;
        if (work->unk_1C8 >= 2) {
            work->unk_1CA++;
        }
        break;
    case 1:
        Field3dObject_SetActiveFlag(&models[1].object, FALSE);
        PlaySE(SEQ_SE_DP_FW463);
        work->unk_1CA++;
        // fallthrough
    case 2:
        done = ov02_0224D178(&models[0]);
        ov02_0224D0AC(fieldSystem->playerAvatar, &models[0].object);
        if (done == TRUE) {
            Field3dObject_SetActiveFlag(&models[1].object, TRUE);
            Field3dObject_SetActiveFlag(&models[0].object, FALSE);
            ov02_0224D0AC(fieldSystem->playerAvatar, &models[1].object);
            work->unk_1CA++;
        }
        break;
    case 3:
        ov02_0224D1AC(&models[1]);
        ov02_0224D0AC(fieldSystem->playerAvatar, &models[1].object);
        break;
    }
}
#endif
