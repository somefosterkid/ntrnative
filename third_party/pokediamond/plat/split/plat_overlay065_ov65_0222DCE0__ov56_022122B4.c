#include "overlay065/ov65_0222DCE0.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "generated/journal_online_events.h"

#include "struct_decls/struct_02012B20_decl.h"
#include "struct_decls/wi_fi_list.h"
#include "struct_defs/battle_frontier.h"
#include "struct_defs/struct_020127E8.h"
#include "struct_defs/struct_0207DFAC.h"
#include "struct_defs/struct_0207E060.h"
#include "struct_defs/wi_fi_history.h"

#include "nintendo_wfc/main.h"
#include "overlay065/ov65_02235060.h"
#include "overlay065/struct_ov65_0222E99C.h"
#include "overlay065/struct_ov65_0222EBE0_decl.h"
#include "overlay065/struct_ov65_0222EBE0_t.h"
#include "overlay065/struct_ov65_0222F6EC.h"
#include "overlay065/struct_ov65_02234E50.h"
#include "overlay065/struct_ov65_022354D8.h"
#include "overlay098/struct_ov98_02247168.h"

#include "assert.h"
#include "bag.h"
#include "battle_frontier_save.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "enums.h"
#include "error_handling.h"
#include "font.h"
#include "game_options.h"
#include "game_overlay.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "journal.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "party.h"
#include "pltt_transfer.h"
#include "poffin.h"
#include "pokedex.h"
#include "pokemon.h"
#include "render_oam.h"
#include "render_text.h"
#include "render_window.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "system_flags.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "trainer_info.h"
#include "unk_02012744.h"
#include "unk_02030CE8.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"
#include "unk_0203909C.h"
#include "unk_0207DFAC.h"
#include "unk_0209C390.h"
#include "vars_flags.h"
#include "vram_transfer.h"
#include "wifi_history_save_data.h"
#include "wifi_list.h"
#include "wifi_overlays.h"

FS_EXTERN_OVERLAY(overlay63);

typedef struct {
    u32 unk_00;
    u32 unk_04;
} UnkStruct_ov65_02239CDC;

static UnkStruct_0207E060 *ov65_02234FA8(UnkStruct_ov65_0222EBE0 *param0, u32 param1);
static u8 ov65_02234FC4(int param0);
static BOOL ov65_02234FCC(UnkStruct_ov65_0222EBE0 *param0, int param1, int param2);
static void ov65_0222E5E0(void *param0);
void ov65_0222E618(void);
static void ov65_0222E638(BgConfig *param0);
static void ov65_0222EBE0(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_0222EC2C(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_0222EC5C(BgConfig *param0);
void ov65_0222ECA8(UnkStruct_ov65_0222EBE0 *param0, NARC *param1);
void ov65_0222EDD0(void);
void ov65_0222EE18(UnkStruct_ov65_0222EBE0 *param0, NARC *param1);
void ov65_0222EE8C(UnkStruct_ov65_0222EBE0 *param0);
void ov65_0222EE98(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_0222E87C(UnkStruct_ov65_0222EBE0 *param0, UnkStruct_ov65_022354D8 *param1);
static void ov65_0222E8A8(UnkStruct_ov65_0222EBE0 *param0, UnkStruct_ov65_022354D8 *param1);
static int ov65_02230164(UnkStruct_ov65_0222EBE0 *param0);
static UnkStruct_ov65_022354D8 *ov65_0222E8D4(UnkStruct_ov65_0222EBE0 *param0, u32 param1);
static void ov65_0222E90C(BgConfig *param0, UnkStruct_ov65_0222E99C *param1, NARC *param2, u32 param3);
static void ov65_0222E99C(UnkStruct_ov65_0222E99C *param0);
static void ov65_0222E9C0(BgConfig *param0, UnkStruct_ov65_0222E99C *param1, u32 param2, u8 param3, u8 param4, u32 param5, u32 param6);
static void ov65_0222EA38(BgConfig *param0, UnkStruct_ov65_0222E99C *param1, u32 param2, u8 param3, u8 param4, u32 param5);
static void ov65_0222EAD0(Window *param0, UnkStruct_ov65_0222E99C *param1, u16 param2, u16 param3, u32 param4, u32 param5);
static void ov65_0222EB1C(Window *param0, UnkStruct_ov65_0222E99C *param1, u16 param2, u16 param3, u32 param4);
static int ov65_0222EBAC(u32 param0);
static int ov65_0222EBB8(void);
static void ov65_02232F90(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_02232FB0(UnkStruct_ov65_0222EBE0 *param0, u32 param1, enum HeapID heapID);
static BOOL ov65_02232FCC(const UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02232FE0(UnkStruct_ov65_0222EBE0 *param0, NARC *param1, enum HeapID heapID);
static void ov65_02233068(UnkStruct_ov65_0222EBE0 *param0);
static u32 ov65_022330C0(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_022331E0(UnkStruct_ov65_0222EBE0 *param0);
static BOOL ov65_02233208(UnkStruct_ov65_0222EBE0 *param0, u32 param1);
static u32 ov65_02233240(const UnkStruct_ov65_0222EBE0 *param0);
static void ov65_0223324C(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_0223327C(UnkStruct_ov65_0222EBE0 *param0, u32 param1);
static void ov65_02233638(UnkStruct_ov65_0222EBE0 *param0, u32 param1, u32 param2);
static void ov65_0223366C(UnkStruct_ov65_0222EBE0 *param0, u32 param1);
static u32 ov65_0223368C(const UnkStruct_ov65_0222EBE0 *param0, u32 param1);
static void ov65_022336A4(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_022336C4(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_022332C4(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov65_02234A10(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_022332FC(UnkStruct_ov65_0222EBE0 *param0, NARC *param1, enum HeapID heapID);
static void ov65_02233570(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_022335F8(NNSG2dScreenData *param0, u8 param1);
static void ov65_022336D4(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_0223370C(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02233874(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_02233940(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_02233E20(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_02233EF0(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_0223416C(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_022342A8(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_022343CC(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_0223449C(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);
static void ov65_02234628(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02234694(UnkStruct_ov65_0222EBE0 *param0, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5);
static void ov65_022346C4(UnkStruct_ov65_0222EBE0 *param0, String *param1, u32 param2, u32 param3);
static void ov65_02234708(UnkStruct_ov65_0222EBE0 *param0, u32 param1, u32 param2, u32 param3, u32 param4);
static void ov65_02234788(UnkStruct_ov65_0222EBE0 *param0, u8 param1, u8 param2, u8 param3, u8 param4);
static u32 ov65_0223484C(u32 param0, TextColor *param1);
static void ov65_02234900(UnkStruct_ov65_0222EBE0 *param0, Window *param1, u32 param2, u32 param3, u32 param4);
static void ov65_0223498C(UnkStruct_ov65_0222EBE0 *param0, Window *param1, u32 param2, u32 param3, u32 param4);
static void ov65_02234A68(UnkStruct_ov65_0222EBE0 *param0, NARC *param1, enum HeapID heapID);
static void ov65_02234CFC(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02234D6C(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02234DA0(UnkStruct_ov65_0222EBE0 *param0);
static u32 ov65_02234DD8(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02234E40(u32 param0, enum TouchScreenButtonState param1, void *param2);
static void ov65_02234E50(UnkStruct_ov65_02234E50 *param0, u32 param1);
static BOOL ov65_02234E8C(UnkStruct_ov65_02234E50 *param0, u32 param1, u32 param2, u32 param3);
static void ov65_02234F68(UnkStruct_ov65_0222EBE0 *param0, int param1);
void ov65_0222EF4C(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02232CA8(UnkStruct_ov65_0222EBE0 *param0, int param1);
static void ov65_02232B58(UnkStruct_ov65_0222EBE0 *param0, int param1, BOOL param2);
static void ov65_02232DFC(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02232E58(UnkStruct_ov65_0222EBE0 *param0, int param1);
static void ov65_02232E70(UnkStruct_ov65_0222EBE0 *param0, int param1);
static void ov65_02232F50(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02232DC0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static u32 ov65_022319B8(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_02231A0C(void);
static BOOL ov65_02231A54(void);
static void ov65_02231A74(UnkStruct_ov65_0222EBE0 *param0, u32 unused);
static void ov65_0222F6EC(UnkStruct_ov65_0222EBE0 *param0);
static void ov65_0223500C(UnkStruct_ov65_0222EBE0 *param0, BOOL param1);
static void ov65_0223503C(UnkStruct_ov65_0222EBE0 *param0);
int ov65_0222F010(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F164(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F1A8(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F21C(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F288(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F304(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F3DC(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F7AC(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F7F0(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F7FC(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F808(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F868(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F8AC(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F90C(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222FC48(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222F490(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222FAA0(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222FB44(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222FCB8(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222FCDC(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_0222FFAC(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022302C4(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230634(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230774(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022307B0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230860(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022309D0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230A30(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230AF8(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230BB4(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230C04(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230CAC(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230CB0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230CB4(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232530(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230E04(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230FBC(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02231200(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02231440(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230CF8(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230D20(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230D6C(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022315A4(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022316F0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02231A98(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02231E64(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02231FE0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02231FE4(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232020(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232024(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232028(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022321F4(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_0223229C(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022322DC(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232358(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022323C0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232558(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232564(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022325AC(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022325C4(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232608(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232698(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_022326F0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232734(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_0223278C(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_0223288C(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_0223294C(UnkStruct_ov65_0222EBE0 *param0, int param1);
static BOOL ov65_02232EDC(UnkStruct_ov65_0222EBE0 *param0);
static BOOL ov65_02232F00(UnkStruct_ov65_0222EBE0 *param0);
static BOOL ov65_02232F30(UnkStruct_ov65_0222EBE0 *param0);
static int ov65_022305EC(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02232B28(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02230CB8(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_02231FE8(UnkStruct_ov65_0222EBE0 *param0, int param1);
int ov65_0222FBD0(UnkStruct_ov65_0222EBE0 *param0, int param1);
static int ov65_0223128C(UnkStruct_ov65_0222EBE0 *param0, int param1);

extern const s8 Unk_ov65_0223893C[5];

extern const u8 Unk_ov65_0223892C[3];

extern const u8 Unk_ov65_02238930[3];

extern const TouchScreenHitTable Unk_ov65_0223895C[3];

extern int (*Unk_ov65_02239D2C[72])(UnkStruct_ov65_0222EBE0 *, int);

extern const u8 Unk_ov65_02238934[4];

extern const WindowTemplate Unk_ov65_0223894C;

BOOL ov65_0222DCE0(UnkStruct_ov65_0222EBE0 *param0);

BOOL ov65_0222DCF8(UnkStruct_ov65_0222EBE0 *param0);

BOOL ov65_0222DD1C(UnkStruct_ov65_0222EBE0 *param0);

u32 ov65_0222DD20(UnkStruct_ov65_0222EBE0 *param0, UnkStruct_0207E060 *param1);

BOOL ov65_0222DD64(int param0);

u32 ov65_0222DD94(int param0);

BOOL ov65_0222DDD4(int param0);

BOOL ov65_0222DDFC(int param0);

BOOL ov65_0222DE40(int param0);

BOOL ov65_0222DE68(int param0);

BOOL ov65_0222DEB0(int param0);

int ov65_0222DED4(int param0);

int ov65_0222DF88(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0222DFD4(int param0);

void ov65_0222E01C(UnkStruct_ov65_0222EBE0 *param0);

int ov65_0222E2A8(ApplicationManager *appMan, int *param1);

int ov65_0222E3FC(ApplicationManager *appMan, int *param1);

void ov65_0222E47C(UnkStruct_ov65_0222EBE0 *param0);

int ov65_0222E548(ApplicationManager *appMan, int *param1);

void ov65_0222E5E0(void *param0);

void ov65_0222E618(void)
{
    GXBanks v0 = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_128_B,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_NONE,
        GX_VRAM_TEXPLTT_NONE
    };

    GXLayers_SetBanks(&v0);
}

void ov65_0222E638(BgConfig *param0);

void ov65_0222E87C(UnkStruct_ov65_0222EBE0 *param0, UnkStruct_ov65_022354D8 *param1);

void ov65_0222E8A8(UnkStruct_ov65_0222EBE0 *param0, UnkStruct_ov65_022354D8 *param1);

UnkStruct_ov65_022354D8 *ov65_0222E8D4(UnkStruct_ov65_0222EBE0 *param0, u32 param1);

void ov65_0222E90C(BgConfig *param0, UnkStruct_ov65_0222E99C *param1, NARC *param2, u32 param3);

void ov65_0222E99C(UnkStruct_ov65_0222E99C *param0);

void ov65_0222E9C0(BgConfig *param0, UnkStruct_ov65_0222E99C *param1, u32 param2, u8 param3, u8 param4, u32 param5, u32 param6);

void ov65_0222EA38(BgConfig *param0, UnkStruct_ov65_0222E99C *param1, u32 param2, u8 param3, u8 param4, u32 param5);

void ov65_0222EAD0(Window *param0, UnkStruct_ov65_0222E99C *param1, u16 param2, u16 param3, u32 param4, u32 param5);

void ov65_0222EB1C(Window *param0, UnkStruct_ov65_0222E99C *param1, u16 param2, u16 param3, u32 param4);

int ov65_0222EBAC(u32 param0);

int ov65_0222EBB8(void);

void ov65_0222EBE0(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0222EC2C(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0222EC5C(BgConfig *param0);

void ov65_0222ECA8(UnkStruct_ov65_0222EBE0 *param0, NARC *param1);

void ov65_0222EDD0(void);

void ov65_0222EE18(UnkStruct_ov65_0222EBE0 *param0, NARC *param1);

void ov65_0222EE8C(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0222EE98(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0222EF4C(UnkStruct_ov65_0222EBE0 *param0);

extern const WindowTemplate Unk_ov65_02238944;

extern const WindowTemplate Unk_ov65_02238954;

int ov65_0222F010(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F164(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F1A8(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F21C(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F288(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F304(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F3DC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F490(UnkStruct_ov65_0222EBE0 *param0, int param1);

void ov65_0222F4C4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F5BC(UnkStruct_ov65_0222EBE0 *param0);

int ov65_0222F62C(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0222F6EC(UnkStruct_ov65_0222EBE0 *param0);

int ov65_0222F7AC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F7F0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F7FC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F808(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F868(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F8AC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222F90C(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222FAA0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222FB44(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222FBD0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222FC48(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222FCB8(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0222FCDC(UnkStruct_ov65_0222EBE0 *param0, int param1);

void ov65_0222FD70(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0222FED8(ListMenu *param0, u32 param1, u8 param2);

void ov65_0222FEEC(UnkStruct_ov65_0222EBE0 *param0);

int ov65_0222FFAC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0223012C(UnkStruct_ov65_0222EBE0 *param0);

BOOL ov65_02230140(UnkStruct_ov65_0222EBE0 *param0);

int ov65_02230164(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02230298(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_022302B0(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

int ov65_022302C4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022305EC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230634(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230774(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022307B0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230860(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022309D0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230A30(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230AF8(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230BB4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230C04(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230CAC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230CB0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230CB4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230CB8(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230CF8(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230D20(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230D6C(UnkStruct_ov65_0222EBE0 *param0, int param1);

extern UnkStruct_ov65_02239CDC Unk_ov65_02239CDC[10];

extern UnkStruct_ov65_02239CDC Unk_ov65_02239C38;

extern UnkStruct_ov65_02239CDC Unk_ov65_02239C30;

extern UnkStruct_ov65_02239CDC Unk_ov65_02239C28;

extern UnkStruct_ov65_02239CDC Unk_ov65_02239C20;

extern UnkStruct_ov65_02239CDC Unk_ov65_02239C5C[4];

extern UnkStruct_ov65_02239CDC Unk_ov65_02239C7C[4];

extern UnkStruct_ov65_02239CDC Unk_ov65_02239C9C[4];

extern ListMenuTemplate Unk_ov65_02239CBC;

extern const ListMenuTemplate Unk_ov65_02238AD0;

extern const ListMenuTemplate Unk_ov65_02238AF0;

int ov65_02230E04(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02230FBC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02231200(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0223128C(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02231440(UnkStruct_ov65_0222EBE0 *param0, int param1);

static const struct {
    u32 unk_00;
    u32 unk_04;
} Unk_ov65_02238968[] = {
    { 0x27, (u32)1 },
    { 0x29, (u32)0xfffffffe }
};

extern const ListMenuTemplate Unk_ov65_02238A90;

int ov65_022315A4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022316F0(UnkStruct_ov65_0222EBE0 *param0, int param1);

BOOL ov65_02231978(UnkStruct_0207E060 *param0);

u32 ov65_022319B8(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02231A0C(void);

BOOL ov65_02231A54(void);

void ov65_02231A74(UnkStruct_ov65_0222EBE0 *param0, u32 unused);

int ov65_02231A98(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02231E64(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02231FE0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02231FE4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02231FE8(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232020(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232024(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232028(UnkStruct_ov65_0222EBE0 *param0, int param1);

BOOL ov65_022321A8(UnkStruct_ov65_0222EBE0 *param0);

int ov65_022321F4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0223229C(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022322DC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232358(UnkStruct_ov65_0222EBE0 *param0, int param1);

BOOL ov65_02232390(UnkStruct_ov65_0222EBE0 *param0);

int ov65_022323C0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232530(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232558(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232564(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022325AC(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022325C4(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232608(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232698(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_022326F0(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232734(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0223278C(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0223288C(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_0223294C(UnkStruct_ov65_0222EBE0 *param0, int param1);

int ov65_02232B28(UnkStruct_ov65_0222EBE0 *param0, int param1);

void ov65_02232B58(UnkStruct_ov65_0222EBE0 *param0, int param1, BOOL param2);

void ov65_02232CA8(UnkStruct_ov65_0222EBE0 *param0, int param1);

void ov65_02232DC0(UnkStruct_ov65_0222EBE0 *param0, int param1);

void ov65_02232DFC(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02232E58(UnkStruct_ov65_0222EBE0 *param0, int param1);

void ov65_02232E70(UnkStruct_ov65_0222EBE0 *param0, int param1);

BOOL ov65_02232EDC(UnkStruct_ov65_0222EBE0 *param0);

BOOL ov65_02232F00(UnkStruct_ov65_0222EBE0 *param0);

BOOL ov65_02232F30(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02232F50(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02232F90(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_02232FB0(UnkStruct_ov65_0222EBE0 *param0, u32 param1, enum HeapID heapID);

BOOL ov65_02232FCC(const UnkStruct_ov65_0222EBE0 *param0);

void ov65_02232FE0(UnkStruct_ov65_0222EBE0 *param0, NARC *param1, enum HeapID heapID);

void ov65_02233068(UnkStruct_ov65_0222EBE0 *param0);

u32 ov65_022330C0(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_022331E0(UnkStruct_ov65_0222EBE0 *param0);

BOOL ov65_02233208(UnkStruct_ov65_0222EBE0 *param0, u32 param1);

u32 ov65_02233240(const UnkStruct_ov65_0222EBE0 *param0);

void ov65_0223324C(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0223327C(UnkStruct_ov65_0222EBE0 *param0, u32 param1);

void ov65_022332C4(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov65_022332FC(UnkStruct_ov65_0222EBE0 *param0, NARC *param1, enum HeapID heapID);

void ov65_02233570(UnkStruct_ov65_0222EBE0 *param0);

void ov65_022335F8(NNSG2dScreenData *param0, u8 param1);

void ov65_02233638(UnkStruct_ov65_0222EBE0 *param0, u32 param1, u32 param2);

void ov65_0223366C(UnkStruct_ov65_0222EBE0 *param0, u32 param1);

u32 ov65_0223368C(const UnkStruct_ov65_0222EBE0 *param0, u32 param1);

void ov65_022336A4(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_022336C4(UnkStruct_ov65_0222EBE0 *param0);

void ov65_022336D4(UnkStruct_ov65_0222EBE0 *param0);

void ov65_0223370C(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02233874(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_02233940(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_02233E20(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_02233EF0(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_0223416C(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_022342A8(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_022343CC(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_0223449C(UnkStruct_ov65_0222EBE0 *param0, enum HeapID heapID);

void ov65_02234628(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02234694(UnkStruct_ov65_0222EBE0 *param0, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5);

void ov65_022346C4(UnkStruct_ov65_0222EBE0 *param0, String *param1, u32 param2, u32 param3);

void ov65_02234708(UnkStruct_ov65_0222EBE0 *param0, u32 param1, u32 param2, u32 param3, u32 param4);

void ov65_02234788(UnkStruct_ov65_0222EBE0 *param0, u8 param1, u8 param2, u8 param3, u8 param4);

u32 ov65_0223484C(u32 param0, TextColor *param1);

void ov65_02234900(UnkStruct_ov65_0222EBE0 *param0, Window *param1, u32 param2, u32 param3, u32 param4);

void ov65_0223498C(UnkStruct_ov65_0222EBE0 *param0, Window *param1, u32 param2, u32 param3, u32 param4);

void ov65_02234A10(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02234A68(UnkStruct_ov65_0222EBE0 *param0, NARC *param1, enum HeapID heapID);

void ov65_02234CFC(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02234D6C(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02234DA0(UnkStruct_ov65_0222EBE0 *param0);

u32 ov65_02234DD8(UnkStruct_ov65_0222EBE0 *param0);

void ov65_02234E40(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov65_02234E50(UnkStruct_ov65_02234E50 *param0, u32 param1);

BOOL ov65_02234E8C(UnkStruct_ov65_02234E50 *param0, u32 param1, u32 param2, u32 param3);

void ov65_02234F68(UnkStruct_ov65_0222EBE0 *param0, int param1);

UnkStruct_0207E060 *ov65_02234FA8(UnkStruct_ov65_0222EBE0 *param0, u32 param1);

u8 ov65_02234FC4(int param0);

BOOL ov65_02234FCC(UnkStruct_ov65_0222EBE0 *param0, int param1, int param2);

void ov65_0223500C(UnkStruct_ov65_0222EBE0 *param0, BOOL param1);

void ov65_0223503C(UnkStruct_ov65_0222EBE0 *param0);
