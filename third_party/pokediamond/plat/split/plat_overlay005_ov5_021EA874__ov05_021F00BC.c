#include "overlay005/ov5_021EA874.h"

#include <nitro.h>
#include <string.h>

#include "struct_decls/wi_fi_list.h"

#include "field/field_system.h"

#include "bag.h"
#include "battle_frontier_save.h"
#include "bg_window.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_message.h"
#include "field_system.h"
#include "field_task.h"
#include "game_options.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"
#include "trainer_info.h"
#include "unk_0203909C.h"
#include "wifi_list.h"

typedef struct {
    StringList *unk_00;
    ListMenu *unk_04;
    String *unk_08;
    String *unk_0C;
    Window unk_10;
    Window unk_20;
    FieldSystem *fieldSystem;
    SaveData *saveData;
    StringTemplate *unk_38;
    MessageLoader *unk_3C;
    int unk_40;
    Menu *unk_44;
    int unk_48;
    int unk_4C[8];
    int unk_6C[8];
    int unk_8C;
    int unk_90;
} UnkStruct_ov5_021EAE78;

void ov5_021EAE78(UnkStruct_ov5_021EAE78 *param0, int param1);
static void ov5_021EAF1C(UnkStruct_ov5_021EAE78 *param0);
static void ov5_021EAF90(ListMenu *param0, u32 param1, u8 param2);

BOOL ov5_021EA874(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EA8F0(UnkStruct_ov5_021EAE78 *param0);

extern const WindowTemplate Unk_ov5_021FAF00;

BOOL ov5_021EA9BC(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EA9F8(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EAA6C(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EAAA8(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EAAEC(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EAB28(UnkStruct_ov5_021EAE78 *param0);

extern const ListMenuTemplate Unk_ov5_021FAF08;

BOOL ov5_021EAB58(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EAC44(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EACFC(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EAD38(UnkStruct_ov5_021EAE78 *param0)
{
    WiFiList *v0 = SaveData_GetWiFiList(param0->saveData);
    TrainerInfo *v1;
    DWCFriendData *v2;
    String *v3;
    int v4 = Menu_ProcessInputAndHandleExit(param0->unk_44, HEAP_ID_FIELD1);

    if (v4 == 0xffffffff) {
        return 0;
    } else if (v4 == 0) {
        sub_02028468(v0, param0->unk_90);
        sub_02033A70(param0->saveData, param0->unk_8C, 32 - 1, HEAP_ID_FIELD1, 0);
        param0->unk_48 = 1;
    } else {
        v1 = CommInfo_TrainerInfo(param0->unk_8C);
        StringTemplate_SetPlayerName(param0->unk_38, 0, v1);
        ov5_021EAE78(param0, 35);
        param0->unk_48 = 6;
    }

    return 0;
}

BOOL ov5_021EADB4(FieldTask *param0);

void ov5_021EAE78(UnkStruct_ov5_021EAE78 *param0, int param1);

void ov5_021EAEE0(UnkStruct_ov5_021EAE78 *param0);

void ov5_021EAF1C(UnkStruct_ov5_021EAE78 *param0);

void ov5_021EAF50(FieldSystem *fieldSystem);

void ov5_021EAF90(ListMenu *param0, u32 param1, u8 param2);
