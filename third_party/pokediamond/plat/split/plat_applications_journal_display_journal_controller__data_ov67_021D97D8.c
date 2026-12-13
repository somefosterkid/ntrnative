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

const u8 Unk_ov81_021D33E8[9][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

int JournalController_Init(ApplicationManager *appMan, int *state);

int JournalController_Main(ApplicationManager *appMan, int *state);

int JournalController_Exit(ApplicationManager *appMan, int *state);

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
