#include "pch/global_pch.h"
#define Bg_CopyToTilemapRect CopyToBgTilemapRect
#define Text_AddPrinterWithParamsAndColor AddTextPrinterParameterized2
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_ScheduleCopyToVRAM ScheduleWindowCopyToVram
#include "pch/global_pch.h"
#include "overlay056/ov56_022561C0.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_0203330C.h"
#include "struct_defs/struct_0205C22C.h"
#include "struct_defs/struct_0205C924.h"
#include "struct_defs/struct_0205C95C.h"

#include "field/field_system.h"
#include "overlay056/struct_ov56_02256468_decl.h"

#include "bg_window.h"
#include "easy_chat_sentence.h"
#include "field_message.h"
#include "field_task.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "message_util.h"
#include "pal_pad.h"
#include "save_player.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"
#include "trainer_info.h"
#include "union_room.h"
#include "unk_02033200.h"

FS_EXTERN_OVERLAY(overlay56);

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
} UnkStruct_ov56_02256294;

typedef struct {
    Window unk_00;
    Window unk_10;
    Window unk_20;
    int unk_30;
    int unk_34;
} UnkStruct_ov56_022562EC;

struct UnkStruct_ov56_02256468_t {
    int unk_00;
    UnkStruct_0205C22C *unk_04;
    UnionRoomManager *unk_08;
    FieldSystem *fieldSystem;
    TrainerInfo *unk_10;
    BgConfig *unk_14;
    StringTemplate *unk_18;
    MessageLoader *unk_1C;
    u16 *unk_20;
    NNSG2dScreenData *unk_24;
    SpriteList *unk_28;
    G2dRenderer unk_2C;
    SpriteResourceCollection *unk_1B8[4];
    SpriteResource *unk_1C8[4];
    SpriteResourcesHeader unk_1D8;
    Sprite *unk_1FC[8];
    int unk_21C;
    int unk_220;
    int unk_224;
    int unk_228;
    UnkStruct_ov56_022562EC unk_22C[3];
    UnkStruct_0205C95C *unk_2D4;
    UnkStruct_ov56_02256294 unk_2D8;
    int unk_2E0;
    int unk_2E4;
    BOOL unk_2E8;
    SysTask *unk_2F8;
};

void ov51_022548F0(UnkStruct_ov56_02256468 *param0);
void ov56_022564E4(BgConfig *param0);
void ov56_02256508(BgConfig *param0);
void ov56_02256634(UnkStruct_ov56_02256468 *param0);
void ov56_02256704(UnkStruct_ov56_02256468 *param0);
void ov56_022562EC(BgConfig *param0, UnkStruct_ov56_022562EC *param1);
void ov56_022563E8(UnkStruct_ov56_022562EC *param0);
void ov56_022568E0(UnkStruct_ov56_02256468 *param0);
void ov51_02254E48(UnkStruct_ov56_02256468 *param0, int param1, UnkStruct_0205C924 *param2);
void ov56_02256D04(UnkStruct_ov56_02256468 *param0);
void ov56_022569E0(UnkStruct_ov56_02256468 *param0);
void ov56_02256994(Sprite *param0, int param1);
void ov56_02257098(UnkStruct_ov56_02256468 *param0);
void ov56_02256EE8(UnkStruct_ov56_02256468 *param0, u32 param1, EasyChatSentence *param2, TrainerInfo *param3);
int ov56_02256FC8(UnkStruct_ov56_02256468 *param0, EasyChatSentence *param1, int param2);
int ov56_022567E4(UnkStruct_0205C95C *param0, int param1);
int ov56_022567F0(int param0, int param1);
int ov51_022550B0(UnkStruct_ov56_02256468 *param0);
int ov51_022551E4(UnkStruct_ov56_02256468 *param0);
void ov56_02257100(UnkStruct_ov56_02256468 *param0);
void ov56_02257048(UnkStruct_ov56_02256468 *param0, TrainerInfo *param1, EasyChatSentence *param2, u32 param3);
String *ov51_02255454(PalPad *param0, u32 param1, StringTemplate *param2, MessageLoader *param3, TrainerInfo *param4);
void ov56_02256D64(BgConfig *param0, NNSG2dScreenData *param1, UnkStruct_ov56_022562EC *param2, int param3, int param4, int *param5);
void ov56_0225710C(UnkStruct_ov56_02256468 *param0);
void ov56_0225712C(UnkStruct_ov56_02256468 *param0);
BOOL ov56_02257174(const UnkStruct_ov56_02256468 *param0);
void ov56_0225717C(UnkStruct_ov56_02256468 *param0, BOOL param1);
BOOL ov56_02257184(const UnkStruct_ov56_02256468 *param0);
void ov56_0225718C(UnkStruct_ov56_02256468 *param0, int param1);
void ov56_022571D0(UnkStruct_ov56_02256468 *param0);

void ov51_02254840(SysTask *param0, void *param1);

void ov51_022548F0(UnkStruct_ov56_02256468 *param0);

void ov56_022562EC(BgConfig *param0, UnkStruct_ov56_022562EC *param1);

void ov56_022563E8(UnkStruct_ov56_022562EC *param0);

UnkStruct_ov56_02256468 *ov56_02256410(FieldSystem *fieldSystem);

void ov51_02254AB8(UnkStruct_ov56_02256468 *param0);

void ov56_022564E4(BgConfig *param0);

void ov56_02256508(BgConfig *param0);

void ov56_02256634(UnkStruct_ov56_02256468 *param0);

extern const int Unk_ov56_02257238[3];

void ov56_02256704(UnkStruct_ov56_02256468 *param0);

int ov56_022567E4(UnkStruct_0205C95C *param0, int param1);

int ov56_022567F0(int param0, int param1);

void ov51_02254E48(UnkStruct_ov56_02256468 *param0, int param1, UnkStruct_0205C924 *param2)
{
    param0->unk_22C[param1].unk_30 = param2->unk_10;

    Bg_CopyToTilemapRect(param0->unk_14, 7, 0, param1 * 8, 32, 8, param0->unk_24->rawData, 0, 24 * param0->unk_22C[param1].unk_30, 32, 48);
    Window_FillTilemap(&param0->unk_22C[param1].unk_00, 0x0);
    Window_FillTilemap(&param0->unk_22C[param1].unk_10, 0x0);
    Window_FillTilemap(&param0->unk_22C[param1].unk_20, 0x0);
    Text_AddPrinterWithParamsAndColor(&param0->unk_22C[param1].unk_00, FONT_MESSAGE, param2->unk_00, 0, 2, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Text_AddPrinterWithParamsAndColor(&param0->unk_22C[param1].unk_10, FONT_MESSAGE, param2->unk_04, 0, 6, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Window_ScheduleCopyToVRAM(&param0->unk_22C[param1].unk_00);
    Window_ScheduleCopyToVRAM(&param0->unk_22C[param1].unk_10);

    if (param2->unk_08) {
        Text_AddPrinterWithParamsAndColor(&param0->unk_22C[param1].unk_20, FONT_MESSAGE, param2->unk_08, 0, 2, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    }

    Window_ScheduleCopyToVRAM(&param0->unk_22C[param1].unk_20);
}

void ov56_022568E0(UnkStruct_ov56_02256468 *param0);

extern const TouchScreenRect Unk_ov56_02257264[7];

extern const TouchScreenRect Unk_ov56_02257250[5];

void ov56_02256994(Sprite *param0, int param1);

void ov56_022569E0(UnkStruct_ov56_02256468 *param0);

int ov51_022550B0(UnkStruct_ov56_02256468 *param0);

int ov51_022551E4(UnkStruct_ov56_02256468 *param0);

void ov56_02256C84(UnkStruct_ov56_02256468 *param0);

void ov56_02256D04(UnkStruct_ov56_02256468 *param0);

extern const int Unk_ov56_02257244[3];

void ov56_02256D64(BgConfig *param0, NNSG2dScreenData *param1, UnkStruct_ov56_022562EC *param2, int param3, int param4, int *param5);

String *ov51_02255454(PalPad *param0, u32 param1, StringTemplate *param2, MessageLoader *param3, TrainerInfo *param4);

void ov56_02256EE8(UnkStruct_ov56_02256468 *param0, u32 param1, EasyChatSentence *param2, TrainerInfo *param3);

int ov56_02256FC8(UnkStruct_ov56_02256468 *param0, EasyChatSentence *param1, int param2);

void ov56_02257048(UnkStruct_ov56_02256468 *param0, TrainerInfo *param1, EasyChatSentence *param2, u32 param3);

void ov56_02257098(UnkStruct_ov56_02256468 *param0);

void ov56_02257100(UnkStruct_ov56_02256468 *param0);

void ov56_0225710C(UnkStruct_ov56_02256468 *param0);

void ov56_0225712C(UnkStruct_ov56_02256468 *param0);

BOOL ov56_02257174(const UnkStruct_ov56_02256468 *param0);

void ov56_0225717C(UnkStruct_ov56_02256468 *param0, BOOL param1);

BOOL ov56_02257184(const UnkStruct_ov56_02256468 *param0);

void ov56_0225718C(UnkStruct_ov56_02256468 *param0, int param1);

void ov56_022571D0(UnkStruct_ov56_02256468 *param0);
