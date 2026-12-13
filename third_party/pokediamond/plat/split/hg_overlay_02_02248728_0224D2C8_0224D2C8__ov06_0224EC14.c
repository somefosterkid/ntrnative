#include "global.h"
#include "field_system_def.h"

struct UnkStruct_ov5_021D1BEC_t;
struct UnkStruct_ov6_0223E6EC;
struct Field3dObjectTaskManager;

typedef struct UnkStruct_ov5_021D1BEC_t UnkStruct_ov5_021D1BEC;
typedef struct Field3dObjectTaskManager Field3dObjectTaskManager;
/* opaque here: only its address is taken (the table lives in the overlay data) */
typedef struct UnkStruct_ov6_0223E6EC UnkStruct_ov6_0223E6EC;

UnkStruct_ov5_021D1BEC *Field3dObjectTaskManager_CreateTask(Field3dObjectTaskManager *param0, const UnkStruct_ov6_0223E6EC *param1);

UnkStruct_ov5_021D1BEC *ov02_0224D2C8(FieldSystem *fieldSystem);

UnkStruct_ov5_021D1BEC *ov02_0224D2C8(FieldSystem *fieldSystem) {
    extern const UnkStruct_ov6_0223E6EC ov02_02253974;
    UnkStruct_ov5_021D1BEC *v1 = Field3dObjectTaskManager_CreateTask(fieldSystem->unk4->field3dObjectTaskManager, &ov02_02253974);
    return v1;
}

UnkStruct_ov5_021D1BEC *ov02_0224D2DC(FieldSystem *fieldSystem);

UnkStruct_ov5_021D1BEC *ov02_0224D2DC(FieldSystem *fieldSystem) {
    extern const UnkStruct_ov6_0223E6EC ov02_022539BC;
    UnkStruct_ov5_021D1BEC *v1 = Field3dObjectTaskManager_CreateTask(fieldSystem->unk4->field3dObjectTaskManager, &ov02_022539BC);
    return v1;
}
