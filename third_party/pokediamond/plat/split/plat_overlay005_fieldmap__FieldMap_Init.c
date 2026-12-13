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

BOOL FieldMap_Init(ApplicationManager *appMan, int *state)
{
    FieldSystem *fieldSystem;
    BOOL ret = FALSE;

    fieldSystem = ApplicationManager_Args(appMan);

    switch (*state) {
    case FIELD_MAP_INIT_STATE_RESET:
        SetVBlankCallback(NULL, NULL);
        DisableHBlank();

        G2_BlendNone();
        G2S_BlendNone();

        ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
        ResetVisibleHardwareWindows(DS_SCREEN_SUB);
        FieldMapChange_Set3DDisplay(fieldSystem);

        if (fieldSystem->mapLoadMode->loadExtOverlay) {
            Overlay_LoadByID(FS_OVERLAY_ID(overlay6), OVERLAY_LOAD_ASYNC);
        }

        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_FIELD1, fieldSystem->mapLoadMode->unk_04);
        GF_ASSERT(fieldSystem->unk_04 == NULL);

        fieldSystem->unk_04 = Heap_Alloc(HEAP_ID_FIELD1, sizeof(FieldSystem_sub2));
        MI_CpuClear8(fieldSystem->unk_04, sizeof(FieldSystem_sub2));
        fieldSystem->unk_04->unk_04 = ov5_021D1A94(fieldSystem, HEAP_ID_FIELD1, 8);

        ov05_021D7A00();

        VramTransfer_New(128, HEAP_ID_FIELD1);
        BillboardLists_Create(4, HEAP_ID_FIELD1);
        Easy3D_Init(HEAP_ID_FIELD1);

        ov5_021D15B4();
        ov5_021D154C();

        GXLayers_SwapDisplay();
        fieldSystem->bgConfig = BgConfig_New(HEAP_ID_FIELD1);
        BgConfig_Init(fieldSystem->bgConfig);
        FieldMessage_LoadTextPalettes(PAL_LOAD_MAIN_BG, TRUE);
        FieldSystem_RunInitScript(fieldSystem, INIT_SCRIPT_ON_LOAD);
        break;
    case FIELD_MAP_INIT_STATE_LOAD:
        InitGraphicsAndManagers(fieldSystem);
        AreaDataManager_Load(fieldSystem->areaDataManager);

        fieldSystem->mapPropManager = MapPropManager_New(HEAP_ID_FIELD1);

        SecretBase_LoadProps(fieldSystem);
        FieldSystem_InitLandManager(fieldSystem);
        ov5_021D1878(fieldSystem);
        ov5_021D1968(fieldSystem);

        {
            u16 weather = FieldOverworldState_GetWeather(SaveData_GetFieldOverworldState(fieldSystem->saveData));
            ov5_021D5F24(fieldSystem->unk_04->unk_0C, weather);
        }

        FieldBGM_PlayEffectiveForMapHeader(fieldSystem, fieldSystem->location->mapHeaderID);
        FieldSystem_RunInitScript(fieldSystem, INIT_SCRIPT_ON_RESUME);

        fieldSystem->unk_04->hBlankSystem = HBlankSystem_New(HEAP_ID_FIELD1);
        HBlankSystem_Start(fieldSystem->unk_04->hBlankSystem);
        fieldSystem->unk_04->unk_20 = ov5_021EF4BC(HEAP_ID_FIELD1, fieldSystem->unk_04->hBlankSystem);
        break;
    case FIELD_MAP_INIT_STATE_BOTTOM_SCREEN:
        FieldSystem_InitBottomScreen(fieldSystem);
        break;
    case FIELD_MAP_INIT_STATE_DONE:
        if (FieldSystem_IsBottomScreenRunningDummy(fieldSystem)) {
            fieldSystem->runningFieldMap = TRUE;
            ret = TRUE;
        }
        break;
    }

    (*state)++;
    return ret;
}

BOOL FieldMap_Main(ApplicationManager *appMan, int *param1);

BOOL FieldMap_Exit(ApplicationManager *appMan, int *param1);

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
