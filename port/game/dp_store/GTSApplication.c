// The GTS's application slots (overlay 80) on the PC: no server, so it ends at once. The script command that starts it
// (00B2) waits for the end and reads no result. The arguments belong to the application: the original's exit frees them
// (FieldSystem_LaunchGTSApp allocates them and keeps no pointer), so this one must as well.
#define ApplicationManager_Args OverlayManager_GetField18

#include "heap.h"
#include "overlay_manager.h"

BOOL GTSApplication_Init(ApplicationManager *appMan, int *state)
{
    return TRUE;
}

BOOL GTSApplication_Main(ApplicationManager *appMan, int *state)
{
    return TRUE;
}

BOOL GTSApplication_Exit(ApplicationManager *appMan, int *unused)
{
    Heap_Free(ApplicationManager_Args(appMan));
    return TRUE;
}
