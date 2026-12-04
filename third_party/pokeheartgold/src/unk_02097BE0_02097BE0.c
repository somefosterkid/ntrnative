#include "global.h"
#include "dex_mon_measures.h"

#include "legendary_cinematic_task.h"
#include "constants/heap.h"
#include "sys_task.h"
#include "bg_window.h"
#include "save.h"
#include "bug_contest_internal.h"
#include "camera.h"
#include "location_def.h"
#include "field_system_def.h"
#include "task.h"
#include "overlay_01_map_load_manager.h"
#include "map_object.h"
#include "field_system.h"

struct AreaDataManager;

struct AreaLightManager;

struct BagCursor;

struct BgConfig;

struct BugContest;

struct Camera;

struct DynamicTerrainHeightManager;

struct Field3dRenderObjManager;

struct FieldEffectManager;

struct FieldProcessManager;

struct FieldSystem;

struct FieldSystemUnkSub104;

struct FieldSystemUnkSub108;

struct FieldSystemUnkSub120;

struct FieldSystemUnkSub4;

struct FieldSystemUnkSubC8;

struct FieldViewPhoto;

struct FogData;

struct FollowMon;

struct BattleTower;

struct GearPhoneRingManager;

struct LinkBattleRuleset;

struct LocalMapObject;

struct Location;

struct MapEvents;

struct MapLoadManager;

struct MapLoadMode;

struct MapMatrix;

struct MapObjectManager;

struct MapObjectsToPreload;

struct MapPropAnimationManager;

struct MapPropManager;

struct MapPropOneShotAnimationManager;

struct MenuInputStateMgr;

struct ModelAttributes;

struct NARC;

struct PhoneBookEntry;

struct PhoneCallPersistentState;

struct PlayerAvatar;

struct PlayerSaveData;

struct PokegearRingingTask;

struct SaveData;

struct SavePokegear;

struct Signpost;

struct SysTask;

struct SysTaskQueue;

struct TaskManager;

struct TaskManagerUnkSub1C;

struct TerrainAttributes;

struct UnionRoomManager;

struct UnkStruct_0205AC88;

struct UnkStruct_02092BB8;

void *Heap_AllocAtEnd(enum HeapID heapID, u32 size);

void TaskManager_Call(TaskManager *taskman, TaskFunc taskFunc, void *env);

TIMEOFDAY Field_GetTimeOfDay(FieldSystem *fieldSystem);

struct TradeRoom;
struct TerrainCollisionManager;

BOOL sub_02097C50(TaskManager *taskMan);

void sub_02097BE0(FieldSystem *fieldSystem, u16 scene);

void sub_02097BE0(FieldSystem *fieldSystem, u16 scene) {
    LegendaryCinematicTask *env = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(LegendaryCinematicTask));

    env->unk_00 = *fieldSystem->modelAttributes;
    env->unk_48 = scene;
    env->state = 0;
    switch (Field_GetTimeOfDay(fieldSystem)) {
    case 0:
    case 1:
        env->unk_4c = 0;
        break;
    case 2:
        env->unk_4c = 1;
        break;
    case 3:
    case 4:
        env->unk_4c = 2;
        break;
    default:
        GF_AssertFail();
        env->unk_4c = 1;
        break;
    }
    TaskManager_Call(fieldSystem->taskman, sub_02097C50, env);
}
