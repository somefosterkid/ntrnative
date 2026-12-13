/* ov05_021F57F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "field/field_system.h"
#include "field_task.h"
#include "global/assert.h"
#include "gx_layers.h"
#include "map_header.h"
#include "nitro/gx/g2.h"
#include "nitro/gx/gx.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay006/wild_encounters.h"
#include "player_avatar.h"
#include "script_manager.h"
#include "terrain_collision_manager.h"

#include "../notwin/ov05_021F57EC.h"

UnkStruct_ov5_021D1BEC *ov5_021F01F0(FieldSystem *fieldSystem);
void ov5_021F0218(UnkStruct_ov5_021D1BEC *param0);
BOOL ov5_021F0220(UnkStruct_ov5_021D1BEC *param0);
UnkStruct_ov5_021D1BEC *ov5_021F022C(FieldSystem *fieldSystem);
void ov5_021F0300(FieldSystem *fieldSystem);
void ov5_021F0310(FieldSystem *fieldSystem);
void ov5_021F0374(FieldSystem *fieldSystem);
BOOL ov5_021F0408(FieldSystem *fieldSystem);
BOOL ov5_021F0438(FieldSystem *fieldSystem);
void ov5_021F0468(UnkStruct_ov5_021F0468 *param0);

BOOL ov05_021F57F0(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    UnkStruct_ov5_021F0468 *v1 = FieldTask_GetEnv(param0);

    switch (v1->unk_08) {
    case 0:
        if (ov5_021F0438(fieldSystem) == 1) {
            v1->unk_08 = 1;
            v1->unk_04 = ov5_021F0408(fieldSystem);

            if (v1->unk_04) {
                ov5_021F0300(fieldSystem);
            }
        } else {
            v1->unk_08 = 7;
            v1->unk_0A = 20;
        }
        break;
    case 1:
        v1->unk_00 = ov5_021F01F0(fieldSystem);
        v1->unk_08 = 2;
        Bg_SetPriority(BG_LAYER_MAIN_2, 0);
        GXLayers_EngineAToggleLayers((GX_PLANEMASK_BG2), 1);
        break;
    case 2:
        if (ov5_021F0220(v1->unk_00)) {
            v1->unk_0A = 22;
            v1->unk_08 = 3;
        }
        break;
    case 3:
        v1->unk_0A--;

        if (MapHeader_HasWildEncounters(fieldSystem->location->mapHeaderID)) {
            if (v1->unk_0A < 0) {
                {
                    u8 v3;
                    int v4, v5;

                    v4 = PlayerAvatar_GetXPos(fieldSystem->playerAvatar);
                    v5 = PlayerAvatar_GetZPos(fieldSystem->playerAvatar);
                    v3 = TerrainCollisionManager_GetTileBehavior(fieldSystem, v4, v5);

                    if (WildEncounters_TileHasEncounterRate(fieldSystem, v3)) {
                        v1->unk_08 = 6;
                    } else {
                        v1->unk_08 = 4;
                    }
                }
            }
        } else {
            v1->unk_08 = 4;
        }
        break;
    case 4:
        ov5_021F0218(v1->unk_00);
        v1->unk_00 = ov5_021F022C(fieldSystem);
        v1->unk_08 = 5;
        break;
    case 5:
        if (ov5_021F0220(v1->unk_00)) {
            GXLayers_EngineAToggleLayers((GX_PLANEMASK_BG2), 0);
            G2_BlendNone();
            Bg_SetPriority(BG_LAYER_MAIN_2, 3);
            v1->unk_08 = 8;
        }
        break;
    case 6: {
        BOOL v6;

        ov5_021F0468(v1);

        if (v1->unk_04) {
            ov5_021F0374(fieldSystem);
        }

        v6 = WildEncounters_TrySweetScentEncounter(fieldSystem, param0);
        GF_ASSERT(v6);
    } break;
    case 7:
        v1->unk_0A--;

        if (v1->unk_0A < 0) {
            ScriptManager_Start(param0, SCRIPT_ID(COMMON_SCRIPTS, 29), NULL, NULL);
            v1->unk_08 = 9;
        }
        break;
    case 8:
        ScriptManager_Start(param0, SCRIPT_ID(COMMON_SCRIPTS, 28), NULL, NULL);
        v1->unk_08 = 9;
        break;
    case 9:
        ov5_021F0468(v1);

        if (v1->unk_04) {
            ov5_021F0310(fieldSystem);
        }
        return 1;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return 0;
}
