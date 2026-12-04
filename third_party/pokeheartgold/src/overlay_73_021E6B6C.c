#include "global.h"
#include "overlay_73.h"
#include "overlay_73_unk_struct_020961_e8_t.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "field_types_def.h"
#include "filesystem.h"
#include "options.h"
#include "overworld_anim_manager.h"
#include "pm_string.h"
#include "save.h"
#include "sprite.h"
#include "sys_task.h"
#include "unk_02009D48.h"
#include "unk_0200A090.h"
#include "unk_02035900.h"
#include "wild_encounter.h"
#include "msgdata.h"
#include "game_stats.h"
#include "unk_02005D10.h"
#include "unk_02037C94.h"
#include "struct_defs/resdat_narc_structs.h"
#include "overlay_41_sprite_resource_collection.h"
#include "trainer_case.h"
#include "union_room_manager.h"
#include "save_palpad.h"
#include "overlay_80_frontier_brain_encounter.h"

typedef struct MessageBankEntry MessageBankEntry;

typedef struct MessageBank MessageBank;

typedef struct ListMenuCursor ListMenuCursor;

typedef struct StringTemplateArgHeader StringTemplateArgHeader;

typedef struct StringTemplateArg StringTemplateArg;

typedef struct JournalEntryTitle JournalEntryTitle;

typedef struct JournalEntryMon JournalEntryMon;

typedef struct JournalEntryTrainer JournalEntryTrainer;

typedef struct JournalEntry JournalEntry;

typedef struct EncodingSeed EncodingSeed;

struct MessageBankEntry {
    u32 offset;
    u32 length;
};

struct MessageBank {
    u16 count;
    u16 seed;

    MessageBankEntry entries[];
};

struct ListMenuCursor {
    TextColor color;
    String *string;
};

struct StringTemplateArgHeader {
    u8 unused_00;
    u8 unused_01;
    u8 unused_02;
    u8 unused_03;
};

struct StringTemplateArg {
    StringTemplateArgHeader header;
    String *string;
};

struct JournalEntryTitle {
    u32 year : 7;
    u32 month : 4;
    u32 week : 3;
    u32 day : 5;
    u32 mapID : 13;
};

struct JournalEntryMon {
    u8 battleResult;
    u8 stringVariant : 2;
    u8 timeOfDay : 4;
    u8 gender : 2;
    u16 species;
};

struct JournalEntryTrainer {
    u16 standard : 1;
    u16 trainerID : 15;
    u16 mapID;
};

struct JournalEntry {
    JournalEntryTitle title;
    u32 locationEvents[4];
    JournalEntryMon mon;
    JournalEntryTrainer trainer;
    u8 onlineEvents[2][42];
};

struct EncodingSeed {
    u16 byteSum;
    u16 modifier;
};


s32 ov73_021E6B6C(UnkStruct_020961E8 *param0, s32 param1);

void ov73_021E63BC(Window *, String *, s32);
void ov73_021E6B98(UnkStruct_020961E8 *arg0);
s32 ov73_021E6BC8(UnkStruct_020961E8 *arg0, s32 arg1);
void ov73_021EA3D0(SaveData *saveData, const UnkStruct_ov59_021D30E0 *param1);
s32 ov73_021E6BF8(UnkStruct_020961E8 *arg0, s32 arg1);

s32 ov73_021E6C20(UnkStruct_020961E8 *arg0, s32 arg1);
s32 ov73_021E670C(void *, s32);
s32 ov73_021E756C(void *, s32, s32);
s32 ov73_021E6C50(UnkStruct_020961E8 *arg0, s32 arg1);

s32 ov73_021E6B6C(UnkStruct_020961E8 *param0, s32 param1) {
    if ((param0->unk_4ABB == 0) && (sub_02037030(0x73, NULL, 0) == 1)) {
        param0->unk_4ABB = 1;
    }
    return param1;
}

void ov73_021E6B98(UnkStruct_020961E8 *arg0) {
    ReadMsgDataIntoString(arg0->unk_28, 0x12, arg0->unk_48);
    ov73_021E63BC(&arg0->unk_2FC[4], arg0->unk_48, 0);
    Sprite_SetAnimCtrlSeq(arg0->unk_28C[0], 0x25);
    arg0->unk_0C.unk_00 = 1;
}

s32 ov73_021E6BC8(UnkStruct_020961E8 *arg0, s32 arg1) {
    if (sub_0203769C() == 0) {
        sub_02037454();
    }
    if (arg0->unk_4A98 == sub_02037454()) {
        arg0->unk_3A8 = 0x1A;
    }
    return arg1;
}

s32 ov73_021E6BF8(UnkStruct_020961E8 *arg0, s32 arg1) {
    ov73_021EA3D0(arg0->saveData, arg0->unk_FD8);
    arg0->unk_3A8 = 0x1B;
    return arg1;
}

s32 ov73_021E6C20(UnkStruct_020961E8 *arg0, s32 arg1) {
    gSystem.softResetDisabled = 1;
    GameStats_AddScore(arg0->unk_08->gameStats, 0x13);
    sub_02039EAC(&arg0->unk_404);
    arg0->unk_3A8 = 0x1C;
    return arg1;
}

s32 ov73_021E6C50(UnkStruct_020961E8 *arg0, s32 arg1) {
    if (sub_0203769C() == 0) {
        sub_02037454();
    }
    if (sub_02039EB4(arg0->unk_08->saveData, 2, &arg0->unk_404) != 0) {
        StopSE(0x657U, 8);
        ov73_021E756C(arg0, 0xD, 0);
        ov73_021E670C(arg0, 0x1D);
        Sprite_SetAnimCtrlSeq(arg0->unk_28C[0], 0);
        arg0->unk_0C.unk_00 = 0;
        arg0->unk_3B4 = 0;
        gSystem.softResetDisabled = 0;
        arg0->unk_4AA4 = 0;
    }
    return arg1;
}
