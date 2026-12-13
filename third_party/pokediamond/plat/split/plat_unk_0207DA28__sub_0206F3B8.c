#include "unk_0207DA28.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "generated/trainer_score_events.h"

#include "struct_defs/struct_0207DE04.h"

#include "field/field_system.h"
#include "overlay065/ov65_0222DCE0.h"
#include "overlay065/ov65_0223648C.h"
#include "overlay066/struct_ov66_02231134.h"
#include "overlay098/struct_ov98_02247168.h"
#include "overlay115/ov115_02260440.h"
#include "overlay115/struct_ov115_02260440.h"
#include "overlay116/ov116_022604C4.h"
#include "overlay117/ov117_02260440.h"
#include "overlay117/struct_ov117_02260440.h"
#include "wfc_settings/wfc_settings.h"

#include "battle_frontier.h"
#include "communication_system.h"
#include "encounter.h"
#include "field_system.h"
#include "field_task.h"
#include "game_overlay.h"
#include "game_records.h"
#include "heap.h"
#include "poffin_berry_selection_context.h"
#include "system_flags.h"
#include "unk_02038FFC.h"
#include "unk_0203D1B8.h"
#include "vars_flags.h"
#include "wifi_overlays.h"

FS_EXTERN_OVERLAY(overlay65);
FS_EXTERN_OVERLAY(overlay114);
FS_EXTERN_OVERLAY(overlay115);
FS_EXTERN_OVERLAY(overlay116);
FS_EXTERN_OVERLAY(overlay117);

typedef struct {
    UnkStruct_ov98_02247168 *unk_00;
    int unk_04;
    u16 *unk_08;
    u8 unk_0C;
    u8 unk_0D;
    void *unk_10;
    u32 unk_14;
} UnkStruct_0207DE40;

BOOL sub_0207DA28(FieldTask *param0);
static void sub_0207DE04(UnkStruct_0207DE40 *param0, FieldSystem *fieldSystem, enum HeapID heapID, u32 param3);
static u32 sub_0207DE40(UnkStruct_0207DE40 *param0);
static UnkStruct_ov115_02260440 *sub_0207DE90(FieldSystem *fieldSystem, enum HeapID heapID, u32 param2);
static void sub_0207DED8(UnkStruct_ov115_02260440 *param0);
static UnkStruct_ov66_02231134 *sub_0207DEEC(FieldSystem *fieldSystem, enum HeapID heapID, u32 param2);
static void sub_0207DF2C(UnkStruct_ov66_02231134 *param0);
static UnkStruct_ov117_02260440 *sub_0207DF40(FieldSystem *fieldSystem, enum HeapID heapID, u32 param2);
static void sub_0207DF88(UnkStruct_ov115_02260440 *param0);
static void sub_0207DF9C(FieldSystem *fieldSystem);

extern const ApplicationManagerTemplate Unk_020F1B98;

extern const ApplicationManagerTemplate Unk_020F1B88;

extern const u8 Unk_020F1B64[4];

BOOL sub_0207DA28(FieldTask *task);

UnkStruct_0207DE40 *sub_0207DD94(void);

void sub_0207DDC0(FieldTask *param0)
{
    UnkStruct_0207DE40 *v0 = sub_0207DD94();

    v0->unk_00->unk_04 = 2;
    FieldTask_InitCall(param0, sub_0207DA28, v0);
}

void sub_0207DDE0(FieldTask *param0, u16 *param1)
{
    UnkStruct_0207DE40 *v0 = sub_0207DD94();

    v0->unk_00->unk_04 = 1;
    v0->unk_08 = param1;

    FieldTask_InitCall(param0, sub_0207DA28, v0);
}

void sub_0207DE04(UnkStruct_0207DE40 *param0, FieldSystem *fieldSystem, enum HeapID heapID, u32 param3);

u32 sub_0207DE40(UnkStruct_0207DE40 *param0);

UnkStruct_ov115_02260440 *sub_0207DE90(FieldSystem *fieldSystem, enum HeapID heapID, u32 param2);

void sub_0207DED8(UnkStruct_ov115_02260440 *param0);

UnkStruct_ov66_02231134 *sub_0207DEEC(FieldSystem *fieldSystem, enum HeapID heapID, u32 param2);

void sub_0207DF2C(UnkStruct_ov66_02231134 *param0);

UnkStruct_ov117_02260440 *sub_0207DF40(FieldSystem *fieldSystem, enum HeapID heapID, u32 param2);

void sub_0207DF88(UnkStruct_ov115_02260440 *param0);

void sub_0207DF9C(FieldSystem *fieldSystem);
