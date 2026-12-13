#include "global.h"

#include "bg_window.h"
#include "filesystem.h"
#include "pm_string.h"
#include "pokemon_types_def.h"
#include "pokepic.h"
#include "sys_task.h"
#include "heap.h"
#include "sys_task_api.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "gf_gfx_planes.h"
#include "overlay_102_easy_chat_app.h"
#include "sprite.h"
#include "mail_misc.h"
#include "overlay_102_easy_chat_categories_context.h"
#include "message_printer.h"
#include "touch_hitbox_controller.h"
#include "overlay_102_app_021e937c.h"
#include "overlay_102_app_021ebc34.h"

struct BoxApplication;
struct BoxApplicationManager;
struct BoxCompareGraphics;
struct BoxDialGraphics;
struct BoxGraphics;
struct BoxItemIconGraphics;
struct EasyChatApp;
struct EasyChatWordList;
struct MessagePrinter;
struct MsgData;
struct Pokepic;
struct PokepicManager;
struct SpriteList;
struct MessageFormat;
struct UnkStruct_ov20_021D2128_t;
struct EasyChatSentenceView;
struct UnkStruct_ov20_021D3980_t;
struct UnkStruct_ov20_021D4210_t;
struct UnkStruct_ov20_021D4AD4_t;
#include "notwin/hg_box_graphics.h"
typedef struct UnkStruct_ov20_021D2128_t UnkStruct_ov20_021D2128;
typedef struct EasyChatWordList EasyChatWordList;
typedef struct EasyChatSentenceView EasyChatSentenceView;
typedef struct UnkStruct_ov20_021D3980_t UnkStruct_ov20_021D3980;
typedef struct UnkStruct_ov20_021D4210_t UnkStruct_ov20_021D4210;
typedef struct UnkStruct_ov20_021D4AD4_t UnkStruct_ov20_021D4AD4;
struct UnkStruct_ov20_021D2128_t {
    SysTask *unk_00;
    SysTask *unk_04;
    SysTask *unk_08[4];
    const EasyChatApp *unk_18;
    const EasyChatWordList *unk_1C;
    BgConfig *unk_20;
    SpriteList *unk_24;
    G2dRenderer unk_28;
    NNSG2dImageProxy unk_1B4[2];
    NNSG2dImagePaletteProxy unk_1FC[2];
    NNSG2dCellDataBank *unk_224[2];
    NNSG2dCellAnimBankData *unk_22C[2];
    void *unk_234[2];
    void *unk_23C[2];
    EasyChatSentenceView *unk_244;
    UnkStruct_ov20_021D3980 *unk_248;
    EasyChatCategoriesContext *unk_24C;
    UnkStruct_ov20_021D4210 *unk_250;
    UnkStruct_ov20_021D4AD4 *unk_254;
};
typedef struct {
    UnkStruct_ov20_021D2128 *unk_00;
    const EasyChatApp *unk_04;
    const EasyChatWordList *unk_08;
    u32 unk_0C;
    int unk_10;
    int unk_14;
} UnkStruct_ov20_021D2238;

BOOL ov102_021E9464(BoxGraphics *boxGraphics);
BOOL ov102_021E947C(UnkStruct_ov20_021D2128 *param0, int param1);

BOOL ov102_021E9464(BoxGraphics *boxGraphics) {
    for (int i = 0; i < 4; i++) {
        if (boxGraphics->taskSlots[i] != 0L) {
            return 0;
        }
    }

    return 1;
}

BOOL ov102_021E947C(UnkStruct_ov20_021D2128 *param0, int param1) {
    int v0;

    for (v0 = 0; v0 < 4; v0++) {
        if (param0->unk_08[v0] != 0L) {
            UnkStruct_ov20_021D2238 *v1 = SysTask_GetData(param0->unk_08[v0]);

            if (v1->unk_0C == param1) {
                return 0;
            }
        }
    }

    return 1;
}