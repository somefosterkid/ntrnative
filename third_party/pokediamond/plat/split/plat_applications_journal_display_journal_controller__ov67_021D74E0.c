#include "applications/journal_display/journal_controller.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "generated/genders.h"

#include "applications/journal_display/journal_printer.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "trainer_info.h"
#include "unk_0208C098.h"

void JournalController_MainCallback(void *data);
void JournalController_SetVRAMBanks(void);
void JournalController_SetupBgs(BgConfig *bgConfig);
void JournalController_TeardownBgs(BgConfig *bgConfig);
void JournalController_LoadGraphics(JournalManager *journalManager);
void JournalController_InitStringUtil(JournalManager *journalManager);
void JournalController_FreeStringUtil(JournalManager *journalManager);
int JournalController_IsOpeningTransitionDone(JournalManager *journalManager);
int JournalController_HandleInput(JournalManager *journalManager);
int JournalController_TurnPageLeft(JournalManager *journalManager);
int JournalController_TurnPageRight(JournalManager *journalManager);
int JournalController_IsClosingTransitionDone(JournalManager *journalManager);
u8 JournalController_NewDirectionPageExists(JournalManager *journalManager, s8 pageChance);
void ov81_021D1360(JournalManager *journalManager);
void JournalController_LoadNewPagePalette(JournalManager *journalManager, u8 bgLayer, u8 palette);
void ov81_021D1434(JournalManager *journalManager);
u8 ov81_021D14E0(JournalManager *journalManager);
u8 ov81_021D156C(JournalManager *journalManager);

extern const u8 Unk_ov81_021D33E8[9][32];

int JournalController_Init(ApplicationManager *appMan, int *state)
{
    JournalManager *journalManager;
    SaveData *saveData;

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    G2_BlendNone();
    G2S_BlendNone();

    SetAutorepeat(4, 8);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_JOURNAL, 0x20000);

    saveData = ApplicationManager_Args(appMan);
    journalManager = ApplicationManager_NewData(appMan, sizeof(JournalManager), HEAP_ID_JOURNAL);
    memset(journalManager, 0, sizeof(JournalManager));
    journalManager->bgConfig = BgConfig_New(HEAP_ID_JOURNAL);

    journalManager->saveData = saveData;
    journalManager->journalEntry = SaveData_GetJournal(saveData);
    journalManager->trainerInfo = SaveData_GetTrainerInfo(saveData);

    App_StartScreenFade(FALSE, HEAP_ID_JOURNAL);
    Font_UseImmediateGlyphAccess(FONT_SYSTEM, HEAP_ID_JOURNAL);

    JournalController_SetVRAMBanks();
    JournalController_SetupBgs(journalManager->bgConfig);
    JournalController_LoadGraphics(journalManager);
    JournalController_InitStringUtil(journalManager);
    JournalPrinter_AddWindows(journalManager);
    JournalPrinter_PrintEntry(journalManager, 0);
    ov81_021D1434(journalManager);

    SetVBlankCallback(JournalController_MainCallback, journalManager);
    GXLayers_TurnBothDispOn();
    NetworkIcon_Init();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_67, SEQ_NONE, 0);

    return TRUE;
}

int JournalController_Main(ApplicationManager *appMan, int *state)
{
    JournalManager *journalManager = ApplicationManager_Data(appMan);

    switch (*state) {
    case JOURNAL_STATE_OPEN:
        *state = JournalController_IsOpeningTransitionDone(journalManager);
        break;
    case JOURNAL_STATE_HANDLE_INPUT:
        *state = JournalController_HandleInput(journalManager);
        break;
    case JOURNAL_STATE_TURN_LEFT:
        *state = JournalController_TurnPageLeft(journalManager);
        break;
    case JOURNAL_STATE_TURN_RIGHT:
        *state = JournalController_TurnPageRight(journalManager);
        break;
    case JOURNAL_STATE_CLOSE:
        if (JournalController_IsClosingTransitionDone(journalManager) == 1) {
            return TRUE;
        }
    }

    return FALSE;
}

int JournalController_Exit(ApplicationManager *appMan, int *state)
{
    JournalManager *journalManager = ApplicationManager_Data(appMan);

    SetVBlankCallback(NULL, NULL);

    JournalPrinter_RemoveWindows(journalManager);
    JournalController_TeardownBgs(journalManager->bgConfig);
    JournalController_FreeStringUtil(journalManager);

    Font_UseLazyGlyphAccess(FONT_SYSTEM);
    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_JOURNAL);

    return TRUE;
}

void JournalController_MainCallback(void *data);

void JournalController_SetVRAMBanks(void);

void JournalController_SetupBgs(BgConfig *bgConfig);

void JournalController_TeardownBgs(BgConfig *bgConfig);

void JournalController_LoadGraphics(JournalManager *journalManager);

void JournalController_InitStringUtil(JournalManager *journalManager);

void JournalController_FreeStringUtil(JournalManager *journalManager);

int JournalController_IsOpeningTransitionDone(JournalManager *journalManager);

int JournalController_HandleInput(JournalManager *journalManager);

int JournalController_TurnPageLeft(JournalManager *journalManager);

int JournalController_TurnPageRight(JournalManager *journalManager);

int JournalController_IsClosingTransitionDone(JournalManager *journalManager);

void ov81_021D1360(JournalManager *journalManager);

u8 JournalController_PageExists(JournalManager *journalManager, u8 page);

u8 JournalController_NewDirectionPageExists(JournalManager *journalManager, s8 pageChange);

void JournalController_LoadNewPagePalette(JournalManager *journalManager, u8 bgLayer, u8 palette);

void ov81_021D1434(JournalManager *journalManager);

void ov81_021D1450(JournalManager *journalManager, u16 *tilemapBufferSrc, u16 bgLayer, u16 param3);

u8 ov81_021D14E0(JournalManager *journalManager);

u8 ov81_021D156C(JournalManager *journalManager);
