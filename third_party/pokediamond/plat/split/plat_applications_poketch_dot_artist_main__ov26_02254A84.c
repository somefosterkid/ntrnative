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

void Free(PoketchDotArtist *appData);

void SaveCallback(void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchDotArtist *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchDotArtist *appData, enum DotArtistState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchDotArtist *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchDotArtistGraphics_StartTask(appData->graphics, DOT_ARTIST_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchDotArtistGraphics_TaskIsNotActive(appData->graphics, DOT_ARTIST_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchDotArtist *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (PoketchDotArtistGraphics_TaskIsNotActive(appData->graphics, DOT_ARTIST_GRAPHICS_UPDATE)) {
        u32 x, y;

        if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
            if ((x >= POKETCH_SCREEN_MIN_X) && (y >= POKETCH_SCREEN_MIN_Y)) {
                x = (x - POKETCH_SCREEN_MIN_X) / TILE_WIDTH_PIXELS;
                y = (y - POKETCH_SCREEN_MIN_Y) / TILE_WIDTH_PIXELS;

                if ((x < CANVAS_WIDTH) && (y < CANVAS_HEIGHT)) {
                    if (((appData->x != x) || (appData->y != y)) || (TouchScreen_Tapped() == TRUE)) {

                        appData->dotArt.dots[y][x]++;
                        if (appData->dotArt.dots[y][x] > 4) {
                            appData->dotArt.dots[y][x] = 1;
                        }

                        appData->x = x;
                        appData->y = y;

                        PoketchDotArtistGraphics_StartTask(appData->graphics, DOT_ARTIST_GRAPHICS_UPDATE);
                    }
                }
            }
        }
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchDotArtist *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchDotArtistGraphics_StartTask(appData->graphics, DOT_ARTIST_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchDotArtistGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
