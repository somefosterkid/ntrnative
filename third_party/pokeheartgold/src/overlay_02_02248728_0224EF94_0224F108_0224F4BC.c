#include "global.h"
#include "dex_mon_measures.h"
#include "save_layout.h"
#include "follow_mon_interact_work.h"
#include "constants/heap.h"
#include "sys_task.h"
#include "field/overlay_01_02204004.h"
#include "field/map_prop_animation.h"
#include "field/area_data.h"
#include "bg_window.h"
#include "save.h"
#include "field/model_attributes.h"
#include "field/area_light.h"
#include "pm_string.h"
#include "seal_case.h"
#include "pokemon_types_def.h"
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

struct BoxPokemon;

struct BugContest;

struct CAPSULE;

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

struct Mail;

struct MailMessage;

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

struct PartyPokemon;

struct PhoneBookEntry;

struct PhoneCallPersistentState;

struct PlayerAvatar;

struct PlayerSaveData;

struct PokegearRingingTask;

struct SEAL;

struct SaveData;

struct SavePokegear;

struct Signpost;

struct String;

struct SysTask;

struct SysTaskQueue;

struct TaskManager;

struct TaskManagerUnkSub1C;

struct TerrainAttributes;

struct UnionRoomManager;

struct UnkStruct_0205AC88;

struct UnkStruct_02092BB8;

typedef struct CAPSULE {
    SEAL seals[8];
} CAPSULE;

u32 PlayerAvatar_GetXCoord(PlayerAvatar *avatar);

u32 PlayerAvatar_GetZCoord(PlayerAvatar *avatar);

u32 MapObjectManager_GetObjectCount(MapObjectManager *manager);

LocalMapObject *MapObjectManager_GetObjects(MapObjectManager *manager);

void MapObjectArray_NextObject2(LocalMapObject **objects);

u32 MapObject_GetID(LocalMapObject *object);

u32 MapObject_GetSpriteID(LocalMapObject *object);

BOOL MapObject_CheckActive(LocalMapObject *object);

u32 MapObject_GetXCoord(LocalMapObject *object);

u32 MapObject_GetZCoord(LocalMapObject *object);

struct TradeRoom;
struct TerrainCollisionManager;

void *ov02_0224A7B8(Pokemon *mon, void *arg1, enum HeapID heapID);

void *ov02_0224A800(u16 *a0, enum HeapID heapID);

void ov02_0224E074(FieldSystem *fieldSystem, u16 *p_ret, int type, enum HeapID heapID);

void FollowMon_ExpandInteractionMessage(void *work, void *dest, enum HeapID heapID, int strno);

void ov02_0224FCE0(void *work, String *dest, enum HeapID heapID, int flags, u8 a5);

void ov02_0224F4BC(FieldSystem *fieldSystem, FollowMonInteractWork *work);

void ov02_0224F4BC(FieldSystem *fieldSystem, FollowMonInteractWork *work) {
    LocalMapObject *objArray;
    int i;
    int count;
    int playerX;
    int playerZ;
    u8 *counter;
    work->nearbyObjCount = 0;
    work->nearSprite55 = 0;
    work->nearSprite54 = 0;
    work->nearSprite56 = 0;
    playerX = PlayerAvatar_GetXCoord(fieldSystem->playerAvatar);
    playerZ = PlayerAvatar_GetZCoord(fieldSystem->playerAvatar);
    count = MapObjectManager_GetObjectCount(fieldSystem->mapObjectManager);
    objArray = MapObjectManager_GetObjects(fieldSystem->mapObjectManager);
    i = 0;
    if (count > 0) {
        counter = &work->nearbyObjCount;
        do {
            if (MapObject_CheckActive(objArray) == 1) {
                int objX = MapObject_GetXCoord(objArray);
                int objZ = MapObject_GetZCoord(objArray);
                int dx = playerX - objX;
                int dz = playerZ - objZ;
                u32 spriteID = MapObject_GetSpriteID(objArray);
                if (spriteID == 0x54) {
                    work->nearSprite54 = 1;
                } else if (spriteID == 0x55) {
                    work->nearSprite55 = 1;
                } else if (spriteID == 0x56) {
                    work->nearSprite56 = 1;
                } else if (dx >= -1 && dx <= 1 && dz >= -1 && dz <= 1) {
                    u32 id = MapObject_GetID(objArray);
                    if (id != 0xfd && id != 0xff) {
                        (*counter)++;
                    }
                }
            }
            MapObjectArray_NextObject2(&objArray);
            i++;
        } while (i < count);
    }
}
