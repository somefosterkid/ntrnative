/* SearchForWiFiDistributionEvent: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "overlay_manager.h"
#include "sound_playback.h"

#include "../notwin/ov83_02230714.h"

int ov83_02239F34(ApplicationManager *appMan, void *state);
void ToggleWaitDial(UnkStruct_ov83_02230714_1 *appData, BOOL show);
void ShowMysteryGiftMenuOptions(ApplicationManager *appMan, int windowBaseTile, u32 textEntryId);
void ClearWindowTilemapAndCopyToVram(Window *window);
void *OverlayManager_GetData(ApplicationManager *appMan);

void SearchForWiFiDistributionEvent(ApplicationManager *appMan, int *state)
{
    UnkStruct_ov83_02230714_1 *appData = OverlayManager_GetData(appMan);

    switch (ov83_02239F34(appMan, appData->unk_15DC)) {
    case 0:
        break;
    case 1:
        memcpy(appData->unk_8C, appData->unk_15FC, sizeof(appData->unk_8C));
        ToggleWaitDial(appData, FALSE);
        appData->unk_84 = 0x1b;
        *state = 0x13;
        break;
    case 2:
    case 3:
        ToggleWaitDial(appData, FALSE);
        *state = 0x11;
        break;
    case 4:
        ClearWindowTilemapAndCopyToVram(&appData->unk_2624);
        Window_Remove(&appData->unk_2624);
        Bg_ClearTilemap(appData->unk_00, 0);
        Sound_PlayEffect(0x5DC);
        ShowMysteryGiftMenuOptions(appMan, 0xc4, 0);
        *state = 3;
        break;
    }
}
