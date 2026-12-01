#include <dwc.h>

#include "global.h"
#include "sprite_resources_header.h"
#include "pm_string.h"
#include "save.h"
#include "options.h"
#include "pokemon_types_def.h"
#include "sys_task.h"
#include "sprite.h"
#include "overlay_41_sprite_resource_collection.h"
#include "message_format.h"
#include "frontier_pokemon.h"
#include "wifi_battle_tower_match_candidate.h"
#include "save_frontier.h"
#include "sav_system_info.h"
#include "overlay_70_gtsapplication_state.h"
#include "msgdata.h"

struct BgConfig;

struct BoxPokemon;

struct DWCstAccLoginId;

struct DWCstAccUserData;

struct DWCstInetControl;

struct FrontierPokemon;

struct G2dRenderer;

struct Menu;

struct MsgData;

struct Options;

struct SaveData;

struct Sprite;

struct SpriteList;

struct SpriteResource;

struct SpriteResourceCollection;

struct SpriteResourcesHeader;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct SysInfo;

struct NintendoWfcConnect;

struct WifiBattleTowerDownloadBuffer;

struct WifiBattleTowerDownloadData;

struct WifiBattleTowerMatchCandidate;

struct WifiBattleTowerRecord;

struct WifiPlayerProfile;

struct Window;

struct WorldExchangeTrainer;

struct WorldExchangeTrainerError;

struct tagDWCWDSData;



typedef u16 charcode_t;

enum TaskState {
    TASK_STATE_ACTIVE = 0,
    TASK_STATE_INACTIVE,
};

typedef struct WifiPlayerProfile {
    FrontierPokemon mons[3];
    charcode_t name[7 + 1];
    u8 version;
    u8 language;
    u8 country;
    u8 region;
    u8 trainerInfoId[4];
    s8 no1Sentence[8];
    union {
        struct {
            u8 sLotoId : 1;
            u8 gender : 1;
            u8 : 6;
        };
        u8 unused2;
    };
    u8 appearance;
    s8 battleSentences[24];
    u16 ratingScore;
} WifiPlayerProfile;

typedef struct WifiBattleTowerDownloadBuffer {
    WifiPlayerProfile wifiPlayerProfile[7];
    WifiBattleTowerMatchCandidate matchCandidates[30];
} WifiBattleTowerDownloadBuffer;

typedef struct {
    WifiBattleTowerRecord *record;
    WifiBattleTowerDownloadData *downloadData;
    SysInfo *systemData;
    SaveData *saveData;
    Options *options;
    DWCUserData *userData;
    int mode;
    int profileId;
    int unk_20;
    int unk_24;
} UnkStruct_0206BC70;

typedef struct {
    SysTask *unk_00;
    BOOL unk_04;
    u16 unk_08[4][16];
    u16 unk_88[21][16];
    s16 unk_328;
    s8 unk_32A;
    u8 unk_32B;
} UnkStruct_ov61_0222C3B0;

typedef struct Menu Menu;

enum WifiBattleTowerState {
    BT_STATE_INITIAL_PROMPT = 0,
    BT_STATE_INITIAL_YES_NO_MENU,
    BT_STATE_INIT_INET,
    BT_STATE_WAIT_INET_CONNECT,
    BT_STATE_INIT_NAS_LOGIN,
    BT_STATE_WAIT_NAS_LOGIN,
    BT_STATE_INIT_HTTP,
    BT_STATE_REQUEST_INFO,
    BT_STATE_WAIT_INFO,
    BT_STATE_SET_PROFILE,
    BT_STATE_WAIT_SET_PROFILE,
    BT_STATE_REQUEST_ROOM_COUNT,
    BT_STATE_WAIT_ROOM_COUNT,
    BT_STATE_SELECT_OPPONENT_PROMPT,
    BT_STATE_DRAW_OPPONENT_SELECT,
    BT_STATE_SELECT_OPPONENT,
    BT_STATE_DOWNLOAD_PROMPT,
    BT_STATE_REQUEST_DOWNLOAD,
    BT_STATE_WAIT_DOWNLOAD,
    BT_STATE_DOWNLOAD_COMPLETE_PROMPT,
    BT_STATE_ALREADY_CHALLENGED_PROMPT,
    BT_STATE_EXIT_PROMPT,
    BT_STATE_EXIT_YES_NO,
    BT_STATE_EXIT_MATCH_LIST_PROMPT,
    BT_STATE_EXIT_MATCH_LIST_YES_NO,
    BT_STATE_UPLOAD_PROMPT,
    BT_STATE_REQUEST_UPLOAD,
    BT_STATE_WAIT_UPLOAD,
    BT_STATE_UPLOAD_COMPLETE_PROMPT,
    BT_STATE_SELECT_RANK_PROMPT,
    BT_STATE_DRAW_RANK_SELECT,
    BT_STATE_SELECT_RANK,
    BT_STATE_MATCH_LIST_SELECT_PROMPT,
    BT_STATE_DRAW_MATCH_LIST_SELECT,
    BT_STATE_SELECT_MATCH_LIST,
    BT_STATE_DOWNLOAD_MATCH_LIST_PROMPT,
    BT_STATE_REQUEST_MATCH_LIST,
    BT_STATE_WAIT_MATCH_LIST,
    BT_STATE_MATCH_LIST_COMPLETE_PROMPT,
    BT_STATE_INIT_SAVE,
    BT_STATE_WAIT_SAVE,
    BT_STATE_GOODBYE_PROMPT,
    BT_STATE_CLEANUP_INET,
    BT_STATE_DISCONNECTING_PROMPT,
    BT_STATE_IDLE,
    BT_STATE_DISCONNECT_ENTRY,
    BT_STATE_END_SESSION,
    BT_STATE_WAIT_TEXT,
    BT_STATE_WAIT_TEXT_YES_NO,
    BT_STATE_WAIT_TEXT_TIMED,
    BT_STATE_DISCONNECT_YES_NO,
    BT_STATE_CONNECTED_PROMPT,
    BT_STATE_CONNECTED_YES_NO_MENU,
    BT_STATE_SHOW_ERROR,
    BT_STATE_ERROR_CLEANUP,
    BT_STATE_SHOW_DWC_ERROR,
    BT_STATE_DWC_ERROR_ACK,
};

typedef struct NintendoWfcConnect {
    UnkStruct_0206BC70 *args;
    BgConfig *bgConfig;
    u8 padding_0008[8];
    int screen;
    int nextScreen;
    int unk_0018;
    enum WifiBattleTowerState state;
    enum WifiBattleTowerState nextState;
    void *heapMem;
    NNSFndHeapHandle expHeap;
    DWCInetControl inetControl;
    u32 ownRank;
    u32 rank;
    int roomCount;
    u32 room;
    struct { struct { u8 team[168]; u16 name[16]; u8 useDefaultName : 1; u8 gender : 1; u8 pad : 6; u8 trainerClass; u8 messages[24]; u16 score; } trainers[7]; struct { u16 name[8]; u8 padding_10[2]; u8 country; u8 region; u8 padding_14[4]; u8 greeting[8]; u8 useDefaultName : 1; u8 gender : 1; u8 unk_20_2 : 6; u8 unk_21; } leaders[30]; } downloadBuffer;
    struct { u8 team[168]; u16 *playerName; u8 unkAC[12]; u8 gameVersion; u8 gameLanguage; u8 playerCountry; u8 playerRegion; u32 trainerId; u8 unkC0[8]; u8 unkC8_0 : 1; u8 playerGender : 1; u8 unkC8_2 : 6; u8 trainerClass; u8 towerMessages[24]; u16 unkE2; } uploadRecord;
    u8 padding_0BBC[20];
    MessageFormat *msgFormat;
    MsgData *msgDataTower;
    MsgData *msgDataWfc;
    MsgData *msgDataError;
    String *msgString;
    String *titleString;
    String *roomString;
    String *rankString;
    String *errorString;
    u32 textPrinterId;
    SpriteList *spriteList;
    G2dRenderer renderer;
    SpriteResourceCollection *resMan[4];
    SpriteResource *resObjs[3][4];
    struct SpriteResourcesHeader spriteHeaders[3];
    u8 padding_0DD0[36];
    struct Sprite *sprites[9];
    Window msgWindow;
    Window rankWindow;
    Window roomWindow;
    Window titleWindow;
    Window errorWindow;
    u8 padding_0E68[228];
    struct WaitingIcon *waitingIcon;
    int dwcError;
    int dwcErrorCode;
    int dwcErrorType;
    int httpResult;
    int messageTimer;
    struct { u8 version; u8 language; u8 country; u8 region; u32 otId; u16 name[8]; u32 unk18; u8 macAddress[8]; char wiiAddress[51]; u8 unk57[5]; u32 wiiNotificationsEnabled; u16 registrationCodePrefix; u16 registrationCode; } profile;
    WorldExchangeTrainerError profileResponse;
    s16 subState;
    s16 subTimer;
    int timeoutCounter;
    struct { SysTask *task; BOOL active; u16 basePltt[64]; u16 cyclePltt[336]; s16 index; s8 direction; u8 tick; u32 screens; } paletteCycle;
    struct YesNoPrompt *yesNoPrompt;
    struct { u8 unk_0; u8 maxValue; s8 value; u8 cursor; s16 digitPos; u8 state; u8 nextState; s8 digits[3]; u8 unk_B; } numberInput;
    Window numberInputWindow;
    struct Window buttonWindows[3];
    struct { u8 isBgRect; u8 state; u8 target; u8 timer; u8 width; u8 height; u8 x; u8 y; u16 pressedPltt; u16 normalPltt; } buttonFlash;
    u16 padColumn[2];
    u32 twoDigits;
    struct { BgConfig *bgConfig; Sprite *cursorSprite; Window yesWindow; Window noWindow; enum HeapID heapID; u8 initialChoice; u8 state; u8 bgPltt; u8 bgLayer; u8 fontPltt; u8 baseTile; u8 textBgLayer; u8 choice; int cursorOffsetY; } yesNoMenu;
} NintendoWfcConnect;

enum WifiBattleTowerLoopState {
    BT_LOOP_STATE_WAIT_FOR_WIRELESS_DRIVER,
    BT_LOOP_STATE_INIT,
    BT_LOOP_STATE_WAIT_FADE,
    BT_LOOP_STATE_MAIN,
    BT_LOOP_STATE_FINISH,
    BT_LOOP_STATE_EXIT,
};

void sub_020399EC(void);

void ov72_0223A444(NintendoWfcConnect *appState);

int ov72_022392BC(NintendoWfcConnect *appState);

int ov72_022392BC(NintendoWfcConnect *appState) {
    switch (DWC_NASLoginProcess()) {
    case DWC_NASLOGIN_STATE_SUCCESS:
        appState->state = BT_STATE_INIT_HTTP;
        break;
    case DWC_NASLOGIN_STATE_ERROR:
    case DWC_NASLOGIN_STATE_CANCELED:
    case DWC_NASLOGIN_STATE_DIRTY:
        ov72_0223A444(appState);
        {
            int errCode;
            DWCErrorType errType;
            DWCError err;

            err = DWC_GetLastErrorEx(&errCode, &errType);
            appState->dwcError = err;
            appState->dwcErrorCode = errCode;

            DWC_ClearError();
            DWC_CleanupInet();

            appState->state = BT_STATE_SHOW_DWC_ERROR;

            switch (errType) {
            case DWC_ETYPE_LIGHT:
            case DWC_ETYPE_SHOW_ERROR:
                appState->state = BT_STATE_SHOW_DWC_ERROR;
                break;
            case DWC_ETYPE_SHUTDOWN_GHTTP:
                DWC_ShutdownGHTTP();
                appState->state = BT_STATE_SHOW_DWC_ERROR;
                break;
            case DWC_ETYPE_DISCONNECT:
                appState->state = BT_STATE_SHOW_DWC_ERROR;
                break;
            case DWC_ETYPE_SHUTDOWN_FM:
                DWC_ShutdownFriendsMatch();
                appState->state = BT_STATE_SHOW_DWC_ERROR;
                break;
            case DWC_ETYPE_SHUTDOWN_ND:
            case DWC_ETYPE_FATAL:
                sub_020399EC();
                break;
            }

            if ((errCode < -20000) && (errCode >= -29999)) {
                appState->state = BT_STATE_SHOW_DWC_ERROR;
            }
        }
        break;
    }

    return BT_LOOP_STATE_MAIN;
}
