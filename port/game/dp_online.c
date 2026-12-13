// Diamond's and Pearl's online play on the PC: none, as Platinum's (port/game/plat_online.c). The decomp's online side is
// overlay 04 (NitroDWC / NintendoWFC / the libvct voice chat), 13 (the Wi-Fi settings), 80 (the Global Trade Station),
// 82 (the Wi-Fi Battle Tower) and 83 (the Mystery Gift download), plus the SSL helpers in the main binary. The PC has no
// access point: every entry point below answers what the game's own "no connection" path tests for, so the menus show
// their own text and go back (the DS with no access point in range does the same). The list is the decomp handover's
// stubs.tsv (41 entry points; the 26 NNS_* names in stubs_notonline.tsv are sound and not here); the value of each is
// from what its callers do with the result (the comments say how it was decided).
//
// Overlay loads (the handover's overlay_loads.tsv) are not stubbed: the decomp's own loaders (wifi_overlays.c) call
// Overlay_LoadByID, which on the PC maps the overlay's ID and runs none of its code, since the code is replaced here.
// Which loader takes which overlay is decided by ADDRESS (the names headers disagree: sub_02088858 and sub_02088868 load
// and unload overlay 04, sub_020888BC and sub_020888CC load and unload overlay 79; Overlay_LoadWFCSettingsOverlay /
// Overlay_UnloadWFCSettingsOverlay are overlay 13, GTS and the Battle Tower are the template slots of overlays 80 and 82).
//
// Local wireless (the DS-to-DS link: wmbuf's patch, as Platinum's) is not touched here.
//
// What a failed connection looks like to the game: the error code and type of port/src/stub_online.c (no access point in
// range). The link's state machine (arm9 unk_02031734.c) waits for ever on a 0 from the connect step and from the link's
// step, and goes to its error state on a negative value: those two return the error.
#include <nitro.h>

#define ERROR_NO_ACCESS_POINT (-50099)
#define ERROR_TYPE_DISCONNECT 6

// ---- the SSL helpers in the main binary (the NitroWiFi's decrypt, only called by the closed SSL layer) -----------------

void CPSi_SslCleanup(void) {
}

void CPSi_big_div() {
}

void CPSi_char_from_big() {
}

// ---- the DWC base library (overlay 04) --------------------------------------------------------------------------------

void DWC_ClearError(void) {
}

BOOL DWC_NdCleanupAsync(void *callback) {
    (void)callback;
    return FALSE;   // the download library was never started: nothing to clean up (no caller reads the result)
}

// ---- NintendoWFC (overlay 04): the game's wrapper over DWC ------------------------------------------------------------

void NintendoDWC_SetDataTransferCallbacks(void *serverCallback, void *clientCallback) {
    (void)serverCallback;
    (void)clientCallback;
}

// The online library's start (its block, the heap): the next step, the connection, gives the error
void NintendoWFC_Init(void *param0, int heapID) {
    (void)param0;
    (void)heapID;
}

int NintendoWFC_ConnectToDWCServer(void) {
    return ERROR_NO_ACCESS_POINT;   // sub_020333F0: negative = the error state (0 = call me again, for ever)
}

u8 NintendoWFC_GetFriendStatus(int friendIdx) {
    (void)friendIdx;
    return 0;   // offline: callers count the others and act on 6 (online and joinable)
}

int NintendoWFC_GetHostFriendIdx(void) {
    return -1;   // no host (the original without its work, too)
}

BOOL NintendoWFC_GetVoiceChatEnabled(void) {
    return FALSE;   // what the original answers without its work
}

BOOL NintendoWFC_IsPlayerSpeaking(void) {
    return FALSE;
}

void NintendoWFC_SetFriendStatusesBuffer(void *buffer, int friendStatusSize) {
    (void)buffer;
    (void)friendStatusSize;
}

void NintendoWFC_SetVoiceChatEnabled(BOOL enabled) {
    (void)enabled;
}

void NintendoWFC_SetVoiceChatEnabled_Battle(BOOL enabled) {
    (void)enabled;
}

// The DP matchmaker's start: asm in the decomp, takes its arguments in registers (cdecl ignores extra ones)
BOOL NintendoWFC_StartConnectionWithFriends_DP() {
    return FALSE;   // not connected
}

void NintendoWFC_Stop(void) {
}

// ---- overlay 04's functions the decomp has not named (addresses: the callers' tests decide the value) --------------------

int ov04_021D7800() {
    return ERROR_NO_ACCESS_POINT;   // the link's step (NintendoWFC_Process): negative = the error state, 0 = call me again
}

BOOL ov04_021D78FC() {
    return FALSE;
}

BOOL ov04_021D79B4() {
    return FALSE;
}

int ov04_021D7F8C(void) {
    return 0;   // the pending error (negative): none. A value here would turn the end of the link into the error state again
}

u32 ov04_021D8018(void) {
    return 0xFFFFFFFF;   // the console's number in the link: none (0 would be "the host", and count as connected)
}

// NintendoWFC_GetErrorCode: the message for an error code; the one code there is here is an access point not found (500xx)
int ov04_021D80E0(int errorCode, int errorType) {
    (void)errorType;
    return errorCode / 100 == 500 ? 5 : 0;
}

// NintendoWFC_EndConnection: TRUE = the link is down (the two callers wait for it before they free the link's work)
BOOL ov04_021D82BC() {
    return TRUE;
}

void ov04_021D836C() {
}

void ov04_021D83A8() {
}

BOOL ov04_021D8478(const void *statusData, int size) {
    (void)statusData;
    (void)size;
    return FALSE;
}

s32 ov04_021D8640(void) {
    return -1;   // the friend who joined last: none (0 is the first friend: the club's menu would show him as a guest)
}

// DWC_GetLastErrorEx: both out values are always written (ov83_02239DF0 reads them whatever the result)
int ov04_021DD718(int *code, int *type) {
    if (code != NULL) {
        *code = ERROR_NO_ACCESS_POINT;
    }
    if (type != NULL) {
        *type = ERROR_TYPE_DISCONNECT;
    }
    return 0;   // no error is waiting to be handled
}

int ov04_021DD9DC() {
    return 0;   // callers compare with 1 (the access point's data is there): it is not
}

int ov04_021DDB08(const void *ssid, u16 len) {
    (void)ssid;
    (void)len;
    return 0;   // the link's level: its one caller asks only while the game is connected
}

int ov04_021DDC1C() {
    return 0;   // DWC_GetInetStatus: not initialised
}

BOOL ov04_021EAE90(u8 aid, const void *buffer, int size) {
    (void)aid;
    (void)buffer;
    (void)size;
    return FALSE;   // the voice chat's send: no peer
}

BOOL ov04_021EB044(u8 aid, const void *buffer, int size) {
    (void)aid;
    (void)buffer;
    (void)size;
    return FALSE;   // the voice chat's reliable send: not sent
}

// ---- overlay 13 (the Wi-Fi settings), 80 (the GTS), 82 (the Wi-Fi Battle Tower), 83 (Mystery Gift) ------------------------

void ov13_02211E60(int heapID) {
    (void)heapID;   // the settings' start: its overlay has no code on the PC
}

// The online applications' slots: dp_store/GTSApplication.c, dp_store/WifiBattleTower_App.c.

// The Mystery Gift download's step function (SearchForWiFiDistributionEvent's switch: 0 = keep working, 1 = a gift was
// found, 2 and 3 = failed, 4 = back to the menu). 3 = the failure (the wait dial goes and the game shows its own
// "could not connect" text), so the player is never left waiting on a connection that cannot come
int ov83_02239F34(void *appMan, void *state) {
    (void)appMan;
    (void)state;
    return 3;
}

// DWC_Init (sub_020337E8, at the game's start): the settings in the flash are fine (a PC has none to find damaged)
int DWC_Init(void *work) {
    (void)work;
    return 0;
}

// the GameSpy HTTP client (overlay 04) the decomp's HTTP module (overlay 79) calls: Platinum's four, under D/P's names
// (DWC_InitGHTTP, DWC_ProcessGHTTP, DWC_ShutdownGHTTP, DWC_GetGHTTPData; port/game/plat_online.c has the reasons)
int ov04_021EB59C(const char *gameCode) {
    (void)gameCode;
    return FALSE;   // HTTP_Init takes this as an error
}

int ov04_021EB524(void) {
    return FALSE;
}

int ov04_021EB550(void) {
    return TRUE;
}

int ov04_021EB3B8(const char *url, void *completed, void *param) {
    (void)url, (void)completed, (void)param;
    return -1;   // the request does not start (below 0)
}

// the Global Trade Station's error screen and its search list's panel: their screens do not open without a connection
void ov04_021DDBBC(void) {
}

void GTSSearchListing_DrawRequirementsInfo(void *window, void *gtsMessages, void *speciesMessages, void *requirements) {
    (void)window;
    (void)gtsMessages;
    (void)speciesMessages;
    (void)requirements;
}
