#include "global.h"
#include "bg_window.h"
#include "frontier_graphics.h"
#include "save_layout.h"

#include "unk_02096910.h"
#include "overlay_80_battle_factory.h"
#include "constants/heap.h"
#include "gf_gfx_planes.h"
#include "filesystem_files_def.h"
#include "overlay_80_0222FD08.h"
#include "pm_string.h"
#include "msgdata.h"
#include "overlay_55.h"
#include "frontier/frontier_script_context.h"
#include "overlay_12_field_battle_dto.h"
#include "save_frontier.h"
#include "overlay_45_unk_struct_ov66_02234798.h"
#include "overlay_80_battle_arcade.h"

struct BattleFactorySave;

struct BattleFrontier;

struct BgConfig;

struct FieldBattleDTO;

struct FrontierMenuManager;

struct FrontierParticleSystem;

struct FrontierScriptContext;

struct FrontierScriptManager;

struct G3DPipelineBuffers;

struct ManagedSprite;

struct ListMenu2D;

struct MsgData;

struct PaletteData;

struct Party;

struct SaveData;

struct SpriteManager;

struct SpriteSystem;

struct String;

struct MessageFormat;

struct SysTask;

struct SysTaskQueue;

struct UnkStruct_ov63_0222AE60_t;

struct UnkStruct_ov63_0222BB38_t;

struct UnkStruct_ov63_0222BCE8_t;

struct UnkStruct_ov63_0222BE18_t;

struct UnkStruct_ov63_0222BEC0_t;

struct UnkStruct_ov63_0222D1C0_t;

struct UnkStruct_ov42_022299C0;

struct UnkStruct_ov63_0222D848_t;

typedef struct BattleFrontier BattleFrontier;

typedef struct {
    u16 unk_00[8];
} UnkStruct_ov104_0222E8C8;

typedef u16 charcode_t;

typedef struct ListMenu2D ListMenu2D;

typedef struct BallSeal {
    u8 type;
    u8 x;
    u8 y;
} BallSeal;



Pokemon *Party_GetMonByIndex(const Party *party, int slot);


Pokemon *AllocMonZeroed(enum HeapID heapID);


BoxPokemon *Mon_GetBoxMon(Pokemon *mon);

void BufferBoxMonSpeciesName(MessageFormat *template, u32 idx, BoxPokemon *boxMon);

typedef struct FrontierScriptManager FrontierScriptManager;

typedef struct FrontierMenuManager FrontierMenuManager;

struct FrontierScriptManager {
    BattleFrontier *frontier;
    FrontierScriptContext *ctx[8];
    UnkStruct_ov104_0222E8C8 unk_24;
    enum HeapID heapID;
    u8 unk_38;
    u8 unk_39;
    MsgData *msgLoader;
    u8 *script;
    MessageFormat *strTemplate;
    String *string;
    String *fmtString;
    u8 printerID;
    s8 numSetContexts;
    u16 scene;
    u8 unused[5];
    u8 movementCount;
    u8 isMsgBoxOpen;
    int unused2;
    FrontierMenuManager *menuMan;
    Window msgWindow;
    ListMenu2D *menu;
    u16 *unused3;
    void *savingIcon;
    int unused4[10];
    Window *castleHostInfoWin;
    Window *castlePlayer2InfoWin;
    u16 unk_B0;
    u16 unk_B2;
    u16 unk_B4;
    u16 unk_B6;
    u16 *unk_B8;
};

enum BattleFactoryFunction {
    BF_FUNC_UNK_0 = 0,
    BF_FUNC_SET_IS_OPEN_LEVEL,
    BF_FUNC_SET_CHALLENGE_TYPE,
    BF_FUNC_GET_SELECTED_APP_SLOT,
    BF_FUNC_GET_CURRENT_STREAK,
    BF_FUNC_INCREMENT_CURRENT_STREAK,
    BF_FUNC_UNK_6,
    BF_FUNC_RESET_SYSTEM,
    BF_FUNC_UNK_8,
    BF_FUNC_HAS_SAVED,
    BF_FUNC_QUICKSAVE,
    BF_FUNC_UNK_11,
    BF_FUNC_UNK_12,
    BF_FUNC_UNK_13,
    BF_FUNC_INCREMENT_CURRENT_BATTLE,
    BF_FUNC_GET_MONS_SPECIES,
    BF_FUNC_GET_MONS_MOVE,
    BF_FUNC_GET_MONS_TYPE,
    BF_FUNC_GET_COMMON_TYPE,
    BF_FUNC_GET_CURRENT_ROUND,
    BF_FUNC_GET_OPPONENT_OBJECT_ID,
    BF_FUNC_SAVE_ON_LOSS,
    BF_FUNC_SAVE_ON_COMPLETING_ROUND,
    BF_FUNC_GET_CURRENT_BATTLE,
    BF_FUNC_UNK_24,
    BF_FUNC_UNK_25,
    BF_FUNC_UNK_26,
    BF_FUNC_INIT_COMM_MANAGER,
    BF_FUNC_IS_MULTIPLAYER_CHALLENGE,
    BF_FUNC_GET_CHALLENGE_TYPE,
    BF_FUNC_UPDATE_BACKGROUND,
    BF_FUNC_START_CORRIDOR_ANIMATION,
    BF_FUNC_STOP_CORRIDOR_ANIMATION,
    BF_FUNC_LOAD_TRAINERS,
    BF_FUNC_SET_RENTED_MONS_IN_STRING,
    BF_FUNC_GET_EARNED_BP,
    BF_FUNC_INCREMENT_TRADE_COUNT,
    BF_FUNC_GET_NEXT_BATTLE_TYPE,
    BF_FUNC_UPDATE_PARTNERS_PARTY,
    BF_FUNC_CREATE_OPPONENT_MONS,
    BF_FUNC_CREATE_INITAL_PARTY,
    BF_FUNC_CHECK_SEEN_HEAD_INTRO,
};

void Heap_Free(void *ptr);

void ov80_0222A140(const FrontierPokemon *frontierMon, Pokemon *mon, s32 setLevel);

void ov80_0222A474(FrontierOpponent *opponent, u16 trainerID, enum HeapID heapID, enum NarcId narcID);

extern void ov80_0222A52C(FrontierPokemon *mons, u16 narcIdx[], u8 ivList[], u32 personalities[], u32 resultPersonalities[], int numMons, enum HeapID heapID, enum NarcId narcID);

BOOL sub_0203095C(BattleFactorySave *save);

void ov80_0223049C(BattleFactory *factory, u8 saveType);


BOOL ov80_02230790(BattleFactory *factory);

u16 ov80_02230794(BattleFactory *factory, u8 trainerSlot);

void ov80_022307C8(BattleFactory *factory);

void ov80_022307D4(BattleFactory *factory);

void ov80_02230AE4(BattleFactory *factory);

u16 ov80_02230B4C(BattleFactory *factory);

u8 ov80_02236DD4(u8 challengeType);

u8 ov80_02236DF8(u8 challengeType, BOOL param1);

s32 ov80_02237120(BattleFactory *battleFactory);

void ov80_02237130(BattleFactory *battleFactory);

void ov80_022371B0(BattleFactory *battleFactory);

BOOL ov80_02237254(u8 challengeType);

u16 ov80_022372B4(BattleFactory *battleFactory);

typedef struct UnkStruct_ov63_0222BCE8_t UnkStruct_ov63_0222BCE8;

typedef struct UnkStruct_ov63_0222BE18_t UnkStruct_ov63_0222BE18;

typedef struct UnkStruct_ov63_0222AE60_t UnkStruct_ov63_0222AE60;

typedef struct UnkStruct_ov63_0222BB38_t UnkStruct_ov63_0222BB38;

typedef struct {
    const UnkStruct_ov63_0222BEC0 *unk_00;
    UnkStruct_ov63_0222BB38 *unk_04;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    u16 unk_10;
    u8 unk_12;
    u8 unk_13;
} UnkStruct_ov63_0222CE44;

typedef struct {
    UnkStruct_ov63_0222AE60 *unk_00;
    UnkStruct_ov63_0222CE44 *unk_04;
    u16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
} UnkStruct_ov63_0222CD2C;

typedef struct {
    s16 unk_00;
    s16 unk_02;
} UnkStruct_ov63_0222D160;

typedef struct UnkStruct_ov63_0222D1C0_t UnkStruct_ov63_0222D1C0;


typedef struct UnkStruct_ov63_0222D848_t UnkStruct_ov63_0222D848;

typedef struct FrontierParticleSystem FrontierParticleSystem;

typedef struct G3DPipelineBuffers G3DPipelineBuffers;

FrontierGraphics *FrontierSystem_GetFrontierMap(FrontierScriptManager *scriptMan);

u16 *FrontierScript_ReadVarPtr(FrontierScriptContext *ctx);

void *Frontier_GetData(BattleFrontier *frontier);

SysTask * SysTask_CreateOnMainQueue(SysTaskFunc func, void *data, u32 priority);

void SysTask_Destroy(SysTask *task);

void ov80_0222FC08(SysTask *task, void *data);

BOOL FrtCmd_103(FrontierScriptContext *ctx);

struct BattleArcade;
BOOL ov80_02230AF8(BattleFactory *factory, u16 command, u16 arg);
u16 FrontierScript_ReadVar(FrontierScriptContext *ctx);
void FrontierScriptContext_Pause(FrontierScriptContext *ctx, FrontierShouldResumeScriptFunc shouldResume);
u16 FrontierScriptContext_ReadHalfWord(FrontierScriptContext *ctx);
BOOL ov80_0222FCA0(FrontierScriptContext *ctx);
BOOL FrtCmd_104(FrontierScriptContext *ctx);
BOOL FrtCmd_105(FrontierScriptContext *ctx);
BOOL FrtCmd_106(FrontierScriptContext *ctx);

BOOL FrtCmd_103(FrontierScriptContext *ctx) {
    int i;
    u8 command = (*(ctx->scriptPtr++));
    u8 arg1 = (*(ctx->scriptPtr++));
    u8 arg2 = (*(ctx->scriptPtr++));
    u16 *returnVar = FrontierScript_ReadVarPtr(ctx);

    BattleFactory *battleFactory = Frontier_GetData(ctx->frontierSystem->frontier);
    FrontierGraphics *graphics = FrontierSystem_GetFrontierMap(ctx->frontierSystem);

    switch (command) {
    case BF_FUNC_UNK_0:
        battleFactory->unused2 = arg1;
        break;
    case BF_FUNC_SET_IS_OPEN_LEVEL:
        battleFactory->isOpenLevel = arg1;
        break;
    case BF_FUNC_SET_CHALLENGE_TYPE:
        battleFactory->challengeType = arg1;
        break;
    case BF_FUNC_GET_SELECTED_APP_SLOT:
        *returnVar = battleFactory->selectedAppSlots[arg1];
        break;
    case BF_FUNC_GET_CURRENT_STREAK:
        *returnVar = battleFactory->currentStreak;
        break;
    case BF_FUNC_INCREMENT_CURRENT_STREAK:
        if (battleFactory->currentStreak < 9999) {
            battleFactory->currentStreak++;
        }
        break;
    case BF_FUNC_RESET_SYSTEM:
        OS_ResetSystem(0);
        break;
    case BF_FUNC_HAS_SAVED:
        *returnVar = sub_0203095C(battleFactory->factorySave);
        break;
    case BF_FUNC_QUICKSAVE:
        ov80_0223049C(battleFactory, 2);
        break;
    case BF_FUNC_INCREMENT_CURRENT_BATTLE:
        *returnVar = ov80_02230784(battleFactory);
        break;
    case BF_FUNC_GET_MONS_SPECIES:
        *returnVar = battleFactory->opponentMons[arg1].species;
        break;
    case BF_FUNC_GET_MONS_MOVE:
        *returnVar = battleFactory->opponentMons[arg1].moves[arg2];
        break;
    case BF_FUNC_GET_MONS_TYPE: {
        Pokemon *mon = AllocMonZeroed(HEAP_ID_FIELD2);
        ov80_0222A140(&battleFactory->opponentMons[arg1], mon, ov80_02237120(battleFactory));
        *returnVar = GetMonData(mon, MON_DATA_TYPE_1, 0L);
        Heap_Free(mon);
    } break;
    case BF_FUNC_GET_COMMON_TYPE: {
        int typeCounts[NUMBER_OF_MON_TYPES];
        u8 partySize = ov80_02236DF8(battleFactory->challengeType, 1);

        for (i = 0; i < NUMBER_OF_MON_TYPES; i++) {
            typeCounts[i] = 0;
        }

        Pokemon *mon = AllocMonZeroed(HEAP_ID_FIELD2);

        for (i = 0; i < partySize; i++) {
            ov80_0222A140(&battleFactory->opponentMons[i], mon, ov80_02237120(battleFactory));

            u32 type1 = GetMonData(mon, MON_DATA_TYPE_1, 0L);
            u32 type2 = GetMonData(mon, MON_DATA_TYPE_2, 0L);

            if (type1 == type2) {
                type2 = 0xff;
            }

            typeCounts[type1]++;

            if (type2 != 0xff) {
                typeCounts[type2]++;
            }
        }

        Heap_Free(mon);

        u32 commonType = 0;

        for (i = 0; i < NUMBER_OF_MON_TYPES; i++) {
            if (typeCounts[commonType] < typeCounts[i]) {
                commonType = i;
            }
        }

        if (typeCounts[commonType] <= 1) {
            *returnVar = 0xff;
        } else {
            *returnVar = commonType;
        }
    } break;
    case BF_FUNC_GET_CURRENT_ROUND:
        *returnVar = ov80_022372B4(battleFactory);
        break;
    case BF_FUNC_GET_OPPONENT_OBJECT_ID:
        *returnVar = ov80_02230794(battleFactory, arg1);
        break;
    case BF_FUNC_SAVE_ON_LOSS:
        ov80_022307C8(battleFactory);
        break;
    case BF_FUNC_SAVE_ON_COMPLETING_ROUND:
        ov80_022307D4(battleFactory);
        break;
    case BF_FUNC_GET_CURRENT_BATTLE:
        *returnVar = ov80_02230790(battleFactory);
        break;
    case BF_FUNC_UNK_24:
        *returnVar = battleFactory->unk_57C;
        break;
    case BF_FUNC_UNK_26:
        *returnVar = battleFactory->unk_57D;
        break;
    case BF_FUNC_INIT_COMM_MANAGER:
        sub_02096910(battleFactory);
        break;
    case BF_FUNC_IS_MULTIPLAYER_CHALLENGE:
        *returnVar = ov80_02237254(battleFactory->challengeType);
        break;
    case BF_FUNC_GET_CHALLENGE_TYPE:
        *returnVar = battleFactory->challengeType;
        break;
    case BF_FUNC_UPDATE_BACKGROUND:
        BgTilemapRectChangePalette(graphics->bgConfig, GF_BG_LYR_MAIN_3, 3, 10, 26, 11, arg1);
        ScheduleBgTilemapBufferTransfer(graphics->bgConfig, GF_BG_LYR_MAIN_3);
        break;
    case BF_FUNC_START_CORRIDOR_ANIMATION:
        battleFactory->corridorAnimation = SysTask_CreateOnMainQueue(ov80_0222FC08, FrontierSystem_GetFrontierMap(ctx->frontierSystem), 5);
        break;
    case BF_FUNC_STOP_CORRIDOR_ANIMATION:
        if (battleFactory->corridorAnimation != 0L) {
            SysTask_Destroy(battleFactory->corridorAnimation);
            battleFactory->corridorAnimation = 0L;
        }
        break;
    case BF_FUNC_LOAD_TRAINERS:
        ov80_0222A474(&battleFactory->opponents[0], battleFactory->trainerIDs[battleFactory->currentBattle], HEAP_ID_FIELD2, (enum NarcId)204);
        ov80_0222A474(&battleFactory->opponents[1], battleFactory->trainerIDs[battleFactory->currentBattle + 7], HEAP_ID_FIELD2, (enum NarcId)204);
        break;
    case BF_FUNC_SET_RENTED_MONS_IN_STRING: {
        u8 partySize = ov80_02236DD4(battleFactory->challengeType);

        for (i = 0; i < partySize; i++) {
            Pokemon *mon = Party_GetMonByIndex(battleFactory->playersParty, i);
            BufferBoxMonSpeciesName(ctx->frontierSystem->strTemplate, i, Mon_GetBoxMon(mon));
        }
    } break;
    case BF_FUNC_GET_EARNED_BP:
        *returnVar = ov80_02230B4C(battleFactory);
        break;
    case BF_FUNC_INCREMENT_TRADE_COUNT:
        ov80_02230AE4(battleFactory);
        break;
    case BF_FUNC_GET_NEXT_BATTLE_TYPE:
        *returnVar = 0;

        if (battleFactory->challengeType == 0) {
            if (battleFactory->currentStreak + 1 == 21) {
                *returnVar = 1;
            } else if (battleFactory->currentStreak + 1 == 49) {
                *returnVar = 2;
            }
        }
        break;
    case BF_FUNC_UPDATE_PARTNERS_PARTY:
        ov80_022371B0(battleFactory);
        break;
    case BF_FUNC_CREATE_OPPONENT_MONS:
        ov80_0222A52C(battleFactory->opponentMons, battleFactory->opponentMonSetIDs, battleFactory->opponentMonIVs, battleFactory->opponentMonPersonalities, 0L, (((3) >= (2 * 2)) ? (3) : (2 * 2)), HEAP_ID_FIELD2, (enum NarcId)205);
        break;
    case BF_FUNC_CREATE_INITAL_PARTY:
        ov80_02237130(battleFactory);
        break;
    case BF_FUNC_CHECK_SEEN_HEAD_INTRO:
        *returnVar = battleFactory->seenFactoryHeadIntro;
        battleFactory->seenFactoryHeadIntro = 1;
        break;
    }

    return 0;
}

void ov80_0222FC08(SysTask *task, void *data) {
    FrontierGraphics *graphics = data;

    int offset = Bg_GetYpos(graphics->bgConfig, GF_BG_LYR_MAIN_2);

    if (offset >= 255) {
        ScheduleSetBgPosText(graphics->bgConfig, GF_BG_LYR_MAIN_2, BG_POS_OP_SET_Y, 0);
    } else {
        ScheduleSetBgPosText(graphics->bgConfig, GF_BG_LYR_MAIN_2, BG_POS_OP_ADD_Y, 1);
    }
}

BOOL FrtCmd_104(FrontierScriptContext *ctx) {
    u16 *destVar = FrontierScript_ReadVarPtr(ctx);

    BattleFactory *battleFactory = Frontier_GetData(ctx->frontierSystem->frontier);
    *destVar = battleFactory->wonBattle;

    return 0;
}

BOOL FrtCmd_105(FrontierScriptContext *ctx) {
    u16 command = FrontierScript_ReadVar(ctx);
    u16 arg = FrontierScript_ReadVar(ctx);
    u16 *success = FrontierScript_ReadVarPtr(ctx);

    BattleFactory *factory = Frontier_GetData(ctx->frontierSystem->frontier);
    *success = ov80_02230AF8(factory, command, arg);

    return 1;
}

BOOL FrtCmd_106(FrontierScriptContext *ctx) {
    ctx->data[0] = FrontierScriptContext_ReadHalfWord(ctx);
    FrontierScriptContext_Pause(ctx, ov80_0222FCA0);

    return 1;
}
