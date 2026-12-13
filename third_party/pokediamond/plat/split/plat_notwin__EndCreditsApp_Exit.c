/* EndCreditsApp_Exit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/end_credits/strings.h"
#include "heap.h"
#include "message.h"
#include "overlay_manager.h"
#include "render_oam.h"
#include "sprite.h"
#include "sys_task.h"
#include "system.h"

#include "../notwin/ov84_end_credits.h"

BOOL EndCreditsApp_Exit(ApplicationManager *appMan, int *state)
{
    DpEndCreditsApp *app = ApplicationManager_Data(appMan);

    switch (*state) {
    case 0: {
        OSIntrMode enabled = OS_DisableInterrupts();
        SysTask_Done(app->vblankTask);
        OS_RestoreInterrupts(enabled);
        SetVBlankCallback(NULL, NULL);
        (*state)++;
        break;
    }
    case 1:
        EndCreditsStrings_FreeManager(app->stringsBottom);
        EndCreditsStrings_FreeManager(app->stringsTop);
        MessageLoader_Free(app->msgLoader);
        ov84_021D8000(app);
        ov84_021D7AB8(app);
        ov84_021D7A84(app);
        (*state)++;
        break;
    case 2:
        SpriteList_Delete(app->spriteList);
        RenderOam_Free();
        (*state)++;
        break;
    case 3:
        ApplicationManager_FreeData(appMan);
        Heap_Destroy(75);
        return TRUE;
    }

    return FALSE;
}
