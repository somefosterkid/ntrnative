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
extern const WindowTemplate Unk_ov101_021D8588[1];
void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D0D80(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov101_021D0F3C *v0;
    UnkStruct_ov101_021D13C8 *v1;
    UnkStruct_0203E348 *v2;

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_79, 0x80000);

    v0 = ApplicationManager_NewData(appMan, sizeof(UnkStruct_ov101_021D0F3C), HEAP_ID_79);
    memset(v0, 0, sizeof(UnkStruct_ov101_021D0F3C));
    v2 = ApplicationManager_Args(appMan);
    v0->unk_00 = v2;
    v1 = ov101_021D0F6C(v0->unk_00);
    v0->unk_04 = v1;

    ov101_021D19BC(v1);
    ov101_021D186C(v1);
    ov101_021D0F9C(v1);
    ov101_021D121C(v1);
    ov101_021D13C8(v1);
    ov101_021D150C();
    ov101_021D1550(v1);
    ov101_021D1A28(v1);
    ov101_021D59AC(v1);
    ov101_021D5AF0(v1);
    ov101_021D5C28(v1);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_66, SEQ_NONE, 0);
    ov101_021D18C0(v1);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 8, 1, HEAP_ID_79);

    return 1;
}

int ov101_021D0E40(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov101_021D0F3C *v0 = ApplicationManager_Data(appMan);
    UnkStruct_ov101_021D13C8 *v1 = v0->unk_04;

    switch (*param1) {
    case 0:
        if (IsScreenFadeDone()) {
            (*param1)++;
        }
        break;
    case 1:
        if (ov101_021D1AAC(v1) == 1) {
            (*param1)++;
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_79);
            ov101_021D1894(v1, UnkEnum_ov101_021D1894_00);
        }
        break;
    case 2:
        if (IsScreenFadeDone() == FALSE) {
            break;
        }
        (*param1)++;
    case 3:
        if (ov101_021D18B4(v1) == 0) {
            return 1;
        }
    }

    OverworldAnimManagerList_Render(v1->unk_44C);
    ov101_021D80D4(v1->unk_450);

    return 0;
}

int ov101_021D0EE4(ApplicationManager *appMan, int *param1)
{
    UnkStruct_ov101_021D0F3C *v0 = ApplicationManager_Data(appMan);
    UnkStruct_ov101_021D13C8 *v1 = v0->unk_04;

    SetVBlankCallback(NULL, NULL);

    ov101_021D0F3C(v0, v1);

    ov101_021D1884(v1);
    ov101_021D107C(v1);
    ov101_021D1458(v1);

    ov101_021D1A4C(v1);
    ov101_021D18E4(v1);

    ov101_021D19D4(v1);
    ov101_021D0F94(v1);

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_79);

    return 1;
}

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1)
{
    u32 v0 = param1->unk_60;

    if (v0 > 50000) {
        v0 = 50000;
    }

    (*param0->unk_00->unk_00) = v0;
    param0->unk_00->unk_0C = param1->unk_20;

    if (param0->unk_00->records != NULL) {
        GameRecords_AddToRecordValue(param0->unk_00->records, RECORD_UNK_014, param1->unk_0C);
    }
}

UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0)
{
    UnkStruct_ov101_021D13C8 *v0 = ov101_021D1998(sizeof(UnkStruct_ov101_021D13C8));

    v0->unk_60 = *(param0->unk_00);
    v0->unk_88 = param0->unk_04;
    v0->msgBoxFrame = param0->msgBoxFrame;

    return v0;
}

void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0)
{
    Heap_Free(param0);
}

void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_43C = BgConfig_New(HEAP_ID_79);

    ov101_021D1098();
    ov101_021D10B8(param0->unk_43C);
    ov101_021D11D0();

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG2, 1);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, 0);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, 0);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);

    G2_SetBG0Priority(0);
    G2_SetBG1Priority(1);
    G2_SetBG2Priority(2);
    G2_SetBG3Priority(3);
    G2S_SetBG0Priority(0);
    G2S_SetBG1Priority(1);
    G2S_SetBG2Priority(2);
    G2S_SetBG3Priority(3);
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_OBJ, 8, 9);

    SetVBlankCallback(ov101_021D197C, param0);
}

void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D11A4(param0->unk_43C);
    ov101_021D15A4(param0);
    ov101_021D1544();
}

void ov101_021D1098(void);

void ov101_021D10B8(BgConfig *param0);

void ov101_021D11A4(BgConfig *param0);

void ov101_021D11D0(void);

void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D13C8(UnkStruct_ov101_021D13C8 *param0);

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
