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
    u8 unk_2EC;
    s8 unk_2ED;
    u8 unk_2EE;
    u8 unk_2EF;
    BOOL unk_2F0;
    u16 unk_2F4[2];
    SysTask *unk_2F8;
};

static void ov56_02256294(UnkStruct_ov56_02256468 *param0);
static void ov56_022564E4(BgConfig *param0);
static void ov56_02256508(BgConfig *param0);
static void ov56_02256634(UnkStruct_ov56_02256468 *param0);
static void ov56_02256704(UnkStruct_ov56_02256468 *param0);
static void ov56_022562EC(BgConfig *param0, UnkStruct_ov56_022562EC *param1);
static void ov56_022563E8(UnkStruct_ov56_022562EC *param0);
static void ov56_022568E0(UnkStruct_ov56_02256468 *param0);
static void ov56_022567FC(UnkStruct_ov56_02256468 *param0, int param1, UnkStruct_0205C924 *param2);
static void ov56_02256D04(UnkStruct_ov56_02256468 *param0);
static void ov56_022569E0(UnkStruct_ov56_02256468 *param0);
static void ov56_02256994(Sprite *param0, int param1);
void ov56_02257098(UnkStruct_ov56_02256468 *param0);
void ov56_02256EE8(UnkStruct_ov56_02256468 *param0, u32 param1, EasyChatSentence *param2, TrainerInfo *param3);
int ov56_02256FC8(UnkStruct_ov56_02256468 *param0, EasyChatSentence *param1, int param2);
static int ov56_022567E4(UnkStruct_0205C95C *param0, int param1);
static int ov56_022567F0(int param0, int param1);
static int ov56_02256A68(UnkStruct_ov56_02256468 *param0);
static int ov56_02256BC0(UnkStruct_ov56_02256468 *param0);
void ov56_02257100(UnkStruct_ov56_02256468 *param0);
void ov56_02257048(UnkStruct_ov56_02256468 *param0, TrainerInfo *param1, EasyChatSentence *param2, u32 param3);
String *ov56_02256E5C(PalPad *param0, u32 param1, StringTemplate *param2, MessageLoader *param3, TrainerInfo *param4);
static void ov56_02256D64(BgConfig *param0, NNSG2dScreenData *param1, UnkStruct_ov56_022562EC *param2, int param3, int param4, int *param5);
static void ov56_0225710C(UnkStruct_ov56_02256468 *param0);
static void ov56_0225712C(UnkStruct_ov56_02256468 *param0);
static BOOL ov56_02257174(const UnkStruct_ov56_02256468 *param0);
static void ov56_0225717C(UnkStruct_ov56_02256468 *param0, BOOL param1);
static BOOL ov56_02257184(const UnkStruct_ov56_02256468 *param0);
static void ov56_0225718C(UnkStruct_ov56_02256468 *param0, int param1);
static void ov56_022571D0(UnkStruct_ov56_02256468 *param0);

void ov56_022561C0(SysTask *param0, void *param1);

void ov56_02256294(UnkStruct_ov56_02256468 *param0);

void ov56_022562EC(BgConfig *param0, UnkStruct_ov56_022562EC *param1);

void ov56_022563E8(UnkStruct_ov56_022562EC *param0);

UnkStruct_ov56_02256468 *ov56_02256410(FieldSystem *fieldSystem);

void ov56_02256468(UnkStruct_ov56_02256468 *param0);

void ov56_022564E4(BgConfig *param0);

void ov56_02256508(BgConfig *param0);

void ov56_02256634(UnkStruct_ov56_02256468 *param0);

extern const int Unk_ov56_02257238[3];

void ov56_02256704(UnkStruct_ov56_02256468 *param0);

int ov56_022567E4(UnkStruct_0205C95C *param0, int param1);

int ov56_022567F0(int param0, int param1);

void ov56_022567FC(UnkStruct_ov56_02256468 *param0, int param1, UnkStruct_0205C924 *param2);

void ov56_022568E0(UnkStruct_ov56_02256468 *param0);

extern const TouchScreenRect Unk_ov56_02257264[7];

extern const TouchScreenRect Unk_ov56_02257250[5];

void ov56_02256994(Sprite *param0, int param1);

void ov56_022569E0(UnkStruct_ov56_02256468 *param0);

int ov56_02256A68(UnkStruct_ov56_02256468 *param0);

int ov56_02256BC0(UnkStruct_ov56_02256468 *param0);

void ov56_02256C84(UnkStruct_ov56_02256468 *param0);

void ov56_02256D04(UnkStruct_ov56_02256468 *param0);

extern const int Unk_ov56_02257244[3];

void ov56_02256D64(BgConfig *param0, NNSG2dScreenData *param1, UnkStruct_ov56_022562EC *param2, int param3, int param4, int *param5);

String *ov56_02256E5C(PalPad *param0, u32 param1, StringTemplate *param2, MessageLoader *param3, TrainerInfo *param4);

void ov56_02256EE8(UnkStruct_ov56_02256468 *param0, u32 param1, EasyChatSentence *param2, TrainerInfo *param3)
{
    UnkStruct_0205C95C *v0 = param0->unk_2D4;
    PalPad *v1 = param0->unk_04->unk_474;
    int *v2;

    if (v0->unk_348 == 30) {
        v2 = &v0->unk_34C;
    } else {
        v2 = &v0->unk_348;
    }

    if (v0->unk_00[*v2].unk_04 != NULL) {
        String_Free(v0->unk_00[*v2].unk_04);
    }

    if (v0->unk_00[*v2].unk_08 != NULL) {
        String_Free(v0->unk_00[*v2].unk_08);
    }

    String_CopyChars(v0->unk_00[*v2].unk_00, TrainerInfo_Name(param3));

    v0->unk_00[*v2].unk_14 = *param2;
    v0->unk_00[*v2].unk_0C = param1;
    v0->unk_00[*v2].unk_10 = TrainerInfo_Gender(param3);
    v0->unk_00[*v2].unk_04 = EasyChatSentence_ToString(param2, HEAP_ID_89);
    v0->unk_00[*v2].unk_08 = ov56_02256E5C(v1, param1, param0->unk_18, param0->unk_1C, param0->unk_10);

    (*v2)++;

    if (v0->unk_34C == 30) {
        v0->unk_34C = 0;
    }
}

int ov56_02256FC8(UnkStruct_ov56_02256468 *param0, EasyChatSentence *param1, int param2)
{
    int v0, v1;

    if (!EasyChatSentence_IsValid(param1)) {
        return 0;
    }

    for (v0 = 0; v0 < param0->unk_2D4->unk_348; v0++) {
        if (param2 == param0->unk_2D4->unk_00[v0].unk_0C) {
            if (EasyChatSentence_Compare(param1, &param0->unk_2D4->unk_00[v0].unk_14)) {
                break;
            }
        }
    }

    if ((v0 != param0->unk_2D4->unk_348) && (param0->unk_2D4->unk_348 != 0)) {
        return 0;
    }

    if (param2 == param0->unk_2D4->unk_00[v0].unk_0C) {
        (void)0;
    } else if (EasyChatSentence_Compare(param1, &param0->unk_2D4->unk_00[v0].unk_14)) {
        (void)0;
    }

    return 1;
}

void ov56_02257048(UnkStruct_ov56_02256468 *param0, TrainerInfo *param1, EasyChatSentence *param2, u32 param3)
{
    int v0 = 0;

    if (param0->unk_2D8.unk_04 == param0->unk_2D8.unk_00 - 3) {
        v0 = 1;
    }

    ov56_02256EE8(param0, param3, param2, param1);

    if (param0->unk_2D8.unk_06) {
        if (v0) {
            param0->unk_2D8.unk_04 = param0->unk_2D4->unk_348 - 3;
        }
    }

    ov56_02257100(param0);
}

void ov56_02257098(UnkStruct_ov56_02256468 *param0);

void ov56_02257100(UnkStruct_ov56_02256468 *param0);

void ov56_0225710C(UnkStruct_ov56_02256468 *param0);

void ov56_0225712C(UnkStruct_ov56_02256468 *param0);

BOOL ov56_02257174(const UnkStruct_ov56_02256468 *param0);

void ov56_0225717C(UnkStruct_ov56_02256468 *param0, BOOL param1);

BOOL ov56_02257184(const UnkStruct_ov56_02256468 *param0);

void ov56_0225718C(UnkStruct_ov56_02256468 *param0, int param1);

void ov56_022571D0(UnkStruct_ov56_02256468 *param0);
