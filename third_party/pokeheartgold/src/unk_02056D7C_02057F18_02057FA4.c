#include "global.h"
#include "dex_mon_measures.h"

#include "comm_player_manager.h"
#include "constants/heap.h"
#include "sys_task.h"
#include "location_def.h"
#include "field_system_def.h"
#include "task.h"
#include "overlay_01_map_load_manager.h"
#include "map_object.h"
#include "field_system.h"
#include "constants/player_avatar.h"

struct AreaDataManager;

struct AreaLightManager;

struct AreaMapAnimation;

struct BagCursor;

struct BgConfig;

struct BugContest;

struct Camera;

struct DynamicTerrainHeightManager;

struct Field3dRenderObjManager;

struct FieldCameraShift;

struct FieldEffect;

struct FieldEffectManager;

struct FieldMapSystems;

struct FieldProcessManager;

struct FieldSystem;

struct FieldTerrainQueries;

struct FieldViewPhoto;

struct FogData;

struct FollowMon;

struct FollowMonInteraction;

struct FollowMonMood;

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

struct MapPropAnimationPoolList;

struct MapPropManager;

struct MapPropOneShotAnimationManager;

struct MenuInputStateMgr;

struct ModelAttributes;

struct NARC;

struct PhoneBookEntry;

struct PhoneCallPersistentState;

struct PlayerAvatar;

struct PlayerSaveData;

struct PokedexResumeState;

struct PokegearRingingTask;

struct SaveData;

struct SavePokegear;

struct Signpost;

struct SysTask;

struct SysTaskQueue;

struct TaskManager;

struct TaskManagerBgGoTo;

struct TerrainAttributes;

struct TimeOfDayPropAnimManager;

struct UnionRoom;

struct UnionRoomObjects;


LocalMapObject *PlayerAvatar_GetMapObject(PlayerAvatar *avatar);

typedef struct AreaMapAnimation AreaMapAnimation;

typedef struct MapPropAnimationPoolList MapPropAnimationPoolList;

typedef struct TimeOfDayPropAnimManager TimeOfDayPropAnimManager;

typedef void (*LocalMapObject_Callback)(LocalMapObject *object);

void MapObject_SetCurrentX(LocalMapObject *object, u32 currentX);

void MapObject_SetCurrentZ(LocalMapObject *object, u32 currentZ);

void MapObject_SetPositionFromXYZAndDirection(LocalMapObject *object, u32 x, u32 y, u32 z, u32 direction);

typedef struct TaskManagerBgGoTo TaskManagerBgGoTo;

typedef struct FieldEffect FieldEffect;

typedef struct PokedexResumeState PokedexResumeState;

typedef struct FieldMapSystems FieldMapSystems;

typedef struct FollowMonMood FollowMonMood;

typedef struct FollowMonInteraction FollowMonInteraction;

struct TradeRoom;
struct TerrainCollisionManager;

u16 sub_0203769C(void);

void CommPlayerManager_ForcePosition(void);

void CommPlayerManager_ForcePosition(void) {
    int i;
    if (_021D41C4 == ((void *)0)) {
        return;
    }
    for (i = 0; i < 8; i++) {
        LocalMapObject *object;
        u32 x;
        u32 z;
        u32 facing;

        if (_021D41C4->avatars[i] != ((void *)0) && i != sub_0203769C()) {
            object = PlayerAvatar_GetMapObject(_021D41C4->avatars[i]);
            x = _021D41C4->positions[i].x;
            z = _021D41C4->positions[i].z;
            facing = _021D41C4->positions[i].facing;
            MapObject_SetCurrentX(object, x);
            MapObject_SetCurrentZ(object, z);
            MapObject_SetPositionFromXYZAndDirection(object, x, 0, z, facing);
        }
    }
}
