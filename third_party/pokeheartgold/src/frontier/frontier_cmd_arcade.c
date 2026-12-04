#include "frontier/frontier_cmd_arcade.h"

#include "global.h"

#include "frontier/frontier_script_manager.h"

#include "battle/battle_setup.h"
#include "frontier/frontier.h"
#include "frontier/frontier_script_context.h"
#include "frontier/overlay_80_02229EE0.h"
#include "frontier/overlay_80_022340E8.h"
#include "overlay_80_battle_arcade.h"
#include "frontier/overlay_80_02238034.h"
#include "frontier/overlay_80_02239960.h"
#include "library/spl_emitter.h"

#include "launch_application.h"
#include "overlay_42.h"
#include "unk_02014DA0.h"
#include "unk_02034354.h"
#include "unk_02096910.h"

static void GameBoardArgs_Set(GAME_BOARD_ARGS *args, BattleArcade *data);
static void ov80_02233A1C(void *data);
static void ov80_02233F1C(FrontierScriptContext *ctx, BattleArcade *arcadeCtx, u32 a2);
static void ov80_02233F40(SPLEmitter *emitter);
static BOOL ov80_02234028(FrontierScriptContext *ctx);

BOOL FrtCmd_ArcadeAlloc(FrontierScriptContext *ctx) {
    u32 spC = FrontierScript_ReadVar(ctx);
    u32 r4 = FrontierScript_ReadVar(ctx);
    u32 sp10 = FrontierScript_ReadVar(ctx);
    u32 r6 = FrontierScript_ReadVar(ctx);
    u32 r7 = FrontierScript_ReadVar(ctx);
    u16 *sp14 = FrontierScript_ReadVarPtr(ctx);

    FieldFrontierDTO *args = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    Frontier_SetData(ctx->frontierSystem->frontier, BattleArcadeData_Alloc(args->saveData, spC, r4, sp10, r6, r7, sp14));

    return FALSE;
}

BOOL FrtCmd_ArcadeInit(FrontierScriptContext *ctx) {
    u32 arg1 = FrontierScript_ReadVar(ctx);
    void *arg0 = Frontier_GetData(ctx->frontierSystem->frontier);
    BattleArcadeData_Init(arg0, arg1);
    return FALSE;
}

BOOL FrtCmd_ArcadeFree(FrontierScriptContext *ctx) {
    BattleArcadeData_Free(Frontier_GetData(ctx->frontierSystem->frontier));
    return FALSE;
}

extern OverlayManagerTemplate gOverlayTemplate_BattleArcadeGameBoard;

BOOL FrtCmd_LaunchGameBoard(FrontierScriptContext *ctx) {
    FieldFrontierDTO *args = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    BattleArcade *data = Frontier_GetData(ctx->frontierSystem->frontier);
    GAME_BOARD_ARGS *boardArgs = Heap_Alloc(HEAP_ID_FIELD2, sizeof(GAME_BOARD_ARGS));
    MI_CpuFill8(boardArgs, 0, sizeof(GAME_BOARD_ARGS));
    boardArgs->saveData = args->saveData;
    GameBoardArgs_Set(boardArgs, data);
    Frontier_LaunchApplication(ctx->frontierSystem->frontier, &gOverlayTemplate_BattleArcadeGameBoard, boardArgs, 0, ov80_02233A1C);

    return TRUE;
}

BOOL FrtCmd_187(FrontierScriptContext *ctx) {
    u8 monCnt;
    Pokemon *mon;
    int i, index1, index2, partyCnt, data;

    BattleArcade *arcadeData = Frontier_GetData(ctx->frontierSystem->frontier);
    BattleSetup *setup = arcadeData->battleSetup;

    arcadeData->performance = BattleArcade_GetWonBattlePoints(arcadeData, setup->party[0], arcadeData->battleSetup->party[2], setup->unk1B4);

    arcadeData->wonBattle = IsBattleResultWin(setup->winFlag);

    if (arcadeData->activeEffect == 0x1b) {
        index1 = 1;
        index2 = 3;
    } else {
        index1 = 0;
        index2 = 2;
    }

    ov80_02235364(setup->party[index1], arcadeData->playersParty, 0, 0);
    ov80_02235364(setup->party[index1], arcadeData->playersParty, 1, 1);

    if (ov80_02237D8C(arcadeData->challengeType) == 0) {
        ov80_02235364(setup->party[index1], arcadeData->playersParty, 2, 2);
    } else {
        ov80_02235364(setup->party[index2], arcadeData->playersParty, 0, 2);
        ov80_02235364(setup->party[index2], arcadeData->playersParty, 1, 3);
    }

    if (arcadeData->activeEffect == 0x11) {
        monCnt = BattleArcade_GetMonCount(arcadeData->challengeType, 1);
        for (i = 0; i < monCnt; i++) {
            mon = Party_GetMonByIndex(arcadeData->playersParty, i);
            u32 level = GetMonData(mon, MON_DATA_LEVEL, 0);
            u32 species = GetMonData(mon, MON_DATA_SPECIES, 0);
            u32 exp = GetMonExpBySpeciesAndLevel(species, level - 3);
            SetMonData(mon, MON_DATA_EXPERIENCE, &exp);
            CalcMonLevelAndStats(mon);
        }
    }

    partyCnt = Party_GetCount(arcadeData->playersParty);
    for (i = 0; i < partyCnt; i++) {
        mon = Party_GetMonByIndex(arcadeData->playersParty, i);
        data = arcadeData->monHP[i];
        SetMonData(mon, MON_DATA_MAX_HP, &data);
        SetMonData(mon, MON_DATA_HP, &data);
        data = arcadeData->monAtk[i];
        SetMonData(mon, MON_DATA_ATK, &data);
        data = arcadeData->monDef[i];
        SetMonData(mon, MON_DATA_DEF, &data);
        data = arcadeData->monSpeed[i];
        SetMonData(mon, MON_DATA_SPEED, &data);
        data = arcadeData->monSpAtk[i];
        SetMonData(mon, MON_DATA_SP_ATK, &data);
        data = arcadeData->monSpDef[i];
        SetMonData(mon, MON_DATA_SP_DEF, &data);
    }

    BattleSetup_Delete(setup);

    return FALSE;
}

BOOL FrtCmd_ArcadeStartBattle(FrontierScriptContext *ctx) {
    FieldFrontierDTO *args = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    BattleArcade *arcadeData = Frontier_GetData(ctx->frontierSystem->frontier);
    BattleSetup *setup = BattleArcade_NewBattleSetup(arcadeData, args);

    arcadeData->battleSetup = setup;

    Frontier_LaunchApplication(ctx->frontierSystem->frontier, &gOverlayTemplate_Battle, setup, 0, NULL);

    return TRUE;
}

static void GameBoardArgs_Set(GAME_BOARD_ARGS *args, BattleArcade *data) {
    args->type = data->challengeType;
    args->unk1E = ov80_02238498(data);

    args->unk14 = &data->randomIndex;
    args->unk10 = &data->activeEffect;
    args->bpGain = data->performance;

    args->winStreak = data->currentStreak;
    args->multiWinStreak = data->unk_A78;

    args->cursorSpeed = &data->rouletteSpeed;
    args->playerParty = data->playersParty;
    args->opponentParty = data->opponentsParty;
    args->work = data;

    data->weather = 0;
    args->weather = &data->weather;
    args->randomFlag = data->cursorRandomized;
    data->cursorRandomized = 0;
    data->immuneToEffect = 0;

    int partyCnt = Party_GetCount(data->playersParty);

    for (int i = 0; i < partyCnt; i++) {
        Pokemon *mon = Party_GetMonByIndex(data->playersParty, i);
        data->monHP[i] = GetMonData(mon, MON_DATA_MAX_HP, NULL);
        data->monAtk[i] = GetMonData(mon, MON_DATA_ATK, NULL);
        data->monDef[i] = GetMonData(mon, MON_DATA_DEF, NULL);
        data->monSpeed[i] = GetMonData(mon, MON_DATA_SPEED, NULL);
        data->monSpAtk[i] = GetMonData(mon, MON_DATA_SP_ATK, NULL);
        data->monSpDef[i] = GetMonData(mon, MON_DATA_SP_DEF, NULL);
    }
}

static void ov80_02233A1C(void *data) {
    GAME_BOARD_ARGS *args = data;
    ov80_02234550(args->work, args);
    Heap_Free(args);
}

BOOL FrtCmd_ArcadeSetPartyBeforeBattle(FrontierScriptContext *ctx) {
    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);
    BattleArcade_SetPartyBeforeBattle(arcadeCtx);
    return FALSE;
}

BOOL FrtCmd_ArcadeSetPartyAfterBattle(FrontierScriptContext *ctx) {
    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);
    BattleArcade_SetPartyAfterBattle(arcadeCtx);
    return FALSE;
}

BOOL FrtCmd_ArcadeAction(FrontierScriptContext *ctx) {
    Pokemon *mon;
    Party *party;
    int i;
    PlayerProfile *profile;

    u32 action = FrontierScript_ReadShort(ctx);
    u8 var0 = FrontierScript_ReadVar(ctx);
    u8 var1 = FrontierScript_ReadVar(ctx);
    u16 *out = FrontierScript_ReadVarPtr(ctx);
    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);
    FieldFrontierDTO *args = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    FrontierGraphics *frontierMap = FrontierSystem_GetFrontierMap(ctx->frontierSystem);

    switch (action) {
    case 2:
        arcadeCtx->challengeType = var0;
        break;
    case 3:
        *out = arcadeCtx->appCursorPos[var0];
        break;
    case 4:
        *out = arcadeCtx->currentStreak;
        break;
    case 5:
        if (arcadeCtx->currentStreak < 9999) {
            arcadeCtx->currentStreak++;
        }
        break;
    case 7:
        OS_ResetSystem(0);
        break;
    case 9:
        *out = sub_02030E98(arcadeCtx->arcadeSave);
        break;
    case 10:
        ov80_02234588(arcadeCtx, 2);
        break;
    case 12:
        *out = ov80_02238430(arcadeCtx, arcadeCtx->activeEffect);
        break;
    case 14:
        *out = ov80_02234764(arcadeCtx);
        break;
    case 15:
        if (var0 == 0) {
            mon = Party_GetMonByIndex(arcadeCtx->playersParty, 0);
        } else {
            mon = Party_GetMonByIndex(arcadeCtx->opponentsParty, 0);
        }
        *out = GetMonData(mon, MON_DATA_HELD_ITEM, NULL);
        break;
    case 16:
        *out = arcadeCtx->activeEffect;
        break;
    case 18:
        party = SaveArray_Party_Get(args->saveData);
        for (i = 0; i < 3; i++) {
            mon = Party_GetMonByIndex(party, arcadeCtx->partySlots[i]);
            SetMonData(mon, MON_DATA_HELD_ITEM, &arcadeCtx->savedHeldItems[i]);
        }
        break;
    case 19:
        *out = ov80_02238498(arcadeCtx);
        break;
    case 20:
        *out = ov80_02234774(arcadeCtx, var0);
        break;
    case 21:
        ov80_022347B8(arcadeCtx);
        break;
    case 22:
        ov80_022347C4(arcadeCtx);
        break;
    case 23:
        *out = ov80_02234770(arcadeCtx);
        break;
    case 24:
        *out = arcadeCtx->unk_A74;
        break;
    case 25:
        if (arcadeCtx->activeEffect == 0x1b) {
            VecFx32 playerMatrix;
            VecFx32 opponentMatrix;
            u8 playerMonCnt = BattleArcade_GetMonCount(arcadeCtx->challengeType, 1);
            u8 opponentMonCnt = BattleArcade_GetOpponentMonCount(arcadeCtx->challengeType, 1);

            for (i = 0; i < playerMonCnt; i++) {
                Sprite *playerSprite = arcadeCtx->playerMonSprites[i]->sprite;
                playerMatrix = *(Sprite_GetMatrixPtr(playerSprite));

                Sprite *opponentSprite = arcadeCtx->opponentMonSprites[i]->sprite;
                opponentMatrix = *(Sprite_GetMatrixPtr(opponentSprite));

                Sprite_SetMatrix(playerSprite, &opponentMatrix);
                Sprite_SetMatrix(opponentSprite, &playerMatrix);

                playerSprite = arcadeCtx->playerItemSprites[i]->sprite;
                playerMatrix = *(Sprite_GetMatrixPtr(playerSprite));

                opponentSprite = arcadeCtx->opponentItemSprites[i]->sprite;
                opponentMatrix = *(Sprite_GetMatrixPtr(opponentSprite));

                Sprite_SetMatrix(playerSprite, &opponentMatrix);
                Sprite_SetMatrix(opponentSprite, &playerMatrix);
            }
        }
        break;
    case 6:
        sub_02096910(arcadeCtx);
        break;
    case 28:
        *out = BattleArcade_MultiplayerCheck(arcadeCtx->challengeType);
        break;
    case 17:
        *out = arcadeCtx->challengeType;
        break;
    case 29:
        ov80_0222F210(frontierMap);
        break;
    case 30:
        ov80_0222F278(frontierMap);
        break;
    case 31:
        ov80_02234A74(arcadeCtx, frontierMap, var0);

        u8 playerMonCnt = BattleArcade_GetMonCount(arcadeCtx->challengeType, 1);
        u8 opponentMonCnt = BattleArcade_GetOpponentMonCount(arcadeCtx->challengeType, 1);

        if (var0 == 0) {
            for (i = 0; i < playerMonCnt; i++) {
                Sprite_SetPriority(arcadeCtx->playerMonSprites[i]->sprite, 2);
            }
        } else {
            for (i = 0; i < opponentMonCnt; i++) {
                Sprite_SetPriority(arcadeCtx->opponentMonSprites[i]->sprite, 2);
            }
        }
        break;
    case 32:
        ov80_02234B24(arcadeCtx, frontierMap, var0);
        break;
    case 33:
        ov80_0222F33C(frontierMap);
        break;
    case 34:
        ov80_0222F3CC(frontierMap);
        break;
    case 35:
        ov80_02234BEC(arcadeCtx, frontierMap, var0);
        break;
    case 36:
        ov80_02234CB0(arcadeCtx, frontierMap, var0);
        break;
    case 11:
        ov80_02234968(arcadeCtx, frontierMap);
        break;
    case 37:
        if (BattleArcade_MultiplayerCheck(arcadeCtx->challengeType) == TRUE) {
            ov80_02234A38(arcadeCtx, frontierMap);
        }
        break;
    case 38:
        if (ov80_022384BC(arcadeCtx->activeEffect) == 0) {
            BufferFrontierOpponentName(ctx->frontierSystem->strTemplate, var0, arcadeCtx->trainerIDs[ov80_022347A8(arcadeCtx, var1)]);
        } else {
            if (BattleArcade_MultiplayerCheck(arcadeCtx->challengeType) == FALSE) {
                profile = Save_PlayerData_GetProfile(args->saveData);
            } else {
                profile = sub_02034818(var1);
            }
            BufferPlayersName(ctx->frontierSystem->strTemplate, var0, profile);
        }
        break;
    case 39:
        arcadeCtx->unk_A7A = var1;
        ov80_02233F1C(ctx, arcadeCtx, var0);
        break;
    case 40:
        ov80_0222A474(&arcadeCtx->opponents[0], arcadeCtx->trainerIDs[arcadeCtx->currentBattle], 0xb, 0xcc);
        ov80_0222A474(&arcadeCtx->opponents[1], arcadeCtx->trainerIDs[arcadeCtx->currentBattle + 7], 0xb, 0xcc);
        break;
    case 41:
        ov80_02234B7C(arcadeCtx, frontierMap, var0, var1);
        break;
    case 42:
        ov80_02234BB4(arcadeCtx, frontierMap, var0, var1);
        break;
    case 43:
        ov80_02234DC4(var0, var1);
        break;
    case 44:
        if (var0 == 0) {
            PaletteData_BlendPalette(frontierMap->plttData, PLTTBUF_MAIN_OBJ, 0, 0x100, var0, RGB_BLACK);
        } else {
            UnkStruct_02239938 *unkStruct = ov80_02239938(ctx->frontierSystem->frontier, var1);
            u32 palNo = ov42_02229248(unkStruct->unk4);
            PaletteData_BlendPalette(frontierMap->plttData, PLTTBUF_MAIN_OBJ, palNo * 0x10, 0x10, var0, RGB_BLACK);
        }
        break;
    case 45:
        *out = ov80_02235324(arcadeCtx);
        break;
    case 46:
        GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG2, GF_PLANE_TOGGLE_OFF);
        break;
    case 47:
        *out = arcadeCtx->immuneToEffect;
        break;
    case 48:
        *out = 0;

        if (arcadeCtx->challengeType == 0) {
            if (arcadeCtx->currentStreak + 1 == 21) {
                *out = 1;
            } else if (arcadeCtx->currentStreak + 1 == 49) {
                *out = 2;
            }
        }
        break;
    case 49:
        ov80_0222A52C(arcadeCtx->opponentMons, arcadeCtx->monSetIDs, arcadeCtx->opponentMonIVs, arcadeCtx->opponentMonPersonalities, NULL, 4, 0xb, 0xcd);
        break;
    case 50:
        ov80_022383C0(arcadeCtx);
        break;
    case 51:
        *out = arcadeCtx->seenArcadeStarIntro;
        arcadeCtx->seenArcadeStarIntro = 1;
        break;
    case 52:
        arcadeCtx->msgsReceived = 0;
        break;
    }

    return FALSE;
}

static void ov80_02233F1C(FrontierScriptContext *ctx, BattleArcade *arcadeCtx, u32 a2) {
    FrontierGraphics *map = FrontierSystem_GetFrontierMap(ctx->frontierSystem);
    sub_02015494(ov80_02239A60(map->particleSys, 0), a2, ov80_02233F40, arcadeCtx);
}

extern const VecFx32 ov80_0223BE6C; //{-1, 0, 0}
static void ov80_02233F40(SPLEmitter *emitter) {
    VecFx16 axis;
    BattleArcade *ctx = sub_02015504();
    const VecFx32 pos = ov80_0223BE6C;

    if (ctx->unk_A7A == 1) {
        sub_02015538(emitter, &axis);
        axis.x *= -1;
        SPL_SetEmitterAxis(emitter, &axis);
        SPL_SetEmitterPosition(emitter, &pos);
    }
}

BOOL FrtCmd_ArcadeGetBattleResult(FrontierScriptContext *ctx) {
    u16 *var = FrontierScript_ReadVarPtr(ctx);

    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);
    *var = arcadeCtx->wonBattle;

    return FALSE;
}

BOOL FrtCmd_ArcadeSendBuffer(FrontierScriptContext *ctx) {
    u32 unk0 = FrontierScript_ReadVar(ctx);
    u32 unk1 = FrontierScript_ReadVar(ctx);
    u16 *ret = FrontierScript_ReadVarPtr(ctx);

    BattleArcade *arcadeContxt = Frontier_GetData(ctx->frontierSystem->frontier);
    *ret = ov80_02234E50(arcadeContxt, unk0, unk1);

    return TRUE;
}

BOOL FrtCmd_ArcadeReceiveBuffer(FrontierScriptContext *ctx) {
    ctx->data[0] = FrontierScriptContext_ReadHalfWord(ctx);
    FrontierScriptContext_Pause(ctx, ov80_02234028);
    return TRUE;
}

static BOOL ov80_02234028(FrontierScriptContext *ctx) {
    ov80_0222BE9C(ctx, ctx->data[0]);
    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);

    if (arcadeCtx->msgsReceived >= 2) {
        arcadeCtx->msgsReceived = 0;
        return TRUE;
    }

    return FALSE;
}

BOOL FrtCmd_ArcadePrintMsg(FrontierScriptContext *ctx) {
    FieldFrontierDTO *args = Frontier_GetLaunchArgs(ctx->frontierSystem->frontier);
    u8 index = FrontierScript_ReadShort(ctx);
    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);

    if (arcadeCtx == NULL) {
        return FALSE;
    }

    u16 *msg = arcadeCtx->opponents[index].trainer.introMsg;
    ov80_0222F44C(ctx, msg);

    return TRUE;
}

BOOL FrtCmd_ArcadeSetEvent(FrontierScriptContext *ctx) {
    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_02234E98(arcadeCtx, arcadeCtx->activeEffect);
    return TRUE;
}

BOOL FrtCmd_198(FrontierScriptContext *ctx) {
    FrontierGraphics *map = FrontierSystem_GetFrontierMap(ctx->frontierSystem);
    u32 var0 = FrontierScript_ReadVar(ctx);
    u32 var1 = FrontierScript_ReadVar(ctx);
    u32 var2 = FrontierScript_ReadVar(ctx);
    BattleArcade *arcadeCtx = Frontier_GetData(ctx->frontierSystem->frontier);
    ov80_02234D04(arcadeCtx, map, var0, var1, var2);
    return FALSE;
}
