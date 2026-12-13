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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchDotArtist *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void SetupDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt);

static inline u8 LoadDot(const u8 *packedData, int index)
{
    return (packedData[(index / 4)] >> ((index & 0x3) * 2)) & 0x3;
}

static inline void SaveDot(u8 *packedData, int index, int value)
{
    packedData[(index / 4)] |= ((value & 0x3) << ((index & 0x3) * 2));
}

void LoadDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt, Poketch *poketch);

void SaveDotArtGrid(PoketchDotArtist *appData, DotArt *dotArt, Poketch *poketch);

void InitDotArtGrid(DotArt *dotArt);

void Free(PoketchDotArtist *appData)
{
    SaveDotArtGrid(appData, &appData->dotArt, PoketchSystem_GetPoketchData(appData->poketchSys));
    PoketchDotArtistGraphics_Free(appData->graphics);

    Heap_Free(appData);
}

void SaveCallback(void *appData)
{
    PoketchDotArtist *dotArtist = appData;
    SaveDotArtGrid(dotArtist, &dotArtist->dotArt, PoketchSystem_GetPoketchData(dotArtist->poketchSys));
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchDotArtist *appData, enum DotArtistState newState);

BOOL State_LoadApp(PoketchDotArtist *appData);

BOOL State_UpdateApp(PoketchDotArtist *appData);

BOOL State_UnloadApp(PoketchDotArtist *appData);
