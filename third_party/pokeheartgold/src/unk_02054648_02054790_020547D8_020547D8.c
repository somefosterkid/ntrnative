#include "global.h"
#include "dex_mon_measures.h"
#include "constants/heap.h"
#include "sys_task.h"
#include "field/overlay_01_02204004.h"
#include "field/map_prop_animation.h"
#include "field/area_data.h"
#include "field/model_attributes.h"
#include "field/area_light.h"
#include "bg_window.h"
#include "save.h"
#include "field/dynamic_terrain_height.h"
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

struct TradeRoom;
struct TerrainCollisionManager;

BOOL ov01_021F654C(MapLoadManager *unk2C, int x, int z, u8 *outIdx);

u16 *ov01_021F65E4(MapLoadManager *unk2C, u8 idx);

BOOL sub_020547D8(const FieldSystem *fieldSystem, int x, int z, u16 *out);

BOOL sub_020547D8(const FieldSystem *fieldSystem, int x, int z, u16 *out) {
    MapLoadManager *unk2C = fieldSystem->mapLoadManager;
    u8 tileIdx;
    if (!ov01_021F654C(unk2C, x, z, &tileIdx)) {
        *out = 0xFF;
        return 0;
    }
    const u16 *tileData = ov01_021F65E4(unk2C, tileIdx);
    int col = x % 32;
    int row = z % 32;
    int idx = col + row * 32;
    *out = tileData[idx];
    return 1;
}
