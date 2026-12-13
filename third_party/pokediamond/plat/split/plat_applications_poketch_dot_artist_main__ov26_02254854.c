#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/dot_artist/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#define PACKED_SIZE ((CANVAS_WIDTH * CANVAS_HEIGHT) / 4)

typedef struct PoketchDotArtist {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u32 x;
    u32 y;
    DotArt dotArt;
    DotArtistGraphics *graphics;
    PoketchSystem *poketchSys;
    u8 packedData[PACKED_SIZE];
} PoketchDotArtist;

typedef BOOL (*StateFunc)(PoketchDotArtist *);

enum DotArtistState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchDotArtist *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchDotArtist *appData);
void Exit(void *appData);

void SetupDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt);
static inline u8 LoadDot(const u8 *packedData, int index);
static inline void SaveDot(u8 *packedData, int index, int value);
void LoadDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt, Poketch *poketch);
void SaveDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt, Poketch *poketch);
void InitDotArtGrid(DotArt *dotArt);
void SaveCallback(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchDotArtist *appData, enum DotArtistState newState);
BOOL State_LoadApp(PoketchDotArtist *appData);
BOOL State_UpdateApp(PoketchDotArtist *appData);
BOOL State_UnloadApp(PoketchDotArtist *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchDotArtist *dotArtist = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchDotArtist));

    if (dotArtist != NULL) {
        if (Init(dotArtist, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, dotArtist, 1) != NULL) {
                *appData = dotArtist;
                PoketchSystem_SetSaveFunction(SaveCallback, dotArtist);
                return TRUE;
            }
        }

        Heap_Free(dotArtist);
    }

    return FALSE;
}

BOOL Init(PoketchDotArtist *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    appData->poketchSys = poketchSys;
    SetupDotArtGrid(appData, &appData->dotArt);

    if (PoketchDotArtistGraphics_New(&appData->graphics, &appData->dotArt, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->x = CANVAS_WIDTH + 1;
        appData->y = CANVAS_HEIGHT + 1;

        return TRUE;
    }

    return FALSE;
}

void SetupDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt)
{
    Poketch *poketch = PoketchSystem_GetPoketchData(appData->poketchSys);

    if (Poketch_DotArtModified(poketch)) {
        LoadDotArtGrid(appData, dotArt, poketch);
    } else {
        InitDotArtGrid(dotArt);
    }
}

static inline u8 LoadDot(const u8 *packedData, int index)
{
    return (packedData[(index / 4)] >> ((index & 0x3) * 2)) & 0x3;
}

static inline void SaveDot(u8 *packedData, int index, int value)
{
    packedData[(index / 4)] |= ((value & 0x3) << ((index & 0x3) * 2));
}

void LoadDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt, Poketch *poketch)
{
    int x, y, index;

    Poketch_CopyDotArtData(poketch, appData->packedData);

    index = 0;

    for (y = 0; y < CANVAS_HEIGHT; y++) {
        for (x = 0; x < CANVAS_WIDTH; x++) {
            dotArt->dots[y][x] = LoadDot(appData->packedData, index++) + 1;
        }
    }
}

void SaveDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt, Poketch *poketch)
{
    int x, y, index;

    MI_CpuClear8(appData->packedData, PACKED_SIZE);

    index = 0;

    for (y = 0; y < CANVAS_HEIGHT; y++) {
        for (x = 0; x < CANVAS_WIDTH; x++) {
            SaveDot(appData->packedData, index++, dotArt->dots[y][x] - 1);
        }
    }

    Poketch_ModifyDotArtData(poketch, appData->packedData);
}

void InitDotArtGrid(DotArt *dotArt);

void Free(PoketchDotArtist *appData);

void SaveCallback(void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchDotArtist *appData, enum DotArtistState newState);

BOOL State_LoadApp(PoketchDotArtist *appData);

BOOL State_UpdateApp(PoketchDotArtist *appData);

BOOL State_UnloadApp(PoketchDotArtist *appData);
