#include "pch/global_pch.h"
#define Font_LoadScreenIndicatorsPalette LoadFontPal1
#define LoadMessageBoxGraphics sub_0200CD68
#define LoadStandardWindowGraphics LoadUserFrameGfx1
#define MessageLoader_Init NewMsgDataFromNarc
#define StringTemplate_Default MessageFormat_New
#define String_Init String_New
#define Unk_ov101_021D8588 ov85_021DECE4
#define Window_AddFromTemplate AddWindow
#include "overlay101/ov101_021D0D80.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_defs/struct_0203E348.h"

#include "overlay101/ov101_021D1A28.h"
#include "overlay101/ov101_021D59AC.h"
#include "overlay101/ov101_021D7E48.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D148C.h"
#include "overlay101/struct_ov101_021D1894.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "enums.h"
#include "font.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "overworld_anim_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "vram_transfer.h"

typedef struct {
    UnkStruct_0203E348 *unk_00;
    UnkStruct_ov101_021D13C8 *unk_04;
} UnkStruct_ov101_021D0F3C;

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);
UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);
void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1098(void);
void ov101_021D10B8(BgConfig *param0);
void ov101_021D11A4(BgConfig *param0);
void ov101_021D11D0(void);
void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D150C(void);
void ov101_021D1544(void);
void ov101_021D1550(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D15A4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D15BC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1868(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D186C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1884(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D18B4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18C0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18E4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18F4(SysTask *param0, void *param1);
void ov101_021D197C(void *param0);
void ov101_021D19BC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D19D4(UnkStruct_ov101_021D13C8 *param0);
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const WindowTemplate Unk_ov101_021D8588[1] __asm__("dp_overlay101_ov101_021D0D80_Unk_ov101_021D8588");
#else
extern const WindowTemplate Unk_ov101_021D8588[1];
#endif
void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D0D80(ApplicationManager *appMan, int *param1);

int ov101_021D0E40(ApplicationManager *appMan, int *param1);

int ov101_021D0EE4(ApplicationManager *appMan, int *param1);

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);

UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);

void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1098(void);

void ov101_021D10B8(BgConfig *param0);

void ov101_021D11A4(BgConfig *param0);

void ov101_021D11D0(void);

void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);

void ov85_021D7B28(UnkStruct_ov101_021D13C8 *param0)
{
    int v0;
    UnkStruct_ov101_021D148C *v1 = &param0->unk_408;

    LoadStandardWindowGraphics(param0->unk_43C, BG_LAYER_MAIN_0, 1, 15, 0, HEAP_ID_79);
    LoadMessageBoxGraphics(param0->unk_43C, BG_LAYER_MAIN_0, 1 + (18 + 12), 14, param0->msgBoxFrame, HEAP_ID_79);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(15), HEAP_ID_79);

    v1->unk_00 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 489, HEAP_ID_79);
    v1->unk_04 = StringTemplate_Default(HEAP_ID_79);

    for (v0 = 0; v0 < 1; v0++) {
        Window_AddFromTemplate(param0->unk_43C, &v1->unk_08[v0], &Unk_ov101_021D8588[v0]);
    }

    v1->unk_18 = String_Init(256, HEAP_ID_79);
}

void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D148C(UnkStruct_ov101_021D13C8 *param0, u32 param1);

void ov101_021D14E4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D150C(void);

void ov101_021D1544(void);

void ov101_021D1550(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D15A4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D15BC(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1868(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D186C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1884(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1894(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D1894 param1);

int ov101_021D18B4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D18C0(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D18E4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D18F4(SysTask *param0, void *param1);

void ov101_021D197C(void *param0);

void *ov101_021D1998(u32 param0);

void ov101_021D19BC(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D19D4(UnkStruct_ov101_021D13C8 *param0);

void *ov101_021D19E4(UnkStruct_ov101_021D13C8 *param0, u32 param1, int param2);

extern const WindowTemplate Unk_ov101_021D8588[1];
