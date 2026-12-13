#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/alarm_clock/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch.h"
#include "rtc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"
#include "dpcall/GF_RTC_CopyTime.h"

#define BUTTON_SET_ALARM   0
#define BUTTON_EDIT_ALARM  1
#define BUTTON_HOUR_UP     2
#define BUTTON_HOUR_DOWN   3
#define BUTTON_MINUTE_UP   4
#define BUTTON_MINUTE_DOWN 5

typedef struct PoketchAlarmClock {
    u8 state;
    u8 subState;
    u8 shouldExit;
    AlarmClockData clockData;
    AlarmClockGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    PoketchButtonManager *buttonManager;
    u32 pressedButton;
    u32 buttonState;
    RTCTime currentTime;
    BOOL alwaysFalse;
    BOOL currentTimeLoaded;
} PoketchAlarmClock;

typedef BOOL (*StateFunc)(PoketchAlarmClock *);

enum AlarmClockState {
    STATE_LOAD_APP = 0,
    STATE_EDITING_ALARM,
    STATE_ALARM_SET,
    STATE_ALARM_BLARING,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchAlarmClock *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);
void InitCurrentTime(AlarmClockData *clockData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchAlarmClock *appData, enum AlarmClockState newState);
BOOL State_LoadApp(PoketchAlarmClock *appData);
BOOL State_EditingAlarm(PoketchAlarmClock *appData);
BOOL State_AlarmSet(PoketchAlarmClock *appData);
BOOL State_AlarmBlaring(PoketchAlarmClock *appData);
BOOL State_UnloadApp(PoketchAlarmClock *appData);

BOOL AlwaysFalse(PoketchAlarmClock *appData);
void UpdateCurrentTime(PoketchAlarmClock *appData);
BOOL GetCurrentTime(PoketchAlarmClock *appData, u32 *hour, u32 *minute);
BOOL ActivateAlarm(AlarmClockData *clockData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void InitCurrentTime(AlarmClockData *clockData);

void Free(PoketchAlarmClock *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchAlarmClock *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchAlarmClock *appData, enum AlarmClockState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchAlarmClock *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchAlarmClockGraphics_TaskIsNotActive(appData->graphics, ALARM_CLOCK_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);

            if (appData->clockData.alarmSet) {
                ChangeState(appData, STATE_ALARM_SET);
            } else {
                ChangeState(appData, STATE_EDITING_ALARM);
            }
        }
        break;
    }

    return FALSE;
}

BOOL State_EditingAlarm(PoketchAlarmClock *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_SET_ALARM) {
            appData->clockData.alarmSet = TRUE;
            InitCurrentTime(&appData->clockData);
            Poketch_SetAlarm(appData->poketch, TRUE, appData->clockData.alarmHour, appData->clockData.alarmMinute);
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_SHOW_CURRENT_TIME);
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            appData->subState++;
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_EDIT_ALARM) {
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH || appData->buttonState == BUTTON_MANAGER_STATE_REPEAT) {
            switch (appData->pressedButton) {
            case BUTTON_HOUR_UP:
                if (++appData->clockData.alarmHour > 23) {
                    appData->clockData.alarmHour = 0;
                }
                break;
            case BUTTON_HOUR_DOWN:
                if (--appData->clockData.alarmHour < 0) {
                    appData->clockData.alarmHour = 23;
                }
                break;
            case BUTTON_MINUTE_UP:
                if (++appData->clockData.alarmMinute > 59) {
                    appData->clockData.alarmMinute = 0;
                }
                break;
            case BUTTON_MINUTE_DOWN:
                if (--appData->clockData.alarmMinute < 0) {
                    appData->clockData.alarmMinute = 59;
                }
                break;
            }

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS);
            break;
        }
        break;
    case 1:
        if (PoketchAlarmClockGraphics_TaskIsNotActive(appData->graphics, ALARM_CLOCK_GRAPHICS_SHOW_CURRENT_TIME)) {
            ChangeState(appData, STATE_ALARM_SET);
        }
        break;
    }

    return FALSE;
}

BOOL State_AlarmSet(PoketchAlarmClock *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (ActivateAlarm(&appData->clockData)) {
            ChangeState(appData, STATE_ALARM_BLARING);
            return FALSE;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_EDIT_ALARM) {
            appData->clockData.alarmSet = FALSE;
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_ENTER_EDIT_MODE);
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            ChangeState(appData, STATE_EDITING_ALARM);
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_SET_ALARM) {
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            break;
        }

        if (AlwaysFalse(appData) == FALSE) {
            UpdateCurrentTime(appData);
        }

        u32 hour, minute;

        if (GetCurrentTime(appData, &hour, &minute)) {
            if (minute != appData->clockData.currentMinute) {
                appData->clockData.currentMinute = minute;
                appData->clockData.currentHour = hour;
                PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS);
                appData->subState++;
                break;
            }
        }
        break;
    case 1:
        if (PoketchAlarmClockGraphics_TaskIsNotActive(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS)) {
            appData->subState = 0;
        }
        break;
    }

    return FALSE;
}

BOOL State_AlarmBlaring(PoketchAlarmClock *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_SOUND_ALARM);
        appData->subState++;
        break;
    case 1:
        if (ActivateAlarm(&appData->clockData) == FALSE) {
            StopSoundingAlarm(appData->graphics);
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_SHOW_CURRENT_TIME);
            ChangeState(appData, STATE_ALARM_SET);
            return FALSE;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton == BUTTON_EDIT_ALARM) {
            appData->clockData.alarmSet = FALSE;
            StopSoundingAlarm(appData->graphics);
            PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_ENTER_EDIT_MODE);
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            ChangeState(appData, STATE_EDITING_ALARM);
            return FALSE;
        }

        if (AlwaysFalse(appData) == FALSE) {
            UpdateCurrentTime(appData);
        }

        u32 hour, minute;

        if (GetCurrentTime(appData, &hour, &minute)) {
            if (minute != appData->clockData.currentMinute) {
                appData->clockData.currentMinute = minute;
                appData->clockData.currentHour = hour;
                PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_UPDATE_DIGITS);
            }
        }
        break;
    }

    return FALSE;
}

BOOL AlwaysFalse(PoketchAlarmClock *appData)
{
    return appData->alwaysFalse;
}

void UpdateCurrentTime(PoketchAlarmClock *appData)
{
    if (appData->alwaysFalse == FALSE) {
        GF_RTC_CopyTime(&appData->currentTime);
        appData->currentTimeLoaded = TRUE;
    }
}

BOOL GetCurrentTime(PoketchAlarmClock *appData, u32 *hour, u32 *minute)
{
    if (appData->currentTimeLoaded) {
        *hour = appData->currentTime.hour;
        *minute = appData->currentTime.minute;
        return TRUE;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchAlarmClock *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchAlarmClockGraphics_StartTask(appData->graphics, ALARM_CLOCK_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchAlarmClockGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL ActivateAlarm(AlarmClockData *clockData)
{
    return clockData->currentHour == clockData->alarmHour && clockData->currentMinute == clockData->alarmMinute;
}
