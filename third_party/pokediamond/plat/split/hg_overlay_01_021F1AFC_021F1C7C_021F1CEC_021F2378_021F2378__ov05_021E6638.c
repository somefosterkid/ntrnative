#include "global.h"
#include "pokemon_summary_args.h"
#include "sprite_resources_header.h"
#include "field_system_def.h"

#include "overworld_anim_manager.h"

struct FieldTask;

struct MapObject;

struct PlayerAvatar;

typedef struct FieldTask FieldTask;

typedef BOOL (*FieldTaskFunc)(FieldTask *);

struct FieldTask {
    FieldTask *prev;
    FieldTaskFunc func;
    int state;
    void *env;
    int dummy10;
    void *dummy14;
    FieldSystem *fieldSys;
    int *dummy1C;
};

FieldTask *FieldSystem_CreateTask(FieldSystem *fieldSys, FieldTaskFunc taskFunc, void *taskEnv);

typedef struct MapObject MapObject;

typedef struct PlayerAvatar PlayerAvatar;

MapObject *PlayerAvatar_GetMapObject(PlayerAvatar *playerAvatar);

OverworldAnimManager *PlayerAvatar_GetUnk34(PlayerAvatar *playerAvatar);

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *unk_10;
    OverworldAnimManager *unk_14;
} UnkStruct_ov5_021E0390;

BOOL ov01_021F23B8(FieldTask *param0);

void *ov01_021F30D0(u32 size);

void ov01_021F2378(int param0, FieldSystem *fieldSystem, PlayerAvatar *param2);

void ov01_021F2378(int param0, FieldSystem *fieldSystem, PlayerAvatar *param2) {
    UnkStruct_ov5_021E0390 *v0 = ov01_021F30D0(sizeof(UnkStruct_ov5_021E0390));

    v0->unk_04 = param0;
    v0->fieldSystem = fieldSystem;
    v0->playerAvatar = param2;
    v0->unk_10 = PlayerAvatar_GetMapObject(param2);
    v0->unk_14 = PlayerAvatar_GetUnk34(param2);
    GF_ASSERT(v0->unk_14 != NULL);

    FieldSystem_CreateTask(fieldSystem, ov01_021F23B8, v0);
}