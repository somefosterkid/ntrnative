#include "overlay005/ov5_021D5EB8.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/fog_manager.h"
#include "overlay005/hblank_system.h"

#include "bg_window.h"
#include "buffer_manager.h"
#include "camera.h"
#include "enums.h"
#include "fx_util.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "narc.h"
#include "render_oam.h"
#include "render_view.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct UnkStruct_ov5_021D5EF8_t {
    UnkStruct_ov5_021D6594 *unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    SysTask *unk_14;
} UnkStruct_ov5_021D5EF8;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_ov5_021F8D90;

typedef struct {
    SpriteResource *unk_00[4];
    AffineSpriteListTemplate unk_10;
    SpriteResourcesHeader unk_40;
} UnkStruct_ov5_021D6690;

typedef struct {
    char *unk_00;
    char *unk_04;
    char *unk_08;
    NNSG2dScreenData *unk_0C;
    NNSG2dCharacterData *unk_10;
    NNSG2dPaletteData *unk_14;
} UnkStruct_ov5_021D6D84;

typedef struct UnkStruct_ov5_021D6FA8_tag {
    UnkStruct_ov5_021D6594 *unk_00;
    Sprite *unk_04;
    void *unk_08;
    s32 unk_0C[10];
    struct UnkStruct_ov5_021D6FA8_tag *unk_34;
    struct UnkStruct_ov5_021D6FA8_tag *unk_38;
} UnkStruct_ov5_021D6FA8;

typedef struct {
    UnkStruct_ov5_021D6594 *unk_00;
    void *unk_04;
    const UnkStruct_ov5_021D6690 *unk_08;
    UnkStruct_ov5_021D6FA8 unk_0C;
    UnkStruct_ov5_021D6FA8 unk_48[64]; // D/P: 64 entries (Platinum 48)
    SysTask *unk_B88;
    VecFx32 unk_B8C;
    void *unk_B98;
    BOOL unk_B9C;
    u16 unk_BA0;
    u16 unk_BA2;
    u16 unk_BA4;
    u16 unk_BA6;
} UnkStruct_ov5_021DB4B8;

typedef void (*UnkFuncPtr_ov5_021D69B8)(SysTask *, void *);

typedef struct {
    u16 unk_00;
    u16 unk_02;
    int unk_04;
    UnkStruct_ov5_021DB4B8 *unk_08;
    UnkStruct_ov5_021D6690 *unk_0C;
    u16 unk_10;
    u16 unk_12;
    SysTask *unk_14;
    UnkFuncPtr_ov5_021D69B8 unk_18;
} UnkStruct_ov5_021D69B8;

typedef void (*UnkFuncPtr_ov5_021D6FF0)(UnkStruct_ov5_021D6FA8 *);

typedef struct {
    SpriteResourceCollection *unk_00[4];
    SpriteResourceTable *unk_10;
    NNSG2dRendererInstance unk_14;
    NNSG2dRenderSurface unk_C0;
    SpriteList *unk_130;
    SysTask *unk_134;
} UnkStruct_ov5_021D61D0;

typedef struct UnkStruct_ov5_021D6594_t {
    UnkStruct_ov5_021D69B8 *unk_00;
    const UnkStruct_ov5_021F8D90 *unk_04;
    UnkStruct_ov5_021D61D0 unk_08;
    FieldSystem *fieldSystem;
    NARC *unk_144;
} UnkStruct_ov5_021D6594;

typedef void (*UnkFuncPtr_ov5_021D7210)(UnkStruct_ov5_021DB4B8 *, int);

typedef struct {
    UnkStruct_ov5_021DB4B8 *unk_00;
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    s16 unk_12;
    s32 unk_14;
    UnkFuncPtr_ov5_021D7210 unk_18;
} UnkStruct_ov5_021D7210;

typedef void (*UnkFuncPtr_ov5_021D7210_1)(UnkStruct_ov5_021DB4B8 *, int);

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov5_021D64FC;

typedef struct {
    fx32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    s16 unk_0C;
    s16 unk_0E;
} UnkStruct_ov5_021D6538;

typedef struct {
    FogManager *unk_00;
    UnkStruct_ov5_021D64FC unk_04;
    UnkStruct_ov5_021D64FC unk_18;
    UnkStruct_ov5_021D64FC unk_2C;
    UnkStruct_ov5_021D64FC unk_40;
    UnkStruct_ov5_021D64FC unk_54;
} UnkStruct_ov5_021D7308;

typedef struct {
    FogManager *unk_00;
    char unk_04[32];
    s32 unk_24;
    s32 unk_28;
    s16 unk_2C;
    s16 unk_2E;
} UnkStruct_ov5_021D7480;

typedef struct {
    UnkStruct_ov5_021D7210 unk_00;
    UnkStruct_ov5_021D7480 unk_1C;
    UnkStruct_ov5_021D7308 unk_4C;
    s32 unk_B4[10];
} UnkStruct_ov5_021D9984;

typedef struct {
    UnkStruct_ov5_021D7210 unk_00;
    s32 unk_1C[10];
} UnkStruct_ov5_021DA8A0;

typedef struct {
    UnkStruct_ov5_021D7480 unk_00;
    UnkStruct_ov5_021D7308 unk_30;
    s32 unk_98[10];
} UnkStruct_ov5_021D84D4;

typedef struct {
    UnkStruct_ov5_021D64FC unk_00;
    s16 unk_14;
    s16 unk_16;
    u16 unk_18;
    u16 unk_1A;
} UnkStruct_ov5_021DAC68;

typedef struct {
    UnkStruct_ov5_021D64FC unk_00;
    UnkStruct_ov5_021D7480 unk_14;
    UnkStruct_ov5_021D7308 unk_44;
    fx32 unk_AC;
    fx32 unk_B0;
    u16 unk_B4;
    u16 unk_B6;
} UnkStruct_ov5_021DB144;

typedef struct {
    UnkStruct_ov5_021D64FC unk_00;
    UnkStruct_ov5_021D7480 unk_14;
    UnkStruct_ov5_021D7308 unk_44;
} UnkStruct_ov5_021D879C;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    UnkStruct_ov5_021D6538 unk_04;
    HBlankSystem *unk_14;
    HBlankTask *unk_18;
    BufferManager *bufferManagers[2];
    SysTask *unk_24;
    u32 unk_28;
    u16 unk_2C[4][192];
} UnkStruct_ov5_021DB614;

typedef struct {
    UnkStruct_ov5_021DB614 unk_00;
} UnkStruct_ov5_021DB04C;

void ov5_021D5FE4(SysTask *param0, void *param1);
void ov5_021D60B4(SysTask *param0, void *param1);
int ov5_021D6178(int param0, int param1);
void ov5_021DB4B8(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021DB4E4(UnkStruct_ov5_021DB4B8 *param0);
void ov5_021D64E4(int param0, int param1);
void ov5_021D64FC(UnkStruct_ov5_021D64FC *param0, int param1, int param2, int param3);
BOOL ov5_021D650C(UnkStruct_ov5_021D64FC *param0);
void ov5_021D6538(UnkStruct_ov5_021D6538 *param0, fx32 param1, fx32 param2, int param3);
BOOL ov5_021D6548(UnkStruct_ov5_021D6538 *param0);
void ov5_021D6594(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);
void ov5_021D6A2C(UnkStruct_ov5_021D6594 *param0, int param1);
void ov5_021D6690(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);
SpriteResource *ov5_021D65C0(SpriteResourceTable *param0, int param1, int param2, SpriteResourceCollection *param3, NARC *param4, u32 param5);
void ov5_021D61D0(UnkStruct_ov5_021D61D0 *param0);
void ov5_021D6290(SpriteResourceTable *param0, int param1, int param2);
void ov5_021D62BC(UnkStruct_ov5_021D61D0 *param0);
void ov5_021D6284(SysTask *param0, void *param1);
void ov5_021D630C(Sprite *param0, VecFx32 *param1);
void ov5_021D6FA8(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D6FD8(UnkStruct_ov5_021D6FA8 *param0);
UnkStruct_ov5_021D6FA8 *ov5_021D6F00(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021D6F4C(SpriteResourcesHeader *param0, UnkStruct_ov5_021D6594 *param1, UnkStruct_ov5_021D6690 *param2, int param3, int param4);
BOOL ov5_021D6A48(UnkStruct_ov5_021D6594 *param0, UnkStruct_ov5_021D69B8 *param1);
void ov5_021D6FF0(UnkStruct_ov5_021D6FA8 *param0, UnkFuncPtr_ov5_021D6FF0 param1);
void ov5_021D700C(UnkStruct_ov5_021DB4B8 *param0);
VecFx32 ov5_021D7010(UnkStruct_ov5_021D6FA8 *param0);
static void ov5_021D7028(fx32 *param0, fx32 *param1, UnkStruct_ov5_021DB4B8 *param2);
static void ov5_021D717C(UnkStruct_ov5_021DB4B8 *param0, int *param1, int *param2);
static void ov5_021D71B4(UnkStruct_ov5_021DB4B8 *param0, fx32 *param1, fx32 *param2);
void ov5_021D6EC8(UnkStruct_ov5_021D6FA8 *param0, int param1);
void ov5_021D6EF0(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D7210(UnkStruct_ov5_021D7210 *param0, UnkStruct_ov5_021DB4B8 *param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8, UnkFuncPtr_ov5_021D7210_1 param9);
void ov5_021D7238(UnkStruct_ov5_021D7210 *param0, s32 param1, s32 param2, s32 param3, s32 param4);
int ov5_021D7244(UnkStruct_ov5_021D7210 *param0);
void ov5_021D7308(UnkStruct_ov5_021D7308 *param0, UnkStruct_ov5_021D7480 *param1, FogManager *param2, int param3, int param4, GXRgb param5, int param6, u32 param7);
int ov5_021D735C(UnkStruct_ov5_021D7308 *param0, UnkStruct_ov5_021D7480 *param1, u32 param2);
void ov5_021D7384(FogManager *param0, int param1, int param2, GXRgb param3);
void ov5_021D73B0(UnkStruct_ov5_021D7308 *param0, FogManager *param1, int param2, int param3, GXRgb param4, int param5);
BOOL ov5_021D7434(UnkStruct_ov5_021D7308 *param0);
void ov5_021D7480(UnkStruct_ov5_021D7480 *param0);
void ov5_021D749C(UnkStruct_ov5_021D7480 *param0, int param1, BOOL param2);
int ov5_021D74B8(UnkStruct_ov5_021D7480 *param0);
int ov5_021D74F4(UnkStruct_ov5_021D7480 *param0);
void ov5_021D74D4(UnkStruct_ov5_021D7480 *param0);
void ov5_021D7534(UnkStruct_ov5_021D7480 *param0);
void ov5_021D7568(UnkStruct_ov5_021DB4B8 *param0, UnkFuncPtr_ov5_021D7210_1 param1, int param2, int param3, int param4, UnkFuncPtr_ov5_021D6FF0 param5);
UnkStruct_ov5_021D6FA8 *ov5_021D75E4(UnkStruct_ov5_021DB4B8 *param0);
BOOL ov5_021D66D0(UnkStruct_ov5_021D6594 *param0, int param1);
BOOL ov5_021D6730(UnkStruct_ov5_021D6594 *param0, int param1);
BOOL ov5_021D676C(UnkStruct_ov5_021D6594 *param0, int param1, int param2, u32 param3);
void ov5_021D6868(UnkStruct_ov5_021D6594 *param0, int param1, u32 param2);
void ov5_021D6890(UnkStruct_ov5_021D6594 *param0, int param1);
void ov5_021D68B8(UnkStruct_ov5_021D6594 *param0, int param1);
void ov5_021D69B8(UnkStruct_ov5_021D69B8 *param0);
void ov5_021D6A84(SysTask *param0, void *param1);
BOOL ov5_021D6B60(UnkStruct_ov5_021D6594 *param0, UnkStruct_ov5_021D69B8 *param1);
BOOL ov5_021D6BC4(UnkStruct_ov5_021D69B8 *param0);
void ov5_021D6BFC(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);
void ov5_021D6C30(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);
void ov5_021D6C64(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);
void ov5_021D6CA0(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);
static void ov5_021D6CDC(UnkStruct_ov5_021D6594 *param0, UnkStruct_ov5_021D69B8 *param1);
static void ov5_021D6D34(UnkStruct_ov5_021DB4B8 *param0);
static void ov5_021D6D64(UnkStruct_ov5_021DB4B8 *param0);
void ov5_021D6D84(UnkStruct_ov5_021D6594 *param0, int param1);
void ov5_021D6DCC(UnkStruct_ov5_021D6594 *param0, int param1);
void ov5_021D6E20(UnkStruct_ov5_021D6594 *param0, int param1);
void ov5_021D7604(SysTask *param0, void *param1);
void ov5_021D7658(SysTask *param0, void *param1);
void ov5_021D79F0(SysTask *param0, void *param1);
void ov5_021D7E54(SysTask *param0, void *param1);
void ov5_021D823C(SysTask *param0, void *param1);
void ov5_021D84D4(SysTask *param0, void *param1);
void ov5_021D8638(SysTask *param0, void *param1);
void ov5_021D879C(SysTask *param0, void *param1);
void ov5_021D8948(SysTask *param0, void *param1);
void ov5_021D8D08(SysTask *param0, void *param1);
void ov5_021D8FF8(SysTask *param0, void *param1);
void ov5_021D9464(SysTask *param0, void *param1);
void ov5_021D97E8(SysTask *param0, void *param1);
void ov5_021D9FF8(SysTask *param0, void *param1);
void ov5_021D9F0C(SysTask *param0, void *param1);
void ov5_021DA244(SysTask *param0, void *param1);
void ov5_021DA748(SysTask *param0, void *param1);
void ov5_021DA8A0(SysTask *param0, void *param1);
void ov5_021DAB78(SysTask *param0, void *param1);
void ov5_021DAC68(SysTask *param0, void *param1);
void ov5_021DAD38(SysTask *param0, void *param1);
void ov5_021DAEC0(SysTask *param0, void *param1);
void ov5_021DB04C(SysTask *param0, void *param1);
static void ov5_021DB144(SysTask *param0, void *param1);
static void ov5_021DB3A8(SysTask *param0, void *param1);
static void ov5_021DB3C4(SysTask *param0, void *param1);
static void ov5_021DB3E0(SysTask *param0, void *param1);
static void ov5_021DB40C(SysTask *param0, void *param1);
static void ov5_021DB438(SysTask *param0, void *param1);
static void ov5_021DB460(SysTask *param0, void *param1);
static void ov5_021DB48C(SysTask *param0, void *param1);
void ov5_021D78A4(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021D7C40(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021D8098(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021D8B88(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021D92C4(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021D9690(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021DA0A8(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021DA5A0(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021DA9DC(UnkStruct_ov5_021DB4B8 *param0, int param1);
void ov5_021D7960(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D7E20(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D81BC(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D8C90(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D93DC(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D97C0(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021DA1A8(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021DA6BC(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021DAADC(UnkStruct_ov5_021D6FA8 *param0);
void ov5_021D9984(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
BOOL ov5_021D9A0C(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
void ov5_021D9A58(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
void ov5_021D9AEC(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
void ov5_021D9B28(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
BOOL ov5_021D9B68(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
void ov5_021D9BC0(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
void ov5_021D9BEC(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);
static void ov5_021D9C20(SysTask *param0, void *param1, u32 param2, u32 param3, u32 param4, u32 param5);
static void ov5_021D9DFC(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D84D4 *param1, u32 param2, u32 param3, GXRgb param4, u32 param5, u32 param6);
void ov5_021DB614(UnkStruct_ov5_021DB614 *param0, HBlankSystem *param1);
void ov5_021DB690(UnkStruct_ov5_021DB614 *param0);
void ov5_021DB6E0(UnkStruct_ov5_021DB614 *param0, fx32 param1, fx32 param2, int param3, int param4, int param5);
BOOL ov5_021DB700(UnkStruct_ov5_021DB614 *param0);
void ov5_021DB72C(HBlankTask *param0, void *param1);
void ov5_021DB78C(SysTask *param0, void *param1);
void ov5_021DB7A4(UnkStruct_ov5_021DB614 *param0);
void ov5_021DB7B8(SysTask *param0, void *param1);
void ov5_021DB7F8(SysTask *param0, void *param1);
void ov5_021DB500(UnkStruct_ov5_021DB614 *param0);
void ov5_021DB7CC(UnkStruct_ov5_021DB614 *param0);
void ov5_021DB588(fx32 param0, int param1, int param2, int param3, int *param4, int *param5);

UnkStruct_ov5_021D5EF8 *ov5_021D5EB8(FieldSystem *fieldSystem);

void ov5_021D5EF8(UnkStruct_ov5_021D5EF8 *param0);

void ov5_021D5F24(UnkStruct_ov5_021D5EF8 *param0, int param1);

BOOL ov5_021D5F7C(UnkStruct_ov5_021D5EF8 *param0, int param1);

u32 ov5_021D5FE0(UnkStruct_ov5_021D5EF8 *param0);

void ov5_021D5FE4(SysTask *param0, void *param1);

void ov5_021D60B4(SysTask *param0, void *param1);

int ov5_021D6178(int param0, int param1);

extern const int Unk_ov5_021F8CDC[4];

extern const int Unk_ov5_021F8CEC[4];

extern const char Unk_ov5_021F8E14[32];

extern u8 Unk_ov5_02201D38[64];

extern const UnkStruct_ov5_021F8D90 Unk_ov5_021F8D90[11];

extern UnkStruct_ov5_021D69B8 Unk_ov5_02201D78[31];

void ov5_021D61D0(UnkStruct_ov5_021D61D0 *param0);

void ov5_021D6284(SysTask *param0, void *param1);

void ov5_021D6290(SpriteResourceTable *param0, int param1, int param2);

void ov5_021D62BC(UnkStruct_ov5_021D61D0 *param0);

void ov5_021D630C(Sprite *param0, VecFx32 *param1);

UnkStruct_ov5_021D6594 *ov5_021D6364(FieldSystem *fieldSystem);

void ov5_021D63A4(UnkStruct_ov5_021D6594 **param0);

BOOL ov5_021D6418(UnkStruct_ov5_021D6594 *param0, int param1, int param2);

int ov5_021D64D0(UnkStruct_ov5_021D6594 *param0, int param1);

void ov5_021D64E4(int param0, int param1);

void ov5_021D64FC(UnkStruct_ov5_021D64FC *param0, int param1, int param2, int param3);

BOOL ov5_021D650C(UnkStruct_ov5_021D64FC *param0);

void ov5_021D6538(UnkStruct_ov5_021D6538 *param0, fx32 param1, fx32 param2, int param3);

BOOL ov5_021D6548(UnkStruct_ov5_021D6538 *param0);

void ov5_021D6594(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);

SpriteResource *ov5_021D65C0(SpriteResourceTable *param0, int param1, int param2, SpriteResourceCollection *param3, NARC *param4, u32 param5);

void ov5_021D6690(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);

BOOL ov5_021D66D0(UnkStruct_ov5_021D6594 *param0, int param1);

BOOL ov5_021D6730(UnkStruct_ov5_021D6594 *param0, int param1);

BOOL ov5_021D676C(UnkStruct_ov5_021D6594 *param0, int param1, int param2, u32 param3);

void ov5_021D6868(UnkStruct_ov5_021D6594 *param0, int param1, u32 param2);

void ov5_021D6890(UnkStruct_ov5_021D6594 *param0, int param1);

void ov5_021D68B8(UnkStruct_ov5_021D6594 *param0, int param1);

void ov5_021D69B8(UnkStruct_ov5_021D69B8 *param0);

void ov5_021D6A2C(UnkStruct_ov5_021D6594 *param0, int param1);

BOOL ov5_021D6A48(UnkStruct_ov5_021D6594 *param0, UnkStruct_ov5_021D69B8 *param1);

void ov5_021D6A84(SysTask *param0, void *param1);

BOOL ov5_021D6B60(UnkStruct_ov5_021D6594 *param0, UnkStruct_ov5_021D69B8 *param1);

BOOL ov5_021D6BC4(UnkStruct_ov5_021D69B8 *param0);

void ov5_021D6BFC(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);

void ov5_021D6C30(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);

void ov5_021D6C64(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);

void ov5_021D6CA0(UnkStruct_ov5_021D6594 *param0, int param1, UnkStruct_ov5_021D6690 *param2);

void ov5_021D6CDC(UnkStruct_ov5_021D6594 *param0, UnkStruct_ov5_021D69B8 *param1);

void ov5_021D6D34(UnkStruct_ov5_021DB4B8 *param0);

void ov5_021D6D64(UnkStruct_ov5_021DB4B8 *param0);

void ov5_021D6D84(UnkStruct_ov5_021D6594 *param0, int param1);

void ov5_021D6DCC(UnkStruct_ov5_021D6594 *param0, int param1);

void ov5_021D6E20(UnkStruct_ov5_021D6594 *param0, int param1);

void ov5_021D6EC8(UnkStruct_ov5_021D6FA8 *param0, int param1);

void ov5_021D6EF0(UnkStruct_ov5_021D6FA8 *param0);

UnkStruct_ov5_021D6FA8 *ov5_021D6F00(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021D6F4C(SpriteResourcesHeader *param0, UnkStruct_ov5_021D6594 *param1, UnkStruct_ov5_021D6690 *param2, int param3, int param4);

void ov5_021D6FA8(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D6FD8(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D6FF0(UnkStruct_ov5_021D6FA8 *param0, UnkFuncPtr_ov5_021D6FF0 param1);

void ov5_021D700C(UnkStruct_ov5_021DB4B8 *param0);

VecFx32 ov5_021D7010(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D7028(fx32 *param0, fx32 *param1, UnkStruct_ov5_021DB4B8 *param2);

void ov5_021D717C(UnkStruct_ov5_021DB4B8 *param0, int *param1, int *param2);

void ov5_021D71B4(UnkStruct_ov5_021DB4B8 *param0, fx32 *param1, fx32 *param2);

void ov5_021D7210(UnkStruct_ov5_021D7210 *param0, UnkStruct_ov5_021DB4B8 *param1, s32 param2, s32 param3, s32 param4, s32 param5, s32 param6, s32 param7, s32 param8, UnkFuncPtr_ov5_021D7210_1 param9);

void ov5_021D7238(UnkStruct_ov5_021D7210 *param0, s32 param1, s32 param2, s32 param3, s32 param4);

int ov5_021D7244(UnkStruct_ov5_021D7210 *param0);

void ov5_021D7308(UnkStruct_ov5_021D7308 *param0, UnkStruct_ov5_021D7480 *param1, FogManager *param2, int param3, int param4, GXRgb param5, int param6, u32 param7);

int ov5_021D735C(UnkStruct_ov5_021D7308 *param0, UnkStruct_ov5_021D7480 *param1, u32 param2);

void ov5_021D7384(FogManager *param0, int param1, int param2, GXRgb param3);

void ov5_021D73B0(UnkStruct_ov5_021D7308 *param0, FogManager *param1, int param2, int param3, GXRgb param4, int param5);

BOOL ov5_021D7434(UnkStruct_ov5_021D7308 *param0);

void ov5_021D7480(UnkStruct_ov5_021D7480 *param0);

void ov5_021D749C(UnkStruct_ov5_021D7480 *param0, int param1, BOOL param2);

int ov5_021D74B8(UnkStruct_ov5_021D7480 *param0);

void ov5_021D74D4(UnkStruct_ov5_021D7480 *param0);

int ov5_021D74F4(UnkStruct_ov5_021D7480 *param0);

void ov5_021D7534(UnkStruct_ov5_021D7480 *param0);

void ov5_021D7568(UnkStruct_ov5_021DB4B8 *param0, UnkFuncPtr_ov5_021D7210_1 param1, int param2, int param3, int param4, UnkFuncPtr_ov5_021D6FF0 param5);

UnkStruct_ov5_021D6FA8 *ov5_021D75E4(UnkStruct_ov5_021DB4B8 *param0);

void ov5_021D7604(SysTask *param0, void *param1);

void ov5_021D7658(SysTask *param0, void *param1);

void ov5_021D78A4(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021D7960(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D79F0(SysTask *param0, void *param1);

void ov5_021D7C40(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021D7D54(UnkStruct_ov5_021D6FA8 *param0, s32 *param1);

void ov5_021D7E20(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D7E54(SysTask *param0, void *param1);

void ov5_021D8098(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021D81BC(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D823C(SysTask *param0, void *param1);

void ov5_021D84D4(SysTask *param0, void *param1);

void ov5_021D8638(SysTask *param0, void *param1);

void ov5_021D879C(SysTask *param0, void *param1);

void ov5_021D8948(SysTask *param0, void *param1);

void ov5_021D8B88(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021D8C90(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D8D08(SysTask *param0, void *param1);

void ov5_021D8FF8(SysTask *param0, void *param1);

void ov5_021D92C4(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021D93DC(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D9464(SysTask *param0, void *param1);

void ov5_021D9690(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021D97C0(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021D97E8(SysTask *param0, void *param1);

void ov5_021D9984(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

BOOL ov5_021D9A0C(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

void ov5_021D9A58(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

void ov5_021D9AEC(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

void ov5_021D9B28(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

BOOL ov5_021D9B68(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

void ov5_021D9BC0(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

void ov5_021D9BEC(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D9984 *param1);

void ov5_021D9C20(SysTask *param0, void *param1, u32 param2, u32 param3, u32 param4, u32 param5);

void ov5_021D9DFC(UnkStruct_ov5_021DB4B8 *param0, UnkStruct_ov5_021D84D4 *param1, u32 param2, u32 param3, GXRgb param4, u32 param5, u32 param6);

void ov5_021D9F0C(SysTask *param0, void *param1);

void ov5_021D9FF8(SysTask *param0, void *param1);

void ov5_021DA0A8(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021DA1A8(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021DA244(SysTask *param0, void *param1);

void ov5_021DA5A0(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021DA6BC(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021DA748(SysTask *param0, void *param1);

void ov5_021DA8A0(SysTask *param0, void *param1);

void ov5_021DA9DC(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021DAADC(UnkStruct_ov5_021D6FA8 *param0);

void ov5_021DAB78(SysTask *param0, void *param1);

void ov5_021DAC68(SysTask *param0, void *param1);

void ov5_021DAD38(SysTask *param0, void *param1);

void ov5_021DAEC0(SysTask *param0, void *param1);

void ov5_021DB04C(SysTask *param0, void *param1);

void ov5_021DB144(SysTask *param0, void *param1);

void ov5_021DB3A8(SysTask *param0, void *param1);

void ov5_021DB3C4(SysTask *param0, void *param1);

void ov5_021DB3E0(SysTask *param0, void *param1);

void ov5_021DB40C(SysTask *param0, void *param1);

void ov5_021DB438(SysTask *param0, void *param1);

void ov5_021DB460(SysTask *param0, void *param1);

void ov5_021DB48C(SysTask *param0, void *param1);

void ov5_021DB4B8(UnkStruct_ov5_021DB4B8 *param0, int param1);

void ov5_021DB4E4(UnkStruct_ov5_021DB4B8 *param0);

void ov5_021DB500(UnkStruct_ov5_021DB614 *param0)
{
    int v0;
    int v1;
    int v2;
    u16 *v3 = BufferManager_GetWriteBuffer(param0->bufferManagers[0]);
    u16 *v4 = BufferManager_GetWriteBuffer(param0->bufferManagers[1]);

    for (v0 = 0; v0 < 192; v0++) {
        if (v0 <= param0->unk_02) {
            ov5_021DB588(param0->unk_04.unk_00, param0->unk_00, param0->unk_02, v0, &v1, &v2);
        } else {
            if (v0 <= (param0->unk_02 * 2)) {
                v1 = v3[(param0->unk_02 * 2) - v0];
                v2 = v4[(param0->unk_02 * 2) - v0];
            } else {
                ov5_021DB588(param0->unk_04.unk_00, param0->unk_00, param0->unk_02, v0, &v1, &v2);
            }
        }

        v3[v0] = v1;
        v4[v0] = v2;
    }
}

void ov5_021DB588(fx32 param0, int param1, int param2, int param3, int *param4, int *param5)
{
    fx32 v0;
    fx32 v1;
    fx32 v2;

    v0 = param0;
    v1 = param3 - param2;

    if (v1 < 0) {
        v1 = -v1;
    }

    if (v1 >= v0) {
        *param4 = 0;
        *param5 = 0;
    } else {
        v1 <<= FX32_SHIFT;
        v2 = FX_Sqrt(FX_Mul(v0, v0) - FX_Mul(v1, v1));
        v2 >>= FX32_SHIFT;

        *param4 = param1 - v2;

        if (*param4 < 0) {
            *param4 = 0;
        }

        *param5 = *param4 + (v2 * 2);

        if (*param5 > 255) {
            *param5 = 255;
        }
    }
}

void ov5_021DB614(UnkStruct_ov5_021DB614 *param0, HBlankSystem *param1)
{
    int v0;

    memset(param0, 0, sizeof(UnkStruct_ov5_021DB614));

    param0->bufferManagers[0] = BufferManager_New(HEAP_ID_FIELD1, param0->unk_2C[0], param0->unk_2C[1]);
    param0->bufferManagers[1] = BufferManager_New(HEAP_ID_FIELD1, param0->unk_2C[2], param0->unk_2C[3]);

    for (v0 = 0; v0 < 192; v0++) {
        param0->unk_2C[2][v0] = 255;
        param0->unk_2C[3][v0] = 255;
    }

    param0->unk_14 = param1;
    SysTask_ExecuteAfterVBlank(ov5_021DB7F8, param0, 120);
    param0->unk_24 = SysTask_ExecuteAfterVBlank(ov5_021DB78C, param0, 1024);
    param0->unk_28 = 0;
}

void ov5_021DB690(UnkStruct_ov5_021DB614 *param0)
{
    int v0 = GX_GetVisibleWnd();

    GX_SetVisibleWnd(v0 & (~GX_WNDMASK_W1));
    HBlankTask_Delete(param0->unk_18);

    SysTask_Done(param0->unk_24);
    BufferManager_Delete(param0->bufferManagers[0]);
    BufferManager_Delete(param0->bufferManagers[1]);

    memset(param0, 0, sizeof(UnkStruct_ov5_021DB614));
}

void ov5_021DB6E0(UnkStruct_ov5_021DB614 *param0, fx32 param1, fx32 param2, int param3, int param4, int param5)
{
    ov5_021D6538(&param0->unk_04, param1, param2, param5);

    param0->unk_00 = param3;
    param0->unk_02 = param4;
    param0->unk_28 = 1;

    ov5_021DB500(param0);
}

BOOL ov5_021DB700(UnkStruct_ov5_021DB614 *param0)
{
    BOOL v0;

    if (param0->unk_28 == 0) {
        ov5_021DB7CC(param0);

        return 1;
    }

    v0 = ov5_021D6548(&param0->unk_04);
    ov5_021DB500(param0);

    if (v0 == 1) {
        param0->unk_28 = 0;
    }

    return v0;
}

void ov5_021DB72C(HBlankTask *param0, void *param1)
{
    UnkStruct_ov5_021DB614 *v0 = param1;
    const u16 *v1[2];
    int v2;
    int v3;

    v2 = GX_GetVCount();

    for (v3 = 0; v3 < 2; v3++) {
        v1[v3] = BufferManager_GetReadBuffer(v0->bufferManagers[v3]);
    }

    if (v2 < 192) {
        v2++;

        if (v2 >= 192) {
            v2 -= 192;
        }

        if (GX_IsHBlank()) {
            G2_SetWnd1Position(v1[0][v2], 0, v1[1][v2], 192);
        }
    }
}

void ov5_021DB78C(SysTask *param0, void *param1)
{
    UnkStruct_ov5_021DB614 *v0 = param1;
    int v1;

    for (v1 = 0; v1 < 2; v1++) {
        BufferManager_SwapBuffers(v0->bufferManagers[v1]);
    }
}

void ov5_021DB7A4(UnkStruct_ov5_021DB614 *param0)
{
    SysTask_ExecuteAfterVBlank(ov5_021DB7B8, param0, 128);
}

void ov5_021DB7B8(SysTask *param0, void *param1)
{
    ov5_021DB690(param1);
    SysTask_Done(param0);
}

void ov5_021DB7CC(UnkStruct_ov5_021DB614 *param0);

void ov5_021DB7F8(SysTask *param0, void *param1);
