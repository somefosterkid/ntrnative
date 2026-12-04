#include "global.h"
#include "overlay_74_gbamigrator.h"
#include "sprite_resources_header.h"

#include "constants/heap.h"

#include "message_format.h"
#include "pm_string.h"
#include "bg_window.h"
#include "options.h"
#include "save.h"
#include "touchscreen.h"
#include "unk_0200A090.h"
#include "unk_0200B150.h"
#include "vram_transfer_manager.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "yes_no_prompt.h"
#include "overlay_74_unk_struct_ov97_0223f434.h"
#include "overlay_80_frontier_brain_encounter.h"

void ConvertRSStringToDPStringInternational(const u8 *, u16 *, u32, u32);

u16 PmAgbCartridge_GetLanguage(void);

void *ov74_02233F84(void);

extern u32 ov74_0223C980;

struct MessageFormat;
struct PlayerProfile;
struct YesNoPrompt;
typedef u16 charcode_t;
void ov74_02233024(void *param0);

void ov74_02231A1C(GBAMigrator *migrator, UnkStruct_ov97_02233DAC *param1, int param2);
void ov74_02232B18(GBAMigrator *migrator);
void ov74_02232F5C(GBAMigrator *param_1);
void ov74_02232F9C(GBAMigrator *param_1);

void ov74_02232F9C(GBAMigrator *param_1) {
    void *uVar1;
    u32 uVar2;
    MessageFormat *messageFormat;
    String *string;
    u16 auStack_20[8];

    uVar1 = ov74_02233F84();
    uVar2 = PmAgbCartridge_GetLanguage();
    ConvertRSStringToDPStringInternational(uVar1, auStack_20, 8, uVar2);
    messageFormat = MessageFormat_New(HEAP_ID_76);
    string = String_New(8, HEAP_ID_76);
    CopyU16ArrayToString(string, auStack_20);
    BufferString(messageFormat, 1, string, 0, 1, 2);
    ov74_02232B18(param_1);
    param_1->unk_42C.messageEntryID = *(s32 *)(&ov74_0223C980 + param_1->gbaVersion);
    param_1->unk_42C.unk_40 = messageFormat;
    ov74_02231A1C(param_1, &param_1->unk_42C, 0x18);
    String_Delete(string);
    MessageFormat_Delete(messageFormat);
    ov74_02232F5C(param_1);
    return;
}

void ov74_02233024(void *param0) {
    GBAMigrator *migrator = (GBAMigrator *)param0;

    if (migrator->unk_12664) {
        migrator->unk_12664();
        migrator->unk_12664 = NULL;
    }

    GF_RunVramTransferTasks();
    OamManager_ApplyAndResetBuffers();
    DoScheduledBgGpuUpdates(migrator->bgConfig);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
