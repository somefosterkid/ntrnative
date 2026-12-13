/* BoxView_ReloadWallpaperTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/view.h"
#include "spl_resource.h"
#include "sys_task.h"
#include "sys_task_manager.h"

void BoxView_GetWallpaperLayout(const BoxView *boxView, int boxChangeDirection, u32 *tileOffset, u32 *tilemapRow, u32 *plttSlot);
void BoxView_LoadWallpaperPltt(BoxView *boxView, const BoxCustomization *customization, int plttSlot, BOOL refreshNow);
void BoxView_LoadWallpaperTiles(BoxView *boxView, const BoxCustomization *customization, int tileStart);
void BoxView_LoadWallpaperTilemap(BoxView *boxView, const BoxCustomization *customization, u32 tilemapRow, u32 tileOffset, u32 plttSlot);

#if defined(SDK_PORT) || defined(NONMATCHING)
int sWallpaperReloadStep __asm__("dp_plat__root_gen4_dp_wt_w11g_build_dpmatch_src_BoxView_ReloadWallpaperTask_c_sWallpaperReloadStep") __attribute__((weak)) = 0;
#else
static int sWallpaperReloadStep = 0;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
u32 tileOffset __asm__("dp_plat__root_gen4_dp_wt_w11g_build_dpmatch_src_BoxView_ReloadWallpaperTask_c_tileOffset") __attribute__((weak)) = 0;
#else
static u32 tileOffset = 0;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
u32 plttSlot __asm__("dp_plat__root_gen4_dp_wt_w11g_build_dpmatch_src_BoxView_ReloadWallpaperTask_c_plttSlot") __attribute__((weak)) = 0;
#else
static u32 plttSlot = 0;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
u32 tilemapRow __asm__("dp_plat__root_gen4_dp_wt_w11g_build_dpmatch_src_BoxView_ReloadWallpaperTask_c_tilemapRow") __attribute__((weak)) = 0;
#else
static u32 tilemapRow = 0;
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
const BoxCustomization *customization __asm__("dp_plat__root_gen4_dp_wt_w11g_build_dpmatch_src_BoxView_ReloadWallpaperTask_c_customization") __attribute__((weak));
#else
static const BoxCustomization *customization;
#endif

void BoxView_ReloadWallpaperTask(SysTask *task, void *param)
{
    BoxView *boxView = param;

    switch (sWallpaperReloadStep) {
    case RELOAD_WALLPAPER_STATE_PLTT:
        BoxView_GetWallpaperLayout(boxView, 0, &tileOffset, &tilemapRow, &plttSlot);
        customization = BoxApp_GetBoxCustomization(boxView->boxApp);
        BoxView_LoadWallpaperPltt(boxView, customization, plttSlot, FALSE);
        sWallpaperReloadStep++;
        break;
    case RELOAD_WALLPAPER_STATE_TILES:
        BoxView_LoadWallpaperTilemap(boxView, customization, tilemapRow, tileOffset, plttSlot);
        BoxView_LoadWallpaperTiles(boxView, customization, tileOffset);
        sWallpaperReloadStep++;
        break;
    case RELOAD_WALLPAPER_STATE_DONE:
        boxView->taskBusy = 0;
        sWallpaperReloadStep = 0;
        SysTask_Done(task);
        break;
    }
}
