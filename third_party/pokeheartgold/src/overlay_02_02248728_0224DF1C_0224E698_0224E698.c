#include "global.h"
#include "dex_mon_measures.h"
#include "save_layout.h"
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
struct TradeRoom;
struct TerrainCollisionManager;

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

u32 PlayerAvatar_GetFacingDirection(PlayerAvatar *avatar);

u32 PlayerAvatar_GetXCoord(PlayerAvatar *avatar);

u32 PlayerAvatar_GetZCoord(PlayerAvatar *avatar);

void PlayerAvatar_CopyPositionVector(PlayerAvatar *avatar, VecFx32 *vector);

s32 PlayerAvatar_GetState(PlayerAvatar *avatar);



extern int ov02_0224EE4C(void *a0, s16 a1, s16 a2, u8 a3, fx32 a4, u16 *a5, u16 *a6, u8 a7);

BOOL ov02_0224E640(SaveData *saveData);

void *ov02_0224A7B8(Pokemon *mon, void *arg1, enum HeapID heapID);

void *ov02_0224A800(u16 *a0, enum HeapID heapID);

void ov02_0224E074(FieldSystem *fieldSystem, u16 *p_ret, int type, enum HeapID heapID);

void FollowMon_ExpandInteractionMessage(void *work, void *dest, enum HeapID heapID, int strno);

void ov02_0224FCE0(void *work, String *dest, enum HeapID heapID, int flags, u8 a5);

int ov02_0224E698(FieldSystem *fieldSystem);

int ov02_0224E698(FieldSystem *fieldSystem) {
    u8 facing = (u8)PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar);
    s16 x = (s16)PlayerAvatar_GetXCoord(fieldSystem->playerAvatar);
    s16 z = (s16)PlayerAvatar_GetZCoord(fieldSystem->playerAvatar);
    u16 buf[2];
    VecFx32 pos;
    void *areaSet;
    PlayerAvatar_CopyPositionVector(fieldSystem->playerAvatar, &pos);
    areaSet = SafariZone_GetAreaSet(Save_SafariZone_Get(fieldSystem->saveData), 0);
    if (*(u8 *)((u8 *)areaSet + (u8)((x - 0x20) / 0x20 + (z - 0x20) / 0x20 * 3) * 0x7a + 1) >= 0x1e) {
        return 1;
    }
    if (PlayerAvatar_GetState(fieldSystem->playerAvatar) != 2) {
        return 0;
    }
    if (ov02_0224E640(fieldSystem->saveData) == 0) {
        return 2;
    }
    if (ov02_0224EE4C(fieldSystem, x, z, facing, pos.y, &buf[1], &buf[0], 1) != 0) {
        return 0;
    }
    return 3;
}
