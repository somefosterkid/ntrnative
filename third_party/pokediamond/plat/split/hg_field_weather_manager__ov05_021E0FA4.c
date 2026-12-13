#include "field/weather_manager.h"

#include "constants/weather.h"

#include "field/fog.h"

#include "field_system.h"
#include "fx_util.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "math_util.h"
#include "overlay_01_02203E40.h"
#include "screen_fade.h"
#include "sprite_transfer.h"
#include "unk_02005D10.h"
#include "unk_0200B150.h"
#include "unk_02025C44.h"

static void WeatherTask_ChangeWeather(SysTask *task, void *data);
static void ov01_021EB3F0(SysTask *task, void *data);
static BOOL ov01_021EB4B4(u32 weather, u32 nextWeather);
static void WeatherDraw_Init(WeatherDraw *weatherDraw);
static void WeatherDrawTask_RendAndAnimateSprites(SysTask *task, void *data);
static void Weather_Init2DGfxRes(GF_2DGfxResHeader *headerList, u32 a1, u32 a2);
static void WeatherDraw_Delete(WeatherDraw *weatherDraw);
static void WeatherDraw_SetSpriteMatrix(Sprite *sprite, VecFx32 *matrix);
static WeatherSystem *WeatherSystem_New(FieldSystem *fieldSystem);
static void WeatherSystem_Delete(WeatherSystem **pWeatherSystem);
static BOOL WeatherSystem_Process(WeatherSystem *weatherSystem, int state, int weather);
static u16 ov01_021EB804(WeatherSystem *weatherSystem, int weather);
static void ov01_021EB818(u32 arg0, u32 arg1);
static void ov01_021EB830(UnkWeatherStruct_021EB830 *arg0, s32 arg1, s32 arg2, s32 arg3);
static BOOL ov01_021EB840(UnkWeatherStruct_021EB830 *a0);
static void ov01_021EB86C(WeatherSystem *weatherSystem, s32 arg1, WeatherSpriteResources *arg2);
static SpriteResource *Weather_AddResObjFromOpenNarc(GF_2DGfxResHeader *headerList, s32 resourceType, s32 headerIndex, GF_2DGfxResMan *resMan, NARC *narc, BOOL atEnd);
static void ov01_021EB968(WeatherSystem *weatherSystem, s32 a1, WeatherSpriteResources *a2);
static BOOL WeatherSystem_Init(WeatherSystem *weatherSystem, int weather);
static BOOL ov01_021EBA08(WeatherSystem *weatherSystem, int weather);
static BOOL WeatherSystem_Start(WeatherSystem *weatherSystem, int weather, u32 a2, u32 a3);
static void ov01_021EBB40(WeatherSystem *weatherSystem, int weather, u16 a2);
static void ov01_021EBB68(WeatherSystem *weatherSystem, int weather);
static void ov01_021EBB90(WeatherSystem *weatherSystem, u32 weather);
static void ov01_021EBCA4(WeatherSystem_Sub0 *a0);
static void ov01_021EBD18(WeatherSystem *weatherSystem, u16 a1);
static BOOL ov01_021EBD34(WeatherSystem *weatherSystem, WeatherSystem_Sub0 *a1);
static void ov01_021EBD70(SysTask *task, void *data);
static BOOL ov01_021EBE4C(WeatherSystem *weatherSystem, WeatherSystem_Sub0 *a1);
static BOOL ov01_021EBEB8(WeatherSystem_Sub0 *a0);
static void ov01_021EBEF0(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);
static void ov01_021EBF24(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);
static void ov01_021EBF58(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);
static void ov01_021EBF94(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);
static void ov01_021EBFD0(WeatherSystem *weatherSystem, WeatherSystem_Sub0 *a1);
static void ov01_021EC028(WeatherSystem_Sub0_Sub8 *a0);
static void ov01_021EC058(WeatherSystem_Sub0_Sub8 *a0);
static void ov01_021EC078(WeatherSystem *weatherSystem, u16 a1);
static void ov01_021EC0C0(WeatherSystem *weatherSystem, u16 a1);
static void ov01_021EC114(WeatherSystem *weatherSystem, u16 a1);
static void ov01_021EC1BC(WeatherObject *weatherObject, int a1);
static void ov01_021EC1E4(WeatherObject *weatherObject);
static void *ov01_021EC1F4(WeatherSystem_Sub0_Sub8 *a0, int a1);
static void ov01_021EC240(SpriteResourcesHeader *header, WeatherSystem *weatherSystem, WeatherSpriteResources *a2, u32 a3, u32 a4);
static void WeatherObject_Delete(WeatherObject *weatherObject);
static void WeatherObject_DeleteAll(WeatherObject *weatherObject);
static void ov01_021EC2E4(WeatherObject *weatherObject, UnkLinkedListFunc func);
static void ov01_021EC300(void *data);
static VecFx32 WeatherObject_GetSpriteMatrixPtr(WeatherObject *weatherObject);
static void ov01_021EC31C(fx32 *x, fx32 *z, WeatherSystem_Sub0_Sub8 *a0);
static void ov01_021EC470(WeatherSystem_Sub0_Sub8 *a0, int *xOut, int *zOut);
static void ov01_021EC4A8(WeatherSystem_Sub0_Sub8 *a0, fx32 *x, fx32 *y);
static void ov01_021EC504(UnkStruct_021EC504 *arg0, WeatherSystem_Sub0_Sub8 *arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, UnkWeatherSystemSub0Sub8Func arg9);
static void ov01_021EC52C(UnkStruct_021EC504 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
static s32 ov01_021EC538(UnkStruct_021EC504 *arg0);
static void ov01_021EC5FC(WeatherFogChange *arg0, UnkStruct_021EC774 *arg1, FogData *fog, GXFogSlope fogSlope, s32 fogOffset, GXRgb rgb, s32 arg6, s32 arg7);
static BOOL ov01_021EC650(WeatherFogChange *arg0, UnkStruct_021EC774 *arg1, s32 arg2);
static void ov01_021EC678(FogData *fog, GXFogSlope fogSlope, s32 fogOffset, GXRgb rgb);
static void ov01_021EC6A4(WeatherFogChange *fogChange, FogData *fog, s32 arg2, s32 arg3, GXRgb rgb, s32 arg5);
static BOOL ov01_021EC728(WeatherFogChange *arg0);
static void ov01_021EC774(UnkStruct_021EC774 *a0);
static void ov01_021EC790(UnkStruct_021EC774 *arg0, s32 arg1, s32 arg2);
static s32 ov01_021EC7AC(UnkStruct_021EC774 *arg0);
static void ov01_021EC7C8(UnkStruct_021EC774 *arg0);
static s32 ov01_021EC7E8(UnkStruct_021EC774 *arg0);
static void ov01_021EC828(UnkStruct_021EC774 *arg0);
static void ov01_021EC85C(WeatherSystem_Sub0_Sub8 *a0, UnkWeatherSystemSub0Sub8Func a1, int a2, int a3, int a4, UnkLinkedListFunc a5);
static WeatherObject *ov01_021EC8D8(WeatherSystem_Sub0_Sub8 *a0);
static void ov01_021EC8F8(SysTask *task, void *data);
static void ov01_021EC94C(SysTask *task, void *data);
static void ov01_021ECBB4(WeatherSystem_Sub0_Sub8 *a0, int arg1);
static void ov01_021ECC70(WeatherObject *weatherObject);
static void ov01_021ECD08(SysTask *task, void *data);
static void ov01_021ECF4C(WeatherSystem_Sub0_Sub8 *a0, int a1);
static void ov01_021ED070(WeatherObject *weatherObject);
static void ov01_021ED0F0(SysTask *task, void *data);
static void ov01_021ED31C(WeatherSystem_Sub0_Sub8 *a0, int a1);
static void ov01_021ED44C(WeatherObject *weatherObject);
static void ov01_021ED474(WeatherSystem_Sub0_Sub8 *a0, UnkStruct_021ED474 *a1, GXFogSlope fogSlope, s32 arg3, GXRgb arg4, s32 arg5, s32 arg6);
void ov01_021ED584(SysTask *task, void *data);
void ov01_021ED710(SysTask *task, void *data);
void ov01_021ED924(SysTask *task, void *data);
void ov01_021EDA50(SysTask *task, void *data);
void ov01_021EDA7C(SysTask *task, void *data);
void ov01_021EDAB4(WeatherSystem_Sub0_Sub8 *a0, u32 sndSeq);
void ov01_021EDAE0(WeatherSystem_Sub0_Sub8 *arg0);

struct WeatherSystem_Sub0_Sub8 {
    WeatherSystem *weatherSystem;
    WeatherSystem_Sub0 *unk4;
    WeatherSpriteResources *weatherSpriteResources;
    WeatherObject linkedListDummy;
    WeatherObject linkedList[64];
    SysTask *unkF48;
    VecFx32 cameraTarget;
    void *unkF58;
    u32 unkF5C;
    u16 sndSeq;
    u16 unkF62;
    u16 unkF64;
    u16 unkF66;
    s32 unkF68;
    SysTask *unkF6C;
};

struct WeatherSystem_Sub0 {
    u16 unk0;
    u16 unk2;
    int unk4;
    WeatherSystem_Sub0_Sub8 *unk8;
    WeatherSpriteResources *weatherSpriteResources;
    u16 unk10;
    u16 unk12;
    SysTask *task;
    SysTaskFunc unk18;
};

struct WeatherSystem {
    WeatherSystem_Sub0 *unk0;
    const WeatherGfxNarcData *gfxNarcData;
    WeatherDraw weatherDraw;
    FieldSystem *fieldSystem;
    NARC *narc;
};

void ov01_021EB1E8(FieldTextureManager *fieldTextureManager);

/**
 * @brief Creates the weather manager and initializes with default values
 *
 * @param fieldSystem
 *
 * @return WeatherManager *
 */
WeatherManager *WeatherManager_New(FieldSystem *fieldSystem);

/**
 * @brief Deletes and frees the weather manager and embedded structs
 *
 * @param weatherManager
 */
void WeatherManager_Delete(WeatherManager *weatherManager);

void WeatherManager_SetWeather(WeatherManager *weatherManager, int weather);

BOOL WeatherManager_ChangeWeather(WeatherManager *weatherManager, s32 weather);

u32 WeatherManager_GetWeather(WeatherManager *weatherManager);

void WeatherTask_ChangeWeather(SysTask *task, void *data);

void ov01_021EB3F0(SysTask *task, void *data);

BOOL ov01_021EB4B4(u32 weather, u32 nextWeather);

void WeatherDraw_Init(WeatherDraw *weatherDraw);

void WeatherDrawTask_RendAndAnimateSprites(SysTask *task, void *data);

void Weather_Init2DGfxRes(GF_2DGfxResHeader *headerList, u32 a1, u32 a2);

void WeatherDraw_Delete(WeatherDraw *weatherDraw);

void WeatherDraw_SetSpriteMatrix(Sprite *sprite, VecFx32 *matrix);

// clang-format off
extern WeatherSystem_Sub0 ov01_022098B0[14];

extern const WeatherGfxNarcData sWeatherGfxNarcData[9];
// clang-format on

WeatherSystem *WeatherSystem_New(FieldSystem *fieldSystem);

void WeatherSystem_Delete(WeatherSystem **pWeatherSystem);

BOOL WeatherSystem_Process(WeatherSystem *weatherSystem, int state, int weather);

u16 ov01_021EB804(WeatherSystem *weatherSystem, int weather);

void ov01_021EB818(u32 arg0, u32 arg1);

void ov01_021EB830(UnkWeatherStruct_021EB830 *arg0, s32 arg1, s32 arg2, s32 arg3);

BOOL ov01_021EB840(UnkWeatherStruct_021EB830 *a0);

void ov01_021EB86C(WeatherSystem *weatherSystem, s32 arg1, WeatherSpriteResources *arg2);

SpriteResource *Weather_AddResObjFromOpenNarc(GF_2DGfxResHeader *headerList, s32 resourceType, s32 headerIndex, GF_2DGfxResMan *resMan, NARC *narc, BOOL atEnd);

void ov01_021EB968(WeatherSystem *weatherSystem, s32 a1, WeatherSpriteResources *a2);

BOOL WeatherSystem_Init(WeatherSystem *weatherSystem, int weather);

BOOL ov01_021EBA08(WeatherSystem *weatherSystem, int weather);

BOOL WeatherSystem_Start(WeatherSystem *weatherSystem, int weather, u32 a2, u32 a3);

void ov01_021EBB40(WeatherSystem *weatherSystem, int weather, u16 a2);

void ov01_021EBB68(WeatherSystem *weatherSystem, int weather);

void ov01_021EBB90(WeatherSystem *weatherSystem, u32 weather);

void ov01_021EBCA4(WeatherSystem_Sub0 *a0);

void ov01_021EBD18(WeatherSystem *weatherSystem, u16 a1);

BOOL ov01_021EBD34(WeatherSystem *weatherSystem, WeatherSystem_Sub0 *a1);

void ov01_021EBD70(SysTask *task, void *data);

BOOL ov01_021EBE4C(WeatherSystem *weatherSystem, WeatherSystem_Sub0 *a1);

BOOL ov01_021EBEB8(WeatherSystem_Sub0 *a0);

void ov01_021EBEF0(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);

void ov01_021EBF24(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);

void ov01_021EBF58(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);

void ov01_021EBF94(WeatherSystem *weatherSystem, u32 headerIndex, WeatherSpriteResources *a2);

void ov01_021EBFD0(WeatherSystem *weatherSystem, WeatherSystem_Sub0 *a1);

void ov01_021EC028(WeatherSystem_Sub0_Sub8 *a0);

void ov01_021EC058(WeatherSystem_Sub0_Sub8 *a0);

void ov01_021EC078(WeatherSystem *weatherSystem, u16 a1);

void ov01_021EC0C0(WeatherSystem *weatherSystem, u16 a1);

void ov01_021EC114(WeatherSystem *weatherSystem, u16 a1);

void ov01_021EC1BC(WeatherObject *a0, int a1);

void ov01_021EC1E4(WeatherObject *a0);

void *ov01_021EC1F4(WeatherSystem_Sub0_Sub8 *a0, int a1);

void ov01_021EC240(SpriteResourcesHeader *header, WeatherSystem *weatherSystem, WeatherSpriteResources *a2, u32 a3, u32 a4);

void WeatherObject_Delete(WeatherObject *a0);

void WeatherObject_DeleteAll(WeatherObject *a0);

void ov01_021EC2E4(WeatherObject *a0, UnkLinkedListFunc func);

void ov01_021EC300(void *data);

VecFx32 WeatherObject_GetSpriteMatrixPtr(WeatherObject *weatherObject);

void ov01_021EC31C(fx32 *x, fx32 *z, WeatherSystem_Sub0_Sub8 *a0);

void ov01_021EC470(WeatherSystem_Sub0_Sub8 *a0, int *xOut, int *zOut);

void ov01_021EC4A8(WeatherSystem_Sub0_Sub8 *a0, fx32 *x, fx32 *y);

void ov01_021EC504(UnkStruct_021EC504 *arg0, WeatherSystem_Sub0_Sub8 *arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, UnkWeatherSystemSub0Sub8Func arg9);

void ov01_021EC52C(UnkStruct_021EC504 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);

s32 ov01_021EC538(UnkStruct_021EC504 *arg0);

void ov01_021EC5FC(WeatherFogChange *arg0, UnkStruct_021EC774 *arg1, FogData *fog, GXFogSlope fogSlope, s32 fogOffset, GXRgb rgb, s32 arg6, s32 arg7);

BOOL ov01_021EC650(WeatherFogChange *arg0, UnkStruct_021EC774 *arg1, s32 arg2);

void ov01_021EC678(FogData *fog, GXFogSlope fogSlope, s32 fogOffset, GXRgb rgb);

void ov01_021EC6A4(WeatherFogChange *fogChange, FogData *fog, s32 arg2, s32 arg3, GXRgb rgb, s32 arg5);

BOOL ov01_021EC728(WeatherFogChange *arg0);

void ov01_021EC774(UnkStruct_021EC774 *a0);

void ov01_021EC790(UnkStruct_021EC774 *arg0, s32 arg1, s32 arg2);

s32 ov01_021EC7AC(UnkStruct_021EC774 *arg0);

void ov01_021EC7C8(UnkStruct_021EC774 *arg0);

s32 ov01_021EC7E8(UnkStruct_021EC774 *arg0);

void ov01_021EC828(UnkStruct_021EC774 *arg0);

void ov01_021EC85C(WeatherSystem_Sub0_Sub8 *a0, UnkWeatherSystemSub0Sub8Func a1, int a2, int a3, int a4, UnkLinkedListFunc a5);

WeatherObject *ov01_021EC8D8(WeatherSystem_Sub0_Sub8 *a0);

void ov01_021EC8F8(SysTask *task, void *data);

void ov01_021EC94C(SysTask *task, void *data);

void ov01_021ECBB4(WeatherSystem_Sub0_Sub8 *a0, int arg1);

void ov01_021ECC70(WeatherObject *a0);

void ov01_021ECD08(SysTask *task, void *data);

typedef struct WeatherIntTable4 {
    int value[4];
} WeatherIntTable4;

extern const WeatherIntTable4 ov01_0220674C;
extern const WeatherIntTable4 ov01_0220673C;

void ov01_021ECF4C(WeatherSystem_Sub0_Sub8 *a0, int a1);

void ov01_021ED070(WeatherObject *a0);

void ov01_021ED0F0(SysTask *task, void *data);

void ov01_021ED31C(WeatherSystem_Sub0_Sub8 *a0, int a1);

void ov01_021ED44C(WeatherObject *a0);

void ov01_021ED474(WeatherSystem_Sub0_Sub8 *a0, UnkStruct_021ED474 *a1, GXFogSlope fogSlope, s32 arg3, GXRgb arg4, s32 arg5, s32 arg6);

void ov01_021ED584(SysTask *task, void *data);

void ov01_021ED710(SysTask *task, void *data);

void ov01_021ED924(SysTask *task, void *data);

void ov01_021EDA50(SysTask *task, void *data);

void ov01_021EDA7C(SysTask *task, void *data);

void ov01_021EDAB4(WeatherSystem_Sub0_Sub8 *a0, u32 sndSeq) {
    GF_ASSERT(a0->unkF5C == 0);

    a0->unkF5C = 1;
    a0->sndSeq = sndSeq;
    PlaySE(sndSeq);
}

void ov01_021EDAE0(WeatherSystem_Sub0_Sub8 *arg0) {
    StopSE(arg0->sndSeq, 0);
    arg0->unkF5C = 0;
}
