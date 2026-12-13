#include "applications/poketch/poketch_button.h"

#include <nitro.h>
#include <string.h>

#include "heap.h"
#include "touch_screen.h"

void PoketchButton_Init(PoketchButton *button);
void PoketchButton_ChangeState(PoketchButton *button, enum ButtonEventState state);
void PoketchButton_IncrementTimer(PoketchButton *button);
u32 PoketchButton_CheckTimers(PoketchButton *button);
u32 Button_OnIdle(PoketchButton *button, BOOL touched, BOOL tapped);
u32 Button_OnPressed(PoketchButton *button, BOOL touched, BOOL tapped);
u32 Button_OnCheckDoubleTap(PoketchButton *button, BOOL touched, BOOL tapped);
u32 Button_OnDoubleTap(PoketchButton *button, BOOL touched, BOOL tapped);
u32 Button_OnReset(PoketchButton *button, BOOL touched, BOOL tapped);

PoketchButtonManager *PoketchButtonManager_New(const TouchScreenHitTable *hitTable, u32 numButtons, PoketchButtonCallback callback, void *callbackData, u32 heapID);

void PoketchButtonManager_Free(PoketchButtonManager *buttonManager);

// These functions all return ButtonManagerState values.
typedef u32 (*const ButtonEvent[])(PoketchButton *button, BOOL touched, BOOL tapped);
ButtonEvent sButtonEvents = {
    Button_OnIdle,
    Button_OnPressed,
    Button_OnCheckDoubleTap,
    Button_OnDoubleTap,
    Button_OnReset
};

void PoketchButtonManager_Update(PoketchButtonManager *buttonManager);

void PoketchButtonManager_SetButtonTimer(PoketchButtonManager *buttonManager, u32 buttonIndex, u32 timerIndex, u16 time);

void PoketchButtonManager_SetRepeatTime(PoketchButtonManager *buttonManager, u32 index, u16 repeatTime);

void PoketchButtonManager_ResetButtonState(PoketchButtonManager *buttonManager, u32 index);

void PoketchButton_Init(PoketchButton *button);

/** Use enum ButtonEventState for state input. */
void PoketchButton_ChangeState(PoketchButton *button, enum ButtonEventState state);

/** Use enum ButtonEventState for state input. */
void PoketchButton_ChangeState_NoReset(PoketchButton *button, enum ButtonEventState state);

void PoketchButton_IncrementTimer(PoketchButton *button);

u32 PoketchButton_CheckTimers(PoketchButton *button);

u32 Button_OnIdle(PoketchButton *button, BOOL touched, BOOL tapped);

u32 Button_OnPressed(PoketchButton *button, BOOL touched, BOOL tapped);

u32 Button_OnCheckDoubleTap(PoketchButton *button, BOOL touched, BOOL tapped);

u32 Button_OnDoubleTap(PoketchButton *button, BOOL touched, BOOL tapped);

u32 Button_OnReset(PoketchButton *button, BOOL touched, BOOL tapped);
