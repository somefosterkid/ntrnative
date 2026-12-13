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
void ov5_021EAF1C(UnkStruct_ov5_021EAE78 *param0);
void ov5_021EAF90(ListMenu *param0, u32 param1, u8 param2);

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

BOOL ov5_021EAC44(UnkStruct_ov5_021EAE78 *param0)
{
    TrainerInfo *v0;
    int v1 = ListMenu_ProcessInput(param0->unk_04);

    switch (v1) {
    case 0xffffffff:
        return 0;
    case 0xfffffffe:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        v0 = CommInfo_TrainerInfo(param0->unk_8C);
        StringTemplate_SetPlayerName(param0->unk_38, 0, v0);
        ov5_021EAE78(param0, 35);
        param0->unk_48 = 6;
        break;
    default:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        param0->unk_90 = v1;

        WiFiList *v2 = SaveData_GetWiFiList(param0->saveData);
        TrainerInfo *v3 = TrainerInfo_New(HEAP_ID_FIELD1);

        TrainerInfo_SetName(v3, sub_0202AEF0(v2, v1));
        StringTemplate_SetPlayerName(param0->unk_38, 0, v3);
        Heap_Free(v3);

        ov5_021EAE78(param0, 36);
        param0->unk_48 = 10;
        break;
    }

    Window_EraseStandardFrame(&param0->unk_20, 0);
    Window_Remove(&param0->unk_20);
    ListMenu_Free(param0->unk_04, NULL, NULL);
    StringList_Free(param0->unk_00);

    return 0;
}

BOOL ov5_021EACFC(UnkStruct_ov5_021EAE78 *param0)
{
    if (Text_IsPrinterActive(param0->unk_40) == 0) {
        param0->unk_44 = Menu_MakeYesNoChoice(param0->fieldSystem->bgConfig, &Unk_ov5_021FAF00, 1024 - (18 + 12) - 9, 11, 4);
        param0->unk_48 = 11;
    }

    return 0;
}

BOOL ov5_021EAD38(UnkStruct_ov5_021EAE78 *param0);

BOOL ov5_021EADB4(FieldTask *param0);

void ov5_021EAE78(UnkStruct_ov5_021EAE78 *param0, int param1);

void ov5_021EAEE0(UnkStruct_ov5_021EAE78 *param0);

void ov5_021EAF1C(UnkStruct_ov5_021EAE78 *param0);

void ov5_021EAF50(FieldSystem *fieldSystem);

void ov5_021EAF90(ListMenu *param0, u32 param1, u8 param2);
