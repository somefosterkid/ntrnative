#include "overlay005/ov5_021D5BC0.h"

#include <nitro.h>
#include <string.h>

#include "field/field_system.h"
#include "overlay005/ov5_021EA714.h"
#include "overlay056/ov56_022561C0.h"

#include "field_comm_manager.h"
#include "game_overlay.h"

FS_EXTERN_OVERLAY(overlay56);

typedef struct BottomScreenHandlers {
    // clang-format off
    void (* initFn)(FieldSystem *);
    BOOL (* isRunningDummyFn)(FieldSystem *);
    void (* endFn)(FieldSystem *);
    BOOL (* isDoneFn)(FieldSystem *);
    // clang-format on
} BottomScreenHandlers;

void ov5_021D5C4C(FieldSystem *fieldSystem);
void ov5_021D5C54(FieldSystem *fieldSystem);
void ov5_021D5C5C(FieldSystem *fieldSystem);
void ov5_021D5C78(FieldSystem *fieldSystem);
void ov5_021D5C80(FieldSystem *fieldSystem);
void ov5_021D5C88(FieldSystem *fieldSystem);
BOOL ov5_021D5CA0(FieldSystem *fieldSystem);
BOOL ov5_021D5CAC(FieldSystem *fieldSystem);
BOOL ov5_021D5CA8(FieldSystem *fieldSystem);

extern const BottomScreenHandlers sBottomScreenHandlers[4];

int FieldSystem_GetBottomScreenIndex(FieldSystem *fieldSystem);

void FieldSystem_InitBottomScreen(FieldSystem *fieldSystem);

BOOL FieldSystem_IsBottomScreenRunningDummy(FieldSystem *fieldSystem);

void FieldSystem_EndBottomScreen(FieldSystem *fieldSystem);

BOOL FieldSystem_IsBottomScreenDone(FieldSystem *fieldSystem);

void ov5_021D5C4C(FieldSystem *fieldSystem);

void ov5_021D5C54(FieldSystem *fieldSystem);

void ov5_021D5C5C(FieldSystem *fieldSystem);

void ov5_021D5C78(FieldSystem *fieldSystem)
{
    ov5_021EA790(fieldSystem);
}

void ov5_021D5C80(FieldSystem *fieldSystem)
{
    FieldCommManager_PauseUndergroundResources();
}

void ov5_021D5C88(FieldSystem *fieldSystem);

BOOL ov5_021D5CA0(FieldSystem *fieldSystem);

BOOL ov5_021D5CA8(FieldSystem *fieldSystem);

BOOL ov5_021D5CAC(FieldSystem *fieldSystem);
