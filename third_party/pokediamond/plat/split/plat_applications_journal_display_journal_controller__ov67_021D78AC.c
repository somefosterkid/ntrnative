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

int JournalController_Init(ApplicationManager *appMan, int *state);

int JournalController_Main(ApplicationManager *appMan, int *state);

int JournalController_Exit(ApplicationManager *appMan, int *state);

void JournalController_MainCallback(void *data);

void JournalController_SetVRAMBanks(void);

void JournalController_SetupBgs(BgConfig *bgConfig);

void JournalController_TeardownBgs(BgConfig *bgConfig);

void JournalController_LoadGraphics(JournalManager *journalManager);

void JournalController_InitStringUtil(JournalManager *journalManager);

void JournalController_FreeStringUtil(JournalManager *journalManager)
{
    MessageLoader_Free(journalManager->loader);
    StringTemplate_Free(journalManager->template);
    String_Free(journalManager->string);
}

int JournalController_IsOpeningTransitionDone(JournalManager *journalManager)
{
    if (IsScreenFadeDone() == TRUE) {
        return JOURNAL_STATE_HANDLE_INPUT;
    }

    return JOURNAL_STATE_OPEN;
}

int JournalController_HandleInput(JournalManager *journalManager)
{
    if (gSystem.pressedKeys & PAD_KEY_LEFT) {
        if (JournalController_NewDirectionPageExists(journalManager, -1) == TRUE) {
            return JOURNAL_STATE_TURN_LEFT;
        }

        return JOURNAL_STATE_HANDLE_INPUT;
    }

    if (gSystem.pressedKeys & (PAD_BUTTON_A | PAD_KEY_RIGHT)) {
        if (JournalController_NewDirectionPageExists(journalManager, 1) == TRUE) {
            return JOURNAL_STATE_TURN_RIGHT;
        }

        return JOURNAL_STATE_HANDLE_INPUT;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_B) {
        if (journalManager->page != 0) {
            if (JournalController_NewDirectionPageExists(journalManager, -1) == TRUE) {
                return JOURNAL_STATE_TURN_LEFT;
            }
        } else {
            App_StartScreenFade(TRUE, HEAP_ID_JOURNAL);
            return JOURNAL_STATE_CLOSE;
        }
    }

    if (gSystem.pressedKeys & PAD_BUTTON_START) {
        App_StartScreenFade(TRUE, HEAP_ID_JOURNAL);
        return JOURNAL_STATE_CLOSE;
    }

    return JOURNAL_STATE_HANDLE_INPUT;
}

int JournalController_TurnPageLeft(JournalManager *journalManager)
{
    switch (journalManager->state) {
    case 0:
        ov81_021D1360(journalManager);
        JournalController_LoadNewPagePalette(journalManager, journalManager->bgLayer3, journalManager->page - 1);
        journalManager->page--;
        JournalPrinter_PrintEntry(journalManager, journalManager->unk_1060 ^ 1);
        journalManager->state = 1;
        Sound_PlayEffect(SEQ_SE_DP_MEKURU3_sseq);
        break;
    case 1:
        if (ov81_021D14E0(journalManager) == TRUE) {
            journalManager->unk_105F = 0;
            journalManager->state = 0;
            journalManager->unk_1060 ^= 1;

            Bg_LoadToTilemapRect(journalManager->bgConfig, journalManager->bgLayer2, journalManager->tilemapBuffer_85C, 0, 0, 32, 32);
            Bg_LoadToTilemapRect(journalManager->bgConfig, journalManager->bgLayer1, journalManager->tilemapBuffer_5C, 0, 0, 32, 32);
            Bg_ScheduleTilemapTransfer(journalManager->bgConfig, journalManager->bgLayer2);
            Bg_ScheduleTilemapTransfer(journalManager->bgConfig, journalManager->bgLayer1);

            return JOURNAL_STATE_HANDLE_INPUT;
        }
    }

    return JOURNAL_STATE_TURN_LEFT;
}

int JournalController_TurnPageRight(JournalManager *journalManager)
{
    switch (journalManager->state) {
    case 0:
        ov81_021D1360(journalManager);
        journalManager->page++;
        JournalPrinter_PrintEntry(journalManager, journalManager->unk_1060 ^ 1);
        journalManager->state = 1;
        Sound_PlayEffect(SEQ_SE_DP_MEKURU3_sseq);
        break;
    case 1:
        if (ov81_021D156C(journalManager) == TRUE) {
            journalManager->unk_105F = 0;
            journalManager->state = 0;
            journalManager->unk_1060 ^= 1;

            return JOURNAL_STATE_HANDLE_INPUT;
        }
    }

    return JOURNAL_STATE_TURN_RIGHT;
}

int JournalController_IsClosingTransitionDone(JournalManager *journalManager)
{
    return IsScreenFadeDone();
}

void ov81_021D1360(JournalManager *journalManager)
{
    if (journalManager->unk_1060 == 0) {
        journalManager->bgLayer2 = 0;
        journalManager->bgLayer1 = 2;
        journalManager->bgLayer4 = 1;
        journalManager->bgLayer3 = 3;
    } else {
        journalManager->bgLayer2 = 1;
        journalManager->bgLayer1 = 3;
        journalManager->bgLayer4 = 0;
        journalManager->bgLayer3 = 2;
    }
}

u8 JournalController_PageExists(JournalManager *journalManager, u8 page)
{
    JournalEntryTitle journalEntryTitle;

    JournalEntry_GetData(journalManager->journalEntry, &journalEntryTitle, JOURNAL_TITLE, page);

    if (journalEntryTitle.year == 0 && journalEntryTitle.month == 0 && journalEntryTitle.day == 0) {
        return FALSE;
    }

    return TRUE;
}

u8 JournalController_NewDirectionPageExists(JournalManager *journalManager, s8 pageChange)
{
    if (pageChange == 1) {
        if (journalManager->page != (MAX_JOURNAL_ENTRIES - 1) && JournalController_PageExists(journalManager, journalManager->page + 1) == TRUE) {
            return TRUE;
        }
    } else if (journalManager->page != 0 && JournalController_PageExists(journalManager, journalManager->page - 1) == TRUE) {
        return TRUE;
    }

    return FALSE;
}

void JournalController_LoadNewPagePalette(JournalManager *journalManager, u8 bgLayer, u8 palette)
{
    Bg_ChangeTilemapRectPalette(journalManager->bgConfig, bgLayer, 0, 0, 32, 32, palette);
    Bg_ScheduleTilemapTransfer(journalManager->bgConfig, bgLayer);
}

void ov81_021D1434(JournalManager *journalManager)
{
    u16 *tilemapBuffer = Bg_GetTilemapBuffer(journalManager->bgConfig, 0);
    MI_CpuCopy16(tilemapBuffer, journalManager->tilemapBuffer_85C, 0x800);
}

void ov81_021D1450(JournalManager *journalManager, u16 *tilemapBufferSrc, u16 bgLayer, u16 param3)
{
    u16 *tilemapBuffer = Bg_GetTilemapBuffer(journalManager->bgConfig, bgLayer);
    u16 j, i;

    for (i = 0; i < 32; i++) {
        if (Unk_ov81_021D33E8[param3][i] == 0xff) {
            Bg_FillTilemapRect(journalManager->bgConfig, bgLayer, 0, i, 0, 1, 32, 0);
            continue;
        }

        for (j = 0; j < 32; j++) {
            tilemapBuffer[j * 32 + i] = tilemapBufferSrc[j * 32 + Unk_ov81_021D33E8[param3][i]];
        }
    }

    Bg_ScheduleTilemapTransfer(journalManager->bgConfig, bgLayer);
}

u8 ov81_021D14E0(JournalManager *journalManager)
{
    ov81_021D1450(journalManager, journalManager->tilemapBuffer_85C, journalManager->bgLayer2, journalManager->unk_105F);
    ov81_021D1450(journalManager, journalManager->tilemapBuffer_5C, journalManager->bgLayer1, journalManager->unk_105F);
    JournalController_LoadNewPagePalette(journalManager, journalManager->bgLayer1, journalManager->page + 1);

    journalManager->unk_105F++;

    if (journalManager->unk_105F == 9) {
        Bg_SetPriority(journalManager->bgLayer4, 0);
        Bg_SetPriority(journalManager->bgLayer3, 1);
        Bg_SetPriority(journalManager->bgLayer2, 2);
        Bg_SetPriority(journalManager->bgLayer1, 3);
        return TRUE;
    }

    return FALSE;
}

u8 ov81_021D156C(JournalManager *journalManager)
{
    ov81_021D1450(journalManager, journalManager->tilemapBuffer_85C, journalManager->bgLayer4, 8 - journalManager->unk_105F);
    ov81_021D1450(journalManager, journalManager->tilemapBuffer_5C, journalManager->bgLayer3, 8 - journalManager->unk_105F);
    JournalController_LoadNewPagePalette(journalManager, journalManager->bgLayer3, journalManager->page);

    if (journalManager->unk_105F == 1) {
        Bg_SetPriority(journalManager->bgLayer4, 0);
        Bg_SetPriority(journalManager->bgLayer3, 1);
        Bg_SetPriority(journalManager->bgLayer2, 2);
        Bg_SetPriority(journalManager->bgLayer1, 3);
    }

    journalManager->unk_105F++;

    if (journalManager->unk_105F == 9) {
        return TRUE;
    }

    return FALSE;
}
