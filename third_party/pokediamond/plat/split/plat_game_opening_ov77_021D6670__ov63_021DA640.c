#include "game_opening/ov77_021D6670.h"

#include <nitro.h>
#include <string.h>

#include "char_transfer.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct {
    u8 unk_00;
    u8 unk_01;
    Sprite *unk_04;
    SysTask *unk_08;
} UnkStruct_ov77_021D6ADC;

typedef struct UnkStruct_ov77_021D6734_t {
    int unk_00;
    UnkStruct_ov77_021D6ADC *unk_04;
} UnkStruct_ov77_021D6734;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06[2];
} UnkStruct_ov77_021D6B0C;

typedef struct {
    UnkStruct_ov77_021D6B0C unk_00;
    SysTask *unk_08;
    UnkStruct_ov77_021D6ADC *unk_0C;
} UnkStruct_ov77_021D6A0C;

typedef struct {
    SpriteList *unk_00;
    G2dRenderer unk_04;
    SpriteResourceCollection *unk_190[4];
    SpriteResource *unk_1A0[4];
    UnkStruct_ov77_021D6ADC unk_1B0[10];
} UnkStruct_ov77_021D6800;

typedef struct UnkStruct_ov77_021D670C_t {
    UnkStruct_ov77_021D6800 unk_00;
    UnkStruct_ov77_021D6A0C unk_214[3];
} UnkStruct_ov77_021D670C;

static void ov77_021D6800(UnkStruct_ov77_021D6800 *param0);
static void ov77_021D691C(UnkStruct_ov77_021D6800 *param0);
static void ov77_021D6964(UnkStruct_ov77_021D6800 *param0);
static void ov77_021D69B4(UnkStruct_ov77_021D6800 *param0);
static void ov77_021D6A0C(UnkStruct_ov77_021D6A0C *param0, UnkStruct_ov77_021D670C *param1, const u8 param2, const u8 param3, const u8 param4, const u8 param5);
static void ov77_021D6B0C(SysTask *param0, void *param1);
static UnkStruct_ov77_021D6ADC *ov77_021D6ADC(UnkStruct_ov77_021D6ADC *param0, const int param1);
static void ov77_021D6B48(SysTask *param0, void *param1);
static void ov77_021D6BAC(UnkStruct_ov77_021D6734 *param0, const u8 param1, int param2);
static void ov77_021D6C44(SysTask *param0, void *param1);

extern const u8 Unk_ov77_021D7930[4];

void ov77_021D6670()
{
    const int heapId = HEAP_ID_76;

    {
        CharTransferTemplate v1 = {
            1, 0, 0, heapId
        };

        CharTransfer_Init(&v1);
    }

    PlttTransfer_Init(5, heapId);
    CharTransfer_ClearBuffers();
    PlttTransfer_Clear();
}

void ov77_021D66A0(UnkStruct_ov77_021D6800 *param0, AffineSpriteListTemplate *param1, SpriteResourcesHeader *param2);

UnkStruct_ov77_021D670C *ov77_021D670C(void);

UnkStruct_ov77_021D6734 *ov77_021D6734(const int param0);

void ov77_021D6760(UnkStruct_ov77_021D6734 *param0);

Sprite **ov77_021D6794(UnkStruct_ov77_021D6734 *param0, const int param1);

void ov77_021D67B0(UnkStruct_ov77_021D670C *param0);

void ov77_021D6800(UnkStruct_ov77_021D6800 *param0);

void ov77_021D691C(UnkStruct_ov77_021D6800 *param0);

void ov77_021D6964(UnkStruct_ov77_021D6800 *param0);

void ov77_021D69B4(UnkStruct_ov77_021D6800 *param0);

void ov77_021D69C0(UnkStruct_ov77_021D670C *param0, const int param1);

void ov77_021D6A0C(UnkStruct_ov77_021D6A0C *param0, UnkStruct_ov77_021D670C *param1, const u8 param2, const u8 param3, const u8 param4, const u8 param5);

void ov77_021D6A44(UnkStruct_ov77_021D6ADC *param0, const u8 param1, const u8 param2);

UnkStruct_ov77_021D6ADC *ov77_021D6ADC(UnkStruct_ov77_021D6ADC *param0, const int param1);

void ov77_021D6B0C(SysTask *param0, void *param1);

void ov77_021D6B48(SysTask *param0, void *param1);

void ov77_021D6BA0(UnkStruct_ov77_021D6734 *param0, int param1);

void ov77_021D6BAC(UnkStruct_ov77_021D6734 *param0, const u8 param1, int param2);

void ov77_021D6C44(SysTask *param0, void *param1);
