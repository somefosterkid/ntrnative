#include "pch/global_pch.h"
#include "overlay005/fieldmap.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/field/field_effect_renderer.h"
#include "constants/field/map.h"
#include "constants/field/map_load.h"
#include "constants/fieldmap.h"
#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_decl.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/area_data.h"
#include "overlay005/area_light.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/field_camera.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/field_effect_renderer.h"
#include "overlay005/fog_manager.h"
#include "overlay005/hblank_system.h"
#include "overlay005/honey_tree.h"
#include "overlay005/land_data.h"
#include "overlay005/map_name_popup.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "overlay005/model_attributes.h"
#include "overlay005/ov5_021D1A94.h"
#include "overlay005/ov5_021D5BC0.h"
#include "overlay005/ov5_021D5EB8.h"
#include "overlay005/ov5_021EA714.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/ov5_021EE75C.h"
#include "overlay005/ov5_021EF4BC.h"
#include "overlay005/ov5_021F10E8.h"
#include "overlay005/secret_base_props.h"
#include "overlay005/signpost.h"
#include "overlay005/struct_ov5_021ED0A4.h"
#include "overlay005/texture_resource_manager.h"
#include "overlay009/ov9_02249960.h"

#include "berry_patch_manager.h"
#include "bg_window.h"
#include "billboard.h"
#include "camera.h"
#include "char_transfer.h"
#include "comm_player_manager.h"
#include "dynamic_map_features.h"
#include "easy3d.h"
#include "field_bgm.h"
#include "field_map_change.h"
#include "field_message.h"
#include "field_overworld_state.h"
#include "field_system.h"
#include "field_task.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "map_header.h"
#include "map_header_data.h"
#include "map_matrix.h"
#include "map_object.h"
#include "narc.h"
#include "overlay_manager.h"
#include "overworld_map_history.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "pltt_transfer.h"
#include "pokeradar.h"
#include "render_oam.h"
#include "savedata_misc.h"
#include "screen_fade.h"
#include "script_manager.h"
#include "system.h"
#include "unk_0202419C.h"
#include "unk_020559DC.h"
#include "vram_transfer.h"

#define FIELD_MAP_INIT_STATE_RESET         0
#define FIELD_MAP_INIT_STATE_LOAD          1
#define FIELD_MAP_INIT_STATE_BOTTOM_SCREEN 2
#define FIELD_MAP_INIT_STATE_DONE          3

FS_EXTERN_OVERLAY(overlay6);
FS_EXTERN_OVERLAY(overlay7);
FS_EXTERN_OVERLAY(gym_features);
FS_EXTERN_OVERLAY(overlay9);

enum FieldExtensionOverlay {
    FIELD_EXTENSION_OVERLAY_GYM = 0,
    FIELD_EXTENSION_OVERLAY_GENERIC,
    FIELD_EXTENSION_OVERLAY_DISTORTION_WORLD,
};

void BgConfig_Init(BgConfig *bgl);
void ov5_021D1524(BgConfig *bgl);
void ov5_021D154C(void);
void ov5_021D1570(void);
void FieldMap_InitModelAttributes(ModelAttributes *modelAttrs);
void ov5_021D15F4(FieldSystem *fieldSystem);
void ov5_021D173C(FieldSystem *fieldSystem);
void ov05_021D7A00(void);
void ov5_021D15B4(void);
void ov5_021D15E8(void);
void InitGraphicsAndManagers(FieldSystem *fieldSystem);
void FieldSystem_InitLandManager(FieldSystem *fieldSystem);
void ov5_021D1878(FieldSystem *fieldSystem);
void ov5_021D1968(FieldSystem *fieldSystem);
BOOL FieldMap_Init(ApplicationManager *appMan, int *state);
BOOL FieldMap_Main(ApplicationManager *appMan, int *param1);
BOOL FieldMap_Exit(ApplicationManager *appMan, int *param1);
BOOL FieldMap_ChangeZone(FieldSystem *fieldSystem);
void ov05_021D795C(FieldSystem *fieldSystem, u8 param1);
BOOL FieldSystem_UpdateLocationToPlayerPosition(FieldSystem *fieldSystem);
void fieldmap(void *param0);
void ov05_021D79B4(FieldSystem *fieldSystem);
enum FieldExtensionOverlay FieldMap_GetExtOverlayForActiveDynMapFeatures(FieldSystem *fieldSystem);
BOOL FieldMap_InDistortionWorld(FieldSystem *fieldSystem);
MapObjectsToPreload *FetchMapObjectsToPreload(enum HeapID heapID, int memberID);
const int *MapObjectsToPreload_GetIDs(const MapObjectsToPreload *mapObjectsToPreload);
int MapObjectsToPreload_GetCount(const MapObjectsToPreload *mapObjectsToPreload);
void MapObjectsToPreload_Free(MapObjectsToPreload *mapObjectsToPreload);

inline void inline_fieldmap(FieldSystem *fieldSystem);

void fieldmap(void *param0);

BOOL FieldMap_Init(ApplicationManager *appMan, int *state);

BOOL FieldMap_Main(ApplicationManager *appMan, int *param1);

BOOL FieldMap_Exit(ApplicationManager *appMan, int *param1);

extern const ApplicationManagerTemplate gFieldMapTemplate;

enum FieldExtensionOverlay FieldMap_GetExtOverlayForActiveDynMapFeatures(FieldSystem *fieldSystem);

BOOL FieldSystem_UpdateLocationToPlayerPosition(FieldSystem *fieldSystem);

BOOL FieldMap_ChangeZone(FieldSystem *fieldSystem)
{
    // D/P: no distortion world check and no land data tile offset
    int x = PlayerAvatar_GetXPos(fieldSystem->playerAvatar) / MAP_TILES_COUNT_X;
    int y = PlayerAvatar_GetZPos(fieldSystem->playerAvatar) / MAP_TILES_COUNT_Z;
    enum MapHeaderID newMapHeaderID = MapMatrix_GetMapHeaderIDAtCoords(fieldSystem->mapMatrix, x, y);
    enum MapHeaderID oldMapHeaderID = fieldSystem->location->mapHeaderID;

    if (newMapHeaderID == oldMapHeaderID) {
        return FALSE;
    }

    FieldOverworldState *fieldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);

    fieldSystem->location->mapHeaderID = newMapHeaderID;

    MapHeaderData_Load(fieldSystem, newMapHeaderID);
    FieldMapChange_UpdateGameData(fieldSystem, 1);

    int objEventCount = MapHeaderData_GetNumObjectEvents(fieldSystem);
    const ObjectEvent *objEventList = MapHeaderData_GetObjectEvents(fieldSystem);

    sub_0206184C(fieldSystem->mapObjMan, oldMapHeaderID, newMapHeaderID, objEventCount, objEventList);
    RadarChain_Clear(fieldSystem->chain);
    FieldBGM_TryFadeOut(fieldSystem, FieldBGM_GetEffective(fieldSystem, fieldSystem->location->mapHeaderID), 1);
    sub_0203A418(fieldSystem);
    ov5_021D5F7C(fieldSystem->unk_04->unk_0C, FieldOverworldState_GetWeather(fieldState));

    int oldMapLabelTextID = MapHeader_GetMapLabelTextID(oldMapHeaderID);
    int newMapLabelTextID = MapHeader_GetMapLabelTextID(newMapHeaderID);

    if (oldMapLabelTextID != newMapLabelTextID) {
        MapNamePopUp_Show(fieldSystem->unk_04->mapPopup, newMapLabelTextID);
    }

    return TRUE;
}

void FieldMap_ChangeZoneDistortionWorld(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);

void ov05_021D795C(FieldSystem *fieldSystem, u8 param1)
{
    if (FieldSystem_IsRunningTask(fieldSystem) == 0) {
        sub_020559DC(fieldSystem);
    }

    AreaLightManager_UpdateActiveTemplate(fieldSystem->areaLightMan);
    Signpost_DoCurrentCommand(fieldSystem);

    if ((param1 & 1) != 0) {
        TextureResourceManager_Free(fieldSystem->unk_04->unk_10);
    }

    if ((param1 & 8) != 0) {
        MapPropAnimationManager_AdvanceAnimations(fieldSystem->mapPropAnimMan);
    }

    if ((param1 & 2) != 0) {
        LandDataManager_Tick(fieldSystem, fieldSystem->landDataMan); // D/P: no distortion world floor tick
    }

    if ((param1 & 4) != 0) {
        ov5_021D15F4(fieldSystem);
    }
}

void ov05_021D79B4(FieldSystem *fieldSystem)
{
    if (MapHeader_IsOnMainMatrix(fieldSystem->location->mapHeaderID) == 0) {
        return;
    }

    OverworldMapHistory *mapHistory = FieldOverworldState_GetMapHistory(SaveData_GetFieldOverworldState(fieldSystem->saveData));
    int mapX = PlayerAvatar_GetXPos(fieldSystem->playerAvatar) / MAP_TILES_COUNT_X;
    int mapZ = PlayerAvatar_GetZPos(fieldSystem->playerAvatar) / MAP_TILES_COUNT_Z;
    int faceDirection = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

    OverworldMapHistory_Push(mapHistory, mapX, mapZ, faceDirection);
}

void ov05_021D7A00(void)
{
    GXBanks v0 = {
        GX_VRAM_BG_128_C,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_32_H,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_32_FG,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_01_AB,
        GX_VRAM_TEXPLTT_0123_E
    };

    GXLayers_SetBanks(&v0);
}

void ov5_021D1434(BgConfig *bgl);

void ov5_021D143C(BgConfig *bgl);

void BgConfig_Init(BgConfig *bgl);

void ov5_021D1524(BgConfig *bgl);

void ov5_021D154C(void);

void ov5_021D1570(void);

void FieldMap_InitModelAttributes(ModelAttributes *modelAttrs);

void ov5_021D15B4(void);

void ov5_021D15E8(void);

void ov5_021D15F4(FieldSystem *fieldSystem);

void ov5_021D16F4(FieldSystem *fieldSystem, BOOL param1);

void ov5_021D1718(FieldSystem *fieldSystem, BOOL param1);

void ov5_021D173C(FieldSystem *fieldSystem);

void FieldMap_FadeScreen(const u8 fadeInOrOut);

void InitGraphicsAndManagers(FieldSystem *fieldSystem);

void FieldSystem_InitLandManager(FieldSystem *fieldSystem);

void ov5_021D1878(FieldSystem *fieldSystem);

void ov5_021D1968(FieldSystem *fieldSystem);

MapObjectsToPreload *FetchMapObjectsToPreload(enum HeapID heapID, int memberID);

const int *MapObjectsToPreload_GetIDs(const MapObjectsToPreload *mapObjectsToPreload);

int MapObjectsToPreload_GetCount(const MapObjectsToPreload *mapObjectsToPreload);

void MapObjectsToPreload_Free(MapObjectsToPreload *mapObjectsToPreload);

BOOL FieldMap_InDistortionWorld(FieldSystem *fieldSystem);
