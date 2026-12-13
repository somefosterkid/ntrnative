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
#include "dpcall/sub_02058768.h"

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

BOOL FieldMap_Exit(ApplicationManager *appMan, int *param1)
{
    FieldSystem *fieldSystem = ApplicationManager_Args(appMan);
    LandDataManager_Tick(fieldSystem, fieldSystem->landDataMan);

    switch (*param1) {
    case 0:
        DynamicMapFeatures_Free(fieldSystem);
        LandDataManager_ForgetTrackedTarget(fieldSystem->landDataMan);

        fieldSystem->location->x = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
        fieldSystem->location->z = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
        fieldSystem->location->faceDirection = PlayerAvatar_GetFacingDir(fieldSystem->playerAvatar);

        DynamicTerrainHeightManager_Free(fieldSystem->dynamicTerrainHeightMan);

        {
            GF_ASSERT(fieldSystem->mapPropAnimMan != 0);
            LandDataManager_End(fieldSystem->landDataMan);
        }

        MapPropAnimationManager_UnloadAllAnimations(fieldSystem->mapPropAnimMan);
        MapPropAnimationManager_Free(fieldSystem->mapPropAnimMan);
        MapPropOneShotAnimationManager_Free(&fieldSystem->mapPropOneShotAnimMan);
        TextureResourceManager_FreeAllSlots(fieldSystem->unk_04->unk_10);
        TextureResourceManager_Destroy(fieldSystem->unk_04->unk_10);

        fieldSystem->unk_04->unk_10 = NULL;

        sub_02061BF0(fieldSystem->mapObjMan);
        ov5_021ECC78(fieldSystem->mapObjMan);

        sub_02058768(fieldSystem->mapObjMan);
        FieldEffectManager_Free(fieldSystem->fieldEffMan);

        MapObjectsToPreload_Free(fieldSystem->mapObjectsToPreload);
        fieldSystem->mapObjectsToPreload = NULL;
        MapPropManager_Free(fieldSystem->mapPropManager);

        (*param1)++;
        break;
    case 1:
        if (LandDataManager_HasEnded(fieldSystem->landDataMan) == TRUE) {
            AreaDataManager_Free(&fieldSystem->areaDataManager);
            LandDataManager_FreeNARCAndLoadedMapBuffers(fieldSystem->landDataMan);
            HoneyTree_FreeShakeData(&fieldSystem->unk_A8);
            FieldCamera_Delete(fieldSystem);
            AreaLightManager_Free(&fieldSystem->areaLightMan);
            Signpost_Free(fieldSystem->signpost);
            MapNamePopUp_Destroy(fieldSystem->unk_04->mapPopup);

            ov5_021D5EF8(fieldSystem->unk_04->unk_0C);

            ov5_021EF4F8(fieldSystem->unk_04->unk_20);
            HBlankSystem_Delete(fieldSystem->unk_04->hBlankSystem);
            BerryPatchManager_Free(fieldSystem->unk_04->berryPatchManager);
            FogManager_Free(&fieldSystem->fogMan);
            ModelAttributes_Free(&fieldSystem->areaModelAttrs);
            ov5_021D1570();
            ov5_021D1524(fieldSystem->bgConfig);
            FieldSystem_EndBottomScreen(fieldSystem);
            (*param1)++;
        }
        break;
    case 2:
        if (FieldSystem_IsBottomScreenDone(fieldSystem)) {
            ov5_021D15E8();
            BillboardLists_Delete();
            VramTransfer_Free();
            Easy3D_Shutdown();
            ov5_021D1AE4(fieldSystem->unk_04->unk_04);
            SetVBlankCallback(NULL, NULL);
            Heap_Free(fieldSystem->bgConfig);
            Heap_Free(fieldSystem->unk_04);

            fieldSystem->unk_04 = NULL;

            Heap_Destroy(HEAP_ID_FIELD1);

            if (fieldSystem->mapLoadMode->loadExtOverlay) {
                Overlay_UnloadByID(FS_OVERLAY_ID(overlay6));
            }

            return TRUE;
        }
        break;
    }

    return FALSE;
}

extern const ApplicationManagerTemplate gFieldMapTemplate;

enum FieldExtensionOverlay FieldMap_GetExtOverlayForActiveDynMapFeatures(FieldSystem *fieldSystem);

BOOL FieldSystem_UpdateLocationToPlayerPosition(FieldSystem *fieldSystem);

BOOL FieldMap_ChangeZone(FieldSystem *fieldSystem);

void FieldMap_ChangeZoneDistortionWorld(FieldSystem *fieldSystem, enum MapHeaderID mapHeaderID);

void ov05_021D795C(FieldSystem *fieldSystem, u8 param1);

void ov05_021D79B4(FieldSystem *fieldSystem);

void ov05_021D7A00(void);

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
