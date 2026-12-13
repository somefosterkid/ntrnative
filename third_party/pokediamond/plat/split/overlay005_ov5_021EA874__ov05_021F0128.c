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

BOOL ov05_021EFBF8(UnkStruct_ov5_021EAE78 *param0);
BOOL ov05_021EFC74(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFD40(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFD7C(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFDF0(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFE2C(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFE70(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFEAC(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFEDC(UnkStruct_ov5_021EAE78 *param0);
void ov05_021EFFC8(UnkStruct_ov5_021EAE78 *param0);
void ov05_021F0080(UnkStruct_ov5_021EAE78 *param0);
void ov05_021F00BC(UnkStruct_ov5_021EAE78 *param0);
void ov05_021F0290(UnkStruct_ov5_021EAE78 *param0);

BOOL ov05_021F0128(FieldTask *param0)
{
    UnkStruct_ov5_021EAE78 *v0 = FieldTask_GetEnv(param0);
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);

    switch (v0->unk_48) {
    case 0:
        if (ov05_021EFBF8(v0)) {
            v0->unk_48 = 12;
        }
        break;
    case 1:
        if (ov05_021EFC74(v0)) {
            v0->unk_48 = 12;
        }
        break;
    case 2:
        ov05_021EFD40(v0);
        break;
    case 3:
        ov05_021EFD7C(v0);
        break;
    case 4:
        ov05_021EFDF0(v0);
        break;
    case 5:
        ov05_021EFE2C(v0);
        break;
    case 6:
        ov05_021EFE70(v0);
        break;
    case 7:
        ov05_021EFEAC(v0);
        break;
    case 8:
        ov05_021EFEDC(v0);
        break;
    case 9:
        ov05_021EFFC8(v0);
        break;
    case 10:
        ov05_021F0080(v0);
        break;
    case 11:
        ov05_021F00BC(v0);
        break;
    case 12:
        ov05_021F0290(v0);
        Heap_Free(v0);
        FieldSystem_ResumeProcessing();
        return 1;
    }

    return 0;
}
