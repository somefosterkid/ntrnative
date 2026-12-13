/* Evolution_Begin: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "bag.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "evolution.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_records.h"
#include "generated/pokemon_data_params.h"
#include "hardware_palette.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "network_icon.h"
#include "nitro/mi/memory.h"
#include "palette.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_anim.h"
#include "pokemon_sprite.h"
#include "poketch.h"
#include "render_text.h"
#include "render_window.h"
#include "spl_resource.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/pokemon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_0201567C.h"

s32 Evolution_CreateSprites(EvolutionData *);
s32 Evolution_InitGraphics(EvolutionData *, BgConfig *);
void SysTask_Evolution(SysTask *, void *);
s32 sub_0206DE24(void);
s32 sub_0206DE4C(void);
G3DPipelineBuffers *sub_0206DE78(enum HeapID);
PaletteAnimator *sub_020142EC(PaletteData *param0, u16 param1, u16 param2, enum HeapID heapID);
void sub_020143A8(PaletteAnimator *param0, u8 param1);
u32 sub_020222F0(void);
u32 sub_02022300(void);
void sub_0206DF18(void);

EvolutionData *Evolution_Begin(Party *party, Pokemon *mon, int targetSpecies, Options *options, int showContest, Pokedex *pokedex, Bag *bag, GameRecords *records, Poketch *poketch, int method, int flags, enum HeapID heapID) {
    u32 sp20;
    u32 sp1C;
    Options *sp18;
    Pokemon *sp14;
    EvolutionData *temp_r0;
    PaletteAnimator *temp_r0_3;
    PaletteData *temp_r0_2;

    sp14 = mon;
    sp18 = options;
    temp_r0 = Heap_Alloc(heapID, sizeof(EvolutionData));
    MIi_CpuClearFast(0U, temp_r0, sizeof(EvolutionData));
    sp1C = sub_020222F0();
    MIi_CpuClear16(0U, GetHardwareMainBgPaletteAddress(), sp1C);
    sp20 = sub_02022300();
    MIi_CpuClear16(0U, GetHardwareSubBgPaletteAddress(), sp20);
    temp_r0->party = party;
    temp_r0->mon = sp14;
    temp_r0->currentSpecies = (u16) Pokemon_GetValue(sp14, MON_DATA_SPECIES, NULL);
    temp_r0->targetSpecies = (u16) targetSpecies;
    temp_r0->heapID = heapID;
    temp_r0_2 = PaletteData_New(heapID);
    temp_r0->paletteData = temp_r0_2;
    PaletteData_SetAutoTransparent(temp_r0_2, 1);
    PaletteData_AllocBuffer(temp_r0->paletteData, PLTTBUF_MAIN_BG, 0x200U, heapID);
    PaletteData_AllocBuffer(temp_r0->paletteData, PLTTBUF_SUB_BG, 0x200U, heapID);
    PaletteData_AllocBuffer(temp_r0->paletteData, PLTTBUF_MAIN_OBJ, 0x1C0U, heapID);
    PaletteData_AllocBuffer(temp_r0->paletteData, PLTTBUF_SUB_OBJ, 0x200U, heapID);
    temp_r0->bgConfig = BgConfig_New(heapID);
    temp_r0->window = Window_New(heapID, 1U);
    temp_r0->options = sp18;
    temp_r0->pipelineBuffers = sub_0206DE78(heapID);
    sub_0206DE24();
    sub_0206DE4C();
    sub_0206DF18();
    Evolution_InitGraphics(temp_r0, temp_r0->bgConfig);
    Window_Add(temp_r0->bgConfig, temp_r0->window, 1U, 2U, 0x13U, 0x1BU, 4U, 0xBU, 0x1FU);
    Window_FillTilemap(temp_r0->window, 0xFFU);
    Window_DrawMessageBoxWithScrollCursor(temp_r0->window, 0U, 1U, 0xAU);
    temp_r0->monSpriteMan = PokemonSpriteManager_New(heapID);
    temp_r0->monAnimMan = PokemonAnimManager_New(heapID, 1, 0U);
    temp_r0->done = 0;
    temp_r0->delay = 2;
    temp_r0->msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x144U, (u32) heapID);
    temp_r0->strTemplate = StringTemplate_Default((u32) heapID);
    temp_r0->string = String_Init(0x140U, (u32) heapID);
    temp_r0->monSummary = Heap_Alloc(heapID, sizeof(PokemonSummary));
    MIi_CpuClearFast(0U, temp_r0->monSummary, sizeof(PokemonSummary));
    temp_r0->monSummary->showContest = showContest;
    temp_r0->pokedex = pokedex;
    temp_r0->bag = bag;
    temp_r0->records = records;
    temp_r0->poketch = poketch;
    temp_r0->method = method;
    temp_r0->flags = flags;
    Evolution_CreateSprites(temp_r0);
    PaletteData_StartFade(temp_r0->paletteData, 0xFU, 0xFFFFU, 1, 0x10U, 0U, 0U);
    PokemonSpriteManager_StartFadeAll(temp_r0->monSpriteMan, 0x10, 0, 0, 0);
    temp_r0_3 = sub_020142EC(temp_r0->paletteData, 0U, 0xBU, heapID);
    temp_r0->unk_58 = temp_r0_3;
    sub_020143A8(temp_r0_3, 1U);
    SysTask_Start(SysTask_Evolution, temp_r0, 0U);
    RenderControlFlags_SetCanABSpeedUpPrint(1);
    NetworkIcon_Init();
    return temp_r0;
}
