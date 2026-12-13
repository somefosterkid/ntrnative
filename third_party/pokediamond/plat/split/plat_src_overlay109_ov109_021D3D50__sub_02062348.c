#include "pch/global_pch.h"
#include "overlay109/ov109_021D3D50.h"

#include <nitro.h>
#include <string.h>

#include "generated/journal_online_events.h"
#include "generated/trainer_score_events.h"

#include "struct_defs/struct_0209BF64.h"
#include "struct_defs/struct_0209C194.h"

#include "overlay109/struct_ov109_021D5140.h"
#include "overlay109/struct_ov109_021D5140_sub1.h"
#include "overlay109/struct_ov109_021D5140_sub2.h"

#include "appearance.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_020363E8.h"
#include "unk_02038ED4.h"
#include "unk_0209BDF8.h"
#include "vram_transfer.h"
#include "wireless_manager.h"

void ov109_021D40A8(void *param0);
void ov109_021D40D0(void);
void ov109_021D40F0(BgConfig *param0);
void ov109_021D41F8(UnkStruct_ov109_021D5140 *param0, NARC *param1);
void ov109_021D4294(UnkStruct_ov109_021D5140 *param0);
void ov109_021D42CC(BgConfig *param0);
void ov109_021D4300(UnkStruct_ov109_021D5140 *param0, NARC *param1);
void ov109_021D43EC(void);
void ov109_021D441C(UnkStruct_ov109_021D5140 *param0, NARC *param1);
void ov109_021D4518(UnkStruct_ov109_021D5140 *param0);
void ov109_021D45F4(UnkStruct_ov109_021D5140 *param0);
void ov109_021D471C(UnkStruct_ov109_021D5140 *param0);
void ov109_021D48D0(UnkStruct_ov109_021D5140 *param0);
void ov109_021D5314(u16 *param0);
BOOL ov109_021D537C(Window *param0, int param1, TextColor param2, UnkStruct_ov109_021D5140 *param3);
BOOL ov109_021D54CC(UnkStruct_ov109_021D5140 *param0);
void ov109_021D55A8(UnkStruct_ov109_021D5140 *param0, int param1, int param2);
int ov109_021D5638(int param0);
void ov109_021D5658(UnkStruct_ov109_021D5140 *param0);
int ov109_021D5360(void);
int ov109_021D548C(void);
u32 ov109_021D54A8(void);
void ov109_021D5488(UnkStruct_ov109_021D5140 *param0);
void ov109_021D46D8(Window *param0, String *param1, int param2);
void ov109_021D48EC(UnkStruct_ov109_021D5140 *param0, int param1);
void ov109_021D5668(UnkStruct_ov109_021D5140 *param0);
void ov109_021D577C(UnkStruct_ov109_021D5140 *param0, NARC *param1);
void ov109_021D5824(UnkStruct_ov109_021D5140 *param0);
void ov109_021D57E0(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);
void ov109_021D4044(SysTask *param0, void *param1);
int sub_02062348(UnkStruct_ov109_021D5140 *param0);
void ov109_021D5858(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D58AC(UnkStruct_ov109_021D5140 *param0, int param1);
void ov109_021D47B8(UnkStruct_ov109_021D5140 *param0);
int ov109_021D474C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D478C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4C4C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4C7C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4CA8(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4B94(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4B64(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4950(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4980(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4AA8(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4AC0(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4B44(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4D9C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4DBC(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4DF8(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4E28(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4ED8(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4F4C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4F6C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4FAC(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4FD8(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D48FC(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4FFC(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D5098(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D505C(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D48D4(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4920(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4CC8(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4D20(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4D80(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D4F28(UnkStruct_ov109_021D5140 *param0, int param1);
int ov109_021D510C(UnkStruct_ov109_021D5140 *param0, int param1);
void ov109_021D59A8(SaveData *saveData, const UnkStruct_ov109_021D5140_sub2 *param1);

extern int (*const Unk_ov109_021D5E9C[32])(UnkStruct_ov109_021D5140 *, int);

int ov109_021D3D50(ApplicationManager *appMan, int *param1);

int ov109_021D3EB0(ApplicationManager *appMan, int *param1);

int ov109_021D3F9C(ApplicationManager *appMan, int *param1);

extern const u8 Unk_ov109_021D5DA6[5][2];

void ov109_021D4044(SysTask *param0, void *param1);

void ov109_021D40A8(void *param0);

void ov109_021D40D0(void);

void ov109_021D40F0(BgConfig *param0);

void ov109_021D41F8(UnkStruct_ov109_021D5140 *param0, NARC *param1);

void ov109_021D4294(UnkStruct_ov109_021D5140 *param0);

void ov109_021D42CC(BgConfig *param0);

void ov109_021D4300(UnkStruct_ov109_021D5140 *param0, NARC *param1);

void ov109_021D43EC(void);

void ov109_021D441C(UnkStruct_ov109_021D5140 *param0, NARC *param1);

extern const u16 Unk_ov109_021D5DD0[6][2];

void ov109_021D4518(UnkStruct_ov109_021D5140 *param0);

void ov109_021D45F4(UnkStruct_ov109_021D5140 *param0);

void ov109_021D46D8(Window *param0, String *param1, int param2);

void ov109_021D471C(UnkStruct_ov109_021D5140 *param0);

int ov109_021D474C(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D478C(UnkStruct_ov109_021D5140 *param0, int param1);

void ov109_021D47B8(UnkStruct_ov109_021D5140 *param0);

void ov109_021D48D0(UnkStruct_ov109_021D5140 *param0);

int ov109_021D48D4(UnkStruct_ov109_021D5140 *param0, int param1);

void ov109_021D48EC(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D48FC(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4920(UnkStruct_ov109_021D5140 *param0, int param1);

extern const WindowTemplate Unk_ov109_021D5D94;

int ov109_021D4950(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4980(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4AA8(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4AC0(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4B44(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4B64(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4B94(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4C4C(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4C7C(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4CA8(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4CC8(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4D20(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4D80(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4D9C(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4DBC(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4DF8(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4E28(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4ED8(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4F28(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4F4C(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4F6C(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4FAC(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4FD8(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D4FFC(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D505C(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D5098(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D510C(UnkStruct_ov109_021D5140 *param0, int param1);

void ov109_021D5140(UnkStruct_ov109_021D5140 *param0, int param1, u8 param2);

void ov109_021D5258(UnkStruct_ov109_021D5140 *param0, int param1, u8 param2);

void ov109_021D5314(u16 *param0);

int ov109_021D5360(void);

BOOL ov109_021D537C(Window *param0, int param1, TextColor param2, UnkStruct_ov109_021D5140 *param3);

void ov109_021D5488(UnkStruct_ov109_021D5140 *param0);

int ov109_021D548C(void);

u32 ov109_021D54A8(void);

BOOL ov109_021D54CC(UnkStruct_ov109_021D5140 *param0);

void ov109_021D55A8(UnkStruct_ov109_021D5140 *param0, int param1, int param2);

int ov109_021D5638(int param0);

void ov109_021D5658(UnkStruct_ov109_021D5140 *param0);

void ov109_021D5668(UnkStruct_ov109_021D5140 *param0);

void ov109_021D577C(UnkStruct_ov109_021D5140 *param0, NARC *param1);

extern const u16 Unk_ov109_021D5D9C[5];

void ov109_021D57E0(NNSG2dCharacterData *param0[2], NNSG2dPaletteData *param1[2], int param2, int param3, int param4);

void ov109_021D5824(UnkStruct_ov109_021D5140 *param0);

int sub_02062348(UnkStruct_ov109_021D5140 *param0)
{
    return TEXT_SPEED_FAST;
}

void ov109_021D5858(UnkStruct_ov109_021D5140 *param0, int param1);

int ov109_021D58AC(UnkStruct_ov109_021D5140 *param0, int param1);

void ov109_021D59A8(SaveData *saveData, const UnkStruct_ov109_021D5140_sub2 *param1);
