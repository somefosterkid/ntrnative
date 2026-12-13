/* TradeSequence_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum receive_phase.c/main.c + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "cutscenes/trade_sequence/main.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "nitro/fx/fx.h"
#include "nitro/gx/gx.h"
#include "nnsys/g2d/g2d_OAM.h"
#include "overlay_manager.h"
#include "pokemon.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "spl_resource.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/daycare.h"
#include "struct_defs/species.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

BOOL ov81_02237FE8(BoxPokemon *boxMon);
void ov81_022380F4(SysTask *unused, void *param);
void DeferredFree_Init(void);
void GfGfx_DisableEngineBPlanes(void);
void *OverlayManager_GetField18(ApplicationManager *appMan);

int TradeSequence_Init(ApplicationManager *appMan, int *unused)
{
    if (IsScreenFadeDone()) {
        TradeSequenceData *sequenceData;

        Heap_Create(3, 0x39, 98304);
        Heap_Create(3, 0x3a, 98304);
        DeferredFree_Init();
        Sound_SetSceneAndPlayBGM(3, 0x492, 1);

        sequenceData = ApplicationManager_NewData(appMan, sizeof(TradeSequenceData), 0x39);

        if (sequenceData) {
            sequenceData->animationTemplate = OverlayManager_GetField18(appMan);
            sequenceData->currentPhase = 0;
            sequenceData->bgConfig = BgConfig_New(0x39);
            sequenceData->strBuffer = String_Init(400, 0x39);
            sequenceData->msgLoader = MessageLoader_Init(0, 0x1a, 0x137, 0x39);
            sequenceData->strTemplate = StringTemplate_Default(0x39);

            switch (sequenceData->animationTemplate->tradeType) {
            case 1:
                StringTemplate_SetNickname(sequenceData->strTemplate, 0, (BoxPokemon *)(sequenceData->animationTemplate->sendingPokemon));
                StringTemplate_SetNickname(sequenceData->strTemplate, 1, (BoxPokemon *)(sequenceData->animationTemplate->receivingPokemon));
                StringTemplate_SetPlayerName(sequenceData->strTemplate, 2, sequenceData->animationTemplate->otherTrainer);
                sequenceData->flipSprite = ov81_02237FE8((BoxPokemon *)(sequenceData->animationTemplate->receivingPokemon));
                break;
            case 2:
                StringTemplate_SetNickname(sequenceData->strTemplate, 0, (BoxPokemon *)(sequenceData->animationTemplate->sendingPokemon));
                break;
            case 4:
                StringTemplate_SetNickname(sequenceData->strTemplate, 1, (BoxPokemon *)(sequenceData->animationTemplate->receivingPokemon));
                sequenceData->flipSprite = ov81_02237FE8((BoxPokemon *)(sequenceData->animationTemplate->receivingPokemon));
                break;
            }

            NNS_G2dInitOamManagerModule();

            RenderOam_Init(0, 128, 0, 32, 1, 127, 0, 32, 0x39);
            sequenceData->spriteList = SpriteList_InitRendering(64, &sequenceData->renderer, 0x39);
            SetSubScreenViewRect(&(sequenceData->renderer), 0, 192 + 40 << FX32_SHIFT);

            sequenceData->sendingSpecies = BoxPokemon_GetValue((BoxPokemon *)(sequenceData->animationTemplate->sendingPokemon), 5, NULL);
            sequenceData->receivingSpecies = BoxPokemon_GetValue((BoxPokemon *)(sequenceData->animationTemplate->receivingPokemon), 5, NULL);
            sequenceData->currentPhaseData = NULL;

            SetVBlankCallback(NULL, NULL);
            DisableHBlank();
            GXLayers_DisableEngineALayers();
            GfGfx_DisableEngineBPlanes();

            GX_SetVisiblePlane(0);
            GXS_SetVisiblePlane(0);

            sequenceData->task = SysTask_CreateOnPrintQueue(ov81_022380F4, sequenceData, 1);
            sequenceData->currentPhaseData = NULL;
        }

        return 1;
    }

    return 0;
}
