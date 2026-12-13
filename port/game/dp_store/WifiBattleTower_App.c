// The Wi-Fi Battle Tower's application slots (overlay 82) on the PC: no server, so it ends at once. The field task that
// starts it (sub_0205FCC4) copies the application's result out of the arguments into a script variable, and nothing sets
// that field before: it must be written here. 1 is what the same task gives when there is no login to connect with.
#define ApplicationManager_Args OverlayManager_GetField18

#include "struct_defs/struct_0206BC70.h"

#include "overlay_manager.h"

#define RESULT_NOT_CONNECTED 1

BOOL WifiBattleTower_AppInit(ApplicationManager *appMan, int *state)
{
    UnkStruct_0206BC70 *args = ApplicationManager_Args(appMan);

    args->unk_20 = RESULT_NOT_CONNECTED;
    return TRUE;
}

BOOL WifiBattleTower_AppMain(ApplicationManager *appMan, int *state)
{
    return TRUE;
}

BOOL WifiBattleTower_AppExit(ApplicationManager *appMan, int *state)
{
    return TRUE;
}
