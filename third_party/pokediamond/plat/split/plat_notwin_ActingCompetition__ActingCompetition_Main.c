#include "bg_window.h"
#include "nitro/fs/overlay.h"
#include "nitro/gx/gx.h"
#include "nitro/mi/memory.h"
#include "screen_fade.h"
#include "sound.h"
#include "constants/narc.h"
#include "screen_fade.h"
#include "sound.h"
#include "constants/narc.h"
#include "constants/heap.h"
#include "font.h"
#include "heap.h"
#include "message.h"
#include "network_icon.h"
#include "nitro/fs/overlay.h"
#include "overlay_manager.h"
#include "palette.h"
#include "particle_system.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_decls/struct_02012744_decl.h"
#include "sys_task_manager.h"
#include "system.h"
#include "touch_pad.h"
#include "vram_transfer.h"
#include "battle_anim/battle_anim_system.h"

#include "../notwin/ov12_0222D5C0.h"

void ov12_0222DDC4(UnkStruct_ActingCompetition *data);
void ov12_0222DEEC(UnkStruct_ActingCompetition *data);
void include_unk_ov17_02253784(UnkStruct_ActingCompetition *data);
void ov12_0222E0FC(UnkStruct_ActingCompetition *data);
void ov12_022319FC(BgConfig *bgConfig);
void ov12_02231AE8(void *p);
void ov12_02233848(UnkStruct_ov12_02233A8C *p);
void ov12_02231378(G3DPipelineBuffers *p);
void ParticleSystem_FreeAll(void);
void LockTextSpeed(void);
void DestroyMsgData(MessageLoader *loader);
void FreeBgTilemapBuffer(BgConfig *bgConfig, u8 bgLayer);
void GfGfx_EngineATogglePlanes(u8 layerMask, u8 enable);
void Main_SetVBlankIntrCB(Callback cb, void *data);
void MessageFormat_Delete(StringTemplate *template);
void PaletteData_FreeBuffers(PaletteData *paletteData, enum PaletteBufferID bufferID);
void RemoveWindow(Window *window);
void String_Delete(String *string);
void SysTask_Destroy(SysTask *task);
void UnloadOverlayByID(const FSOverlayID overlayID);
void sub_020072E8(PokemonSpriteManager *monSpriteMan);
void sub_020117BC(UnkStruct_02012744 *param0);
FS_EXTERN_OVERLAY(overlay11);
struct Contest;
u16 Contest_GetRNGNext(struct Contest *contest);
BOOL sub_020828BC(struct Contest *contest);
void ov12_022410A0(void *p);
void ov12_02241114(void *p, UnkStruct_ActingCompetition *data);
extern int (*const ov12_02244A10[])(UnkStruct_ActingCompetition *, UnkStruct_ActingCompetition_1648 *);
extern const RenderOamTemplate ov12_022449C8;
extern const CharTransferTemplateWithModes ov12_0224499C;
extern const SpriteResourceCapacities ov12_022449B0;
void ov12_0222DB18(SysTask *task, void *data);
void ov12_0222DAE4(void *data);
G3DPipelineBuffers *ov12_022312D8(enum HeapID heapID);
void ov12_0222DCEC(UnkStruct_ActingCompetition *data);
void *ov12_02231A24(struct Contest *contest, UnkStruct_ov12_02233A8C *p, void *q);
void ov12_0222DB50(BgConfig *bgConfig);
void ov12_0222DCAC(void);
void ov12_0222DFC4(UnkStruct_ActingCompetition *data);
void ov12_0222E0F8(UnkStruct_ActingCompetition *data);
void ov12_0222DC80(UnkStruct_ActingCompetition *data);
void ov12_022335B0(UnkStruct_ActingCompetition *data);
void ov12_0222DD20(UnkStruct_ActingCompetition *data);
void ov12_0222DE30(UnkStruct_ActingCompetition *data);
void ov12_02232C08(void *p, u16 *moves);
void ov12_02231B4C(void *p, int a, int b, int c);
void ov12_02233758(UnkStruct_ov12_02233A8C *p);
void Main_SetVBlankIntrCB(Callback cb, void *data);
BOOL IsPaletteFadeFinished(void);

FS_EXTERN_OVERLAY(battle_anim);

BOOL ActingCompetition_Init(ApplicationManager *appMan);

BOOL ActingCompetition_Main(ApplicationManager *appMan, int *state) {
    UnkStruct_ActingCompetition *data = ApplicationManager_Data(appMan);
    int result;

    Contest_GetRNGNext(data->unk_00);

    switch (*state) {
    case 0:
        if (IsPaletteFadeFinished() == TRUE) {
            *state = 1;
        }
        break;
    case 1:
        if (sub_020828BC(data->unk_00) == TRUE) {
            result = ov12_02244A10[data->unk_822](data, &data->unk_1648);

            if (result == 1 || result == 2) {
                if (result == 1) {
                    data->unk_822++;
                } else {
                    data->unk_822 = data->unk_1648.unk_02;
                }

                MI_CpuFill8(&data->unk_1648, 0, sizeof(UnkStruct_ActingCompetition_1648));
            } else if (result == 3) {
                *state = 2;
                MI_CpuFill8(&data->unk_1648, 0, sizeof(UnkStruct_ActingCompetition_1648));
                StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_UNK_32, FADE_TYPE_UNK_32, 0, 6, 1, HEAP_ID_21);
                break;
            }
        }

        ov12_022410A0(data->unk_C30);
        ov12_02241114(data->unk_C30, data);

        if (data->unk_1650 == 1) {
            *state = 2;
            MI_CpuFill8(&data->unk_1648, 0, sizeof(UnkStruct_ActingCompetition_1648));
            StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_UNK_32, FADE_TYPE_UNK_32, 0, 6, 1, HEAP_ID_21);
        }
        break;
    case 2:
        if (IsPaletteFadeFinished() == TRUE) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL ActingCompetition_Exit(ApplicationManager *appMan, int *state) {
    UnkStruct_ActingCompetition *data = ApplicationManager_Data(appMan);

    ParticleSystem_FreeAll();
    BattleAnimSystem_Delete(data->unk_0C.unk_20);
    ov12_0222DDC4(data);
    ov12_0222DEEC(data);
    include_unk_ov17_02253784(data);
    ov12_0222E0FC(data);
    RemoveWindow(&data->unk_0C.unk_28);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, GX_PLANEMASK_NONE);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG1, GX_PLANEMASK_NONE);
    FreeBgTilemapBuffer(data->unk_0C.unk_24, 1);
    FreeBgTilemapBuffer(data->unk_0C.unk_24, 2);
    FreeBgTilemapBuffer(data->unk_0C.unk_24, 3);
    ov12_022319FC(data->unk_0C.unk_24);
    ov12_02231AE8(data->unk_81C);
    SpriteSystem_FreeResourcesAndManager(data->unk_0C.unk_18, data->unk_0C.unk_1C);
    SpriteSystem_Free(data->unk_0C.unk_18);
    VramTransfer_Free();
    ov12_02233848(&data->unk_0C);
    sub_020072E8(data->unk_0C.unk_04);
    Font_Free(FONT_SUBSCREEN);
    sub_020117BC(data->unk_0C.unk_54);
    PaletteData_FreeBuffers(data->unk_0C.unk_50, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffers(data->unk_0C.unk_50, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffers(data->unk_0C.unk_50, PLTTBUF_MAIN_OBJ);
    PaletteData_FreeBuffers(data->unk_0C.unk_50, PLTTBUF_SUB_OBJ);
    PaletteData_Free(data->unk_0C.unk_50);
    String_Delete(data->unk_0C.unk_4C);
    MessageFormat_Delete(data->unk_0C.unk_48);
    DestroyMsgData(data->unk_0C.unk_38);
    DestroyMsgData(data->unk_0C.unk_3C);
    DestroyMsgData(data->unk_0C.unk_40);
    DestroyMsgData(data->unk_0C.unk_44);
    Heap_Free(data->unk_0C.unk_24);
    SysTask_Destroy(data->unk_04);
    ov12_02231378(data->unk_08);
    DisableTouchPad();
    ApplicationManager_FreeData(appMan);
    Main_SetVBlankIntrCB(NULL, NULL);
    DisableHBlank();
    Heap_Destroy(HEAP_ID_21);
    LockTextSpeed();
    NetworkIcon_Destroy();
    UnloadOverlayByID((u32)(uintptr_t)&SDK_OVERLAY_overlay11_ID);
    UnloadOverlayByID((u32)(uintptr_t)&SDK_OVERLAY_battle_anim_ID);
    return TRUE;
}
