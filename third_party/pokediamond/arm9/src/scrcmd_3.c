#include "global.h"

#include "heap.h"
#include "map_header.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon_storage_system.h"
#include "sav_chatot.h"
#include "save_vars_flags.h"
#include "scrcmd.h"

extern void *FieldSysGetAttrAddr(FieldSystem *fieldSystem, u8 idx);
extern SaveFashionData *Save_FashionData_Get(SaveData *save);

extern void Contest_StartCommSync(void *param1, u8 param2);
extern void Contest_IsSyncState(void *param1, u8 param2);
extern BOOL SystemFlag_CheckGameCompleted(SaveVarsFlags *state);
extern void *Contest_Init(void *param1);
extern void Contest_EndContest(void *param1, SaveData *save, u32 mapSec, struct JournalEntry *param4);
extern void Contest_Free(void *param1);
extern void Contest_BufferJudgeName(void *param1, u16 param2, MessageFormat *msgFormat, u16 param4);
extern void Contest_BufferContestantTrainerName(void *param1, u16 param2, MessageFormat *msgFormat, u16 param4);
extern void Contest_BufferMonNickname(void *param1, u16 param2, MessageFormat *msgFormat, u16 param4);
extern void Contest_SetUpLinkContest(void *param1);
extern void Contest_IsCommTaskDone(void *param1);
extern void FieldTask_InitRunContestTask(FieldTask *taskManager, void *param2);
extern void Contest_BufferContestRank(void *param1, MessageFormat *msgFormat, u16 param3);
extern void Contest_BufferContestType(void *param1, MessageFormat *msgFormat, u16 param3);
extern void Contest_BufferWinningContestantTrainerName(void *param1, MessageFormat *msgFormat, u16 param3);
extern u16 Contest_True(void *param1);
extern void Contest_BufferWinningContestantMonName(void *param1, MessageFormat *msgFormat, u16 param3);
extern u16 Contest_GetPlayerContestPlacement(void *param1);
extern u16 Contest_GetWinningContestantEntryNum(void *param1);
extern u16 Contest_GetPlayerContestantEntryNum(void *param1);
extern u16 Contest_GetContestantObjEventGFX(void *param1, u16 param2);
extern u16 Contest_GetContestantMonContestFame(void *param1, u16 param2);
extern u16 Contest_GetContestMode(void *param1);
extern void Contest_GetContestInfo(void *param1, u16 *param2, u16 *param3, u16 *param4, u16 *param5);
extern u16 Contest_CheckPlayerMonHasRibbon(void *param1);
extern void Contest_SetRibbonName(void *param1, MessageFormat *msgFormat, u16 param3, s32 param4);
extern u16 Contest_CalcFirstTimeVictoryAccessoryReward(void *param1);
extern void Contest_LockAutoScrollForLinkContests(void *param1);
extern void Contest_LockTextSpeed(void *param1);
extern void Contest_StartCameraFlashTask(void *param1, u16 param2);
extern BOOL Contest_CameraFlashTaskDone(void *param1);

extern void HBlankSystem_Stop(struct HBlankSystem *param1);
extern void HBlankSystem_Start(struct HBlankSystem *param1);

extern void sub_020825A0(void *param1, u32 *param2, u32 *param3, u32 *param4, u32 *param5, u32 *param6);

extern void ov06_0224D3E8(FieldTask *taskManager);

static BOOL sub_0203FEF4(ScriptContext *ctx);
static BOOL sub_020401F0(ScriptContext *ctx);
static BOOL sub_02040618(ScriptContext *ctx);

BOOL ScrCmd_Unk00F8(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    Contest_StartCommSync(*miscDataPtr, ScriptGetVar(ctx));

    return FALSE;
}

BOOL ScrCmd_Unk00F9(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    ctx->data[0] = ScriptGetVar(ctx);

    SetupNativeScript(ctx, sub_0203FEF4);

    return TRUE;
}

static BOOL sub_0203FEF4(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    Contest_IsSyncState(*miscDataPtr, ctx->data[0]);
}

BOOL ScrCmd_Unk00FA(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    PlayerProfile *player = Save_PlayerData_GetProfile(FieldSystem_GetSaveData(ctx->fieldSystem));
    u32 var1 = ScriptGetVar(ctx);
    u32 var2 = ScriptGetVar(ctx);
    u32 var3 = ScriptGetVar(ctx);
    u32 monSlot = ScriptGetVar(ctx);
    Pokemon *pokemon = Party_GetMonByIndex(SaveArray_Party_Get(ctx->fieldSystem->saveData), monSlot);
    String *str = PlayerProfile_GetPlayerName_NewString(player, HEAP_ID_4);
    UnkStruct_Scrcmd3 unk;

    unk.unk0 = var2;
    unk.unk1 = var1;
    unk.unk2 = var3;

    unk.unk3 = SystemFlag_CheckGameCompleted(Save_VarsFlags_Get(ctx->fieldSystem->saveData));

    unk.nationalDexFlag = Pokedex_GetNatDexFlag(Save_Pokedex_Get(ctx->fieldSystem->saveData));
    unk.monSlot = monSlot;

    unk.pokemon = pokemon;
    unk.playerName = str;
    unk.profile = player;

    unk.saveFashionData = Save_FashionData_Get(ctx->fieldSystem->saveData);
    unk.options = Save_PlayerData_GetOptionsAddr(ctx->fieldSystem->saveData);
    unk.saveData = ctx->fieldSystem->saveData;
    unk.chatotSoundClip = Save_Chatot_Get(ctx->fieldSystem->saveData);

    *miscDataPtr = Contest_Init(&unk);

    String_Delete(str);

    return FALSE;
}

BOOL ScrCmd_Unk00FB(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 var = ScriptGetVar(ctx);
    u32 sec = MapHeader_GetMapSec(ctx->fieldSystem->location->mapId);
    SaveData *saveData = ctx->fieldSystem->saveData;

    Contest_EndContest(*miscDataPtr, saveData, sec, ctx->fieldSystem->journalEntry);

    Contest_Free(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk00FC(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var1 = ScriptGetVar(ctx);
    u16 var2 = ScriptGetVar(ctx);

    Contest_BufferJudgeName(*miscDataPtr, var1, *msgFormat, var2);

    return FALSE;
}

BOOL ScrCmd_Unk00FD(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var1 = ScriptGetVar(ctx);
    u16 var2 = ScriptGetVar(ctx);

    Contest_BufferContestantTrainerName(*miscDataPtr, var1, *msgFormat, var2);

    return FALSE;
}

BOOL ScrCmd_Unk00FE(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var1 = ScriptGetVar(ctx);
    u16 var2 = ScriptGetVar(ctx);

    Contest_BufferMonNickname(*miscDataPtr, var1, *msgFormat, var2);

    return FALSE;
}

BOOL ScrCmd_Unk00FF(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 num = ScriptGetVar(ctx);
    u16 idx = ScriptGetVar(ctx);

    BufferIntegerAsString(*msgFormat, idx, num, 1, PRINTING_MODE_LEFT_ALIGN, TRUE);

    return FALSE;
}

BOOL ScrCmd_Unk0100(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    Contest_SetUpLinkContest(*miscDataPtr);

    SetupNativeScript(ctx, sub_020401F0);

    return TRUE;
}

static BOOL sub_020401F0(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    Contest_IsCommTaskDone(*miscDataPtr);
}

BOOL ScrCmd_Unk0101(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    FieldTask_InitRunContestTask(ctx->taskManager, *miscDataPtr);

    return TRUE;
}

BOOL ScrCmd_Unk0102(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var = ScriptGetVar(ctx);

    Contest_BufferContestRank(*miscDataPtr, *msgFormat, var);

    return FALSE;
}

BOOL ScrCmd_Unk0103(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var = ScriptGetVar(ctx);

    Contest_BufferContestType(*miscDataPtr, *msgFormat, var);

    return FALSE;
}

BOOL ScrCmd_Unk0104(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var = ScriptGetVar(ctx);

    Contest_BufferWinningContestantTrainerName(*miscDataPtr, *msgFormat, var);

    return FALSE;
}

BOOL ScrCmd_Unk0105(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);

    *var = Contest_True(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk0106(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var = ScriptGetVar(ctx);

    Contest_BufferWinningContestantMonName(*miscDataPtr, *msgFormat, var);

    return FALSE;
}

BOOL ScrCmd_Unk0107(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);

    *var = Contest_GetPlayerContestPlacement(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk0108(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);

    *var = Contest_GetWinningContestantEntryNum(*miscDataPtr);

    return FALSE;
}
BOOL ScrCmd_Unk0109(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);

    *var = Contest_GetPlayerContestantEntryNum(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk010A(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 var1 = ScriptGetVar(ctx);
    u16 *var2 = ScriptGetVarPointer(ctx);

    *var2 = Contest_GetContestantObjEventGFX(*miscDataPtr, var1);

    return FALSE;
}

BOOL ScrCmd_Unk010B(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 var1 = ScriptGetVar(ctx);
    u16 *var2 = ScriptGetVarPointer(ctx);

    *var2 = Contest_GetContestantMonContestFame(*miscDataPtr, var1);

    return FALSE;
}

BOOL ScrCmd_Unk010C(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);

    *var = Contest_GetContestMode(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk0110(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var1 = ScriptGetVarPointer(ctx);
    u16 *var2 = ScriptGetVarPointer(ctx);
    u16 *var3 = ScriptGetVarPointer(ctx);
    u16 *var4 = ScriptGetVarPointer(ctx);

    Contest_GetContestInfo(*miscDataPtr, var1, var2, var3, var4);

    return FALSE;
}

BOOL ScrCmd_Unk010D(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);

    *var = Contest_CheckPlayerMonHasRibbon(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk010E(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    MessageFormat **msgFormat = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MESSAGE_FORMAT);
    u16 var = ScriptGetVar(ctx);

    Contest_SetRibbonName(*miscDataPtr, *msgFormat, var, 11);

    return FALSE;
}

BOOL ScrCmd_Unk010F(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);

    *var = Contest_CalcFirstTimeVictoryAccessoryReward(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk0117(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    Contest_LockAutoScrollForLinkContests(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk0118(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    Contest_LockTextSpeed(*miscDataPtr);

    return FALSE;
}

BOOL ScrCmd_Unk0111(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 var = ScriptGetVar(ctx);

    Contest_StartCameraFlashTask(*miscDataPtr, var);

    return FALSE;
}

BOOL ScrCmd_Unk0112(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    SetupNativeScript(ctx, sub_02040618);

    return TRUE;
}

static BOOL sub_02040618(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);

    return Contest_CameraFlashTaskDone(*miscDataPtr) == TRUE;
}

BOOL ScrCmd_Unk0113(ScriptContext *ctx) {
    HBlankSystem_Stop(ctx->fieldSystem->unk_04->hBlankSystem);

    return FALSE;
}

BOOL ScrCmd_Unk0114(ScriptContext *ctx) {
    HBlankSystem_Start(ctx->fieldSystem->unk_04->hBlankSystem);

    return FALSE;
}

BOOL ScrCmd_Unk0115(ScriptContext *ctx) {
    void **miscDataPtr = FieldSysGetAttrAddr(ctx->fieldSystem, SCRIPTENV_MISC_DATA_PTR);
    u16 *var = ScriptGetVarPointer(ctx);
    u32 temp;
    u32 t1;
    u32 t2;
    u32 t3;
    u32 t4;

    sub_020825A0(*miscDataPtr, &temp, &t1, &t2, &t3, &t4);

    if (t1 == 1 || t2 == 1 || t3 == 1 || t4 == 1) {
        *var = 1;
    } else {
        *var = 0;
    }

    return FALSE;
}

BOOL ScrCmd_Unk0116(ScriptContext *ctx) {
    ov06_0224D3E8(ctx->taskManager);

    return TRUE;
}
