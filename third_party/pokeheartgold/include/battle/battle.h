#ifndef POKEHEARTGOLD_BATTLE_H
#define POKEHEARTGOLD_BATTLE_H

#include "constants/battle.h"
#include "constants/moves.h"

#include "bag.h"
#include "bag_cursor.h"
#include "battle/battler_sprite_context.h"
#include "bg_window.h"
#include "filesystem.h"
#include "font.h"
#include "game_stats.h"
#include "item.h"
#include "move.h"
#include "msgdata.h"
#include "obj_char_transfer.h"
#include "options.h"
#include "palette.h"
#include "player_data.h"
#include "pokedex.h"
#include "pokemon_storage_system.h"
#include "pokepic.h"
#include "sav_chatot.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task_api.h"
#include "trainer_data.h"
#include "unk_0200CE7C.h"
#include "unk_02013534.h"

typedef struct BattleMessage {
    u8 unk0;
    u8 tag;
    u16 id;
    int param[6];
    int numDigits;
    int battlerId;
} BattleMessage;

typedef struct BattleMessageData {
    u32 id;
    int tag;
    int params[6];
} BattleMessageData;

typedef struct BattleMessageInfo {
    u8 recipient;
    u8 battler;
    u16 size;
} BattleMessageInfo;

typedef struct GetterWork GetterWork;

typedef struct FieldConditionData {
    u32 weatherTurns;
    u8 futureSightTurns[4];
    u8 wishTurns[4];
    u16 futureSightMoveNo[4];
    int battlerIdFutureSight[4];
    int futureSightDamage[4];
    u8 wishTarget[4];
} FieldConditionData;

typedef struct SideConditionData {
    u32 reflectBattler : 2;
    u32 reflectTurns : 3;
    u32 lightScreenBattler : 2;
    u32 lightScreenTurns : 3;
    u32 mistBattler : 2;
    u32 mistTurns : 3;
    u32 safeguardBattler : 2;
    u32 safeguardTurns : 3;
    u32 followMeFlag : 1;
    u32 battlerIdFollowMe : 2;
    u32 battlerBitKnockedOffItem : 6;
    u32 unk0_1D : 3;
    u32 spikesLayers : 2;
    u32 toxicSpikesLayers : 2;
    u32 unk4_4 : 28;
} SideConditionData;

typedef struct TurnData {
    u32 struggleFlag : 1;
    u32 unk0_1 : 1;
    u32 protectFlag : 1;
    u32 helpingHandFlag : 1;
    u32 magicCoatFlag : 1;
    u32 snatchFlag : 1;
    u32 roostFlag : 1;
    u32 runFlag : 2; // 1 - Fled using item, 2 - Fled using ability
    u32 endureFlag : 1;
    u32 unk0_A : 22;
    int physicalDamage[4];
    int battlerIdPhysicalDamage;
    int battlerBitPhysicalDamage;
    int specialDamage[4];
    int battlerIdSpecialDamage;
    int battlerBitSpecialDamage;
    int unk34;
    int unk38;
    int unk3C;
} TurnData;

typedef struct SelfTurnData {
    u32 ignorePressure : 1;
    u32 lightningRodFlag : 1;
    u32 stormDrainFlag : 1;
    u32 moldBreakerFlag : 1;
    u32 trickRoomFlag : 1;
    u32 endureItemFlag : 1;
    u32 rolloutCount : 3;
    u32 unk0_9 : 23;
    int physicalDamage;
    int battlerIdPhysicalAttacker;
    int specialDamage;
    int battlerIdSpecialAttacker;
    int unk14;
    int shellBellDamage;
} SelfTurnData;

typedef struct TrainerAIData {
    u8 evalStep;
    u8 moveSlot;
    u16 move;
    s8 moveScore[4]; // higher points = more priority for selection
    int calcTemp;
    u32 thinkingMask;
    u8 stateFlags;
    u8 thinkingBitShift;
    u8 padding0012;
    u8 padding0013;
    u32 padding0014; // unused (the m2c BattleContext copies: padding0014); was u8 *, whose 8 host bytes put every later field 8 bytes from those copies
    u8 moveDamageRolls[4];
    u16 battlerMoves[BATTLER_MAX][MOVES_MAX];
    u8 battlerAbilities[BATTLER_MAX];
    u16 battlerHeldItems[BATTLER_MAX];
    u16 trainerItems[2][4];
    u32 scriptStackPointer[8];
    u8 scriptStackSize;
    u8 trainerItemCounts[2];
    u8 attacker;
    u8 defender;
    u8 usedItemType[2];
    u8 usedItemCondition[2];
    u16 usedItem[2];
    u8 selectedTarget[4];
    MoveTbl moveTable[NUM_MOVES + 1];
    ItemData *itemTable;
    u16 padding1DD0[4];
    u16 padding1DD8[4];
} TrainerAIData;

typedef struct MoveFailFlags {
    u32 paralysis : 1;
    u32 noEffect : 1;
    u32 imprison : 1;
    u32 infatuation : 1;
    u32 disabled : 1;
    u32 unk0_5 : 1;
    u32 flinch : 1;
    u32 confusion : 1;
    u32 gravity : 1;
    u32 healBlock : 1;
    u32 unused : 21;
} MoveFailFlags;

typedef struct UnkBattlemonSub {
    u32 disabledTurns : 3;
    u32 encoredTurns : 3;
    u32 isCharged : 2;
    u32 tauntTurns : 3;
    u32 protectSuccessTurns : 2;
    u32 perishSongTurns : 2;
    u32 rolloutCount : 3;
    u32 furyCutterCount : 3;
    u32 stockpileCount : 3;
    u32 stockpileDefCount : 3;
    u32 stockpileSpDefCount : 3;
    u32 truantFlag : 1;
    u32 flashFire : 1;
    u32 battlerIdLockOn : 2;
    u32 mimicedMoveIndex : 4;
    u32 battlerIdBinding : 2;
    u32 battlerIdMeanLook : 2;
    u32 lastResortCount : 3;
    u32 magnetRiseTurns : 3;
    u32 healBlockTurns : 3;
    u32 embargoFlag : 3;
    u32 knockOffFlag : 1;   // unclear whether true mean knocked off or not knocked
                            // off based on current information on its usage
    u32 metronomeTurns : 4; // refers to the item, not the move
    u32 micleBerryFlag : 1;
    u32 custapBerryFlag : 1;
    u32 quickClawFlag : 1;
    u32 meFirstFlag : 1;
    u32 unk4_2F : 1; // unused
    int rechargeCount;
    int fakeOutCount;
    int slowStartTurns;
    int meFirstCount;
    int substituteHp;
    u32 transformPersonality;
    u16 disabledMove;
    u16 bindingMove;
    u16 encoredMove;
    u16 encoredMoveIndex;
    u16 lastResortMoves[4];
    u16 moveNoChoice;
    u16 transformGender;
    int unk30;
} UnkBattlemonSub;

typedef struct BattleMon {
    u16 species;
    u16 atk;
    u16 def;
    u16 speed;
    u16 spAtk;
    u16 spDef;
    u16 moves[MAX_MON_MOVES];
    u32 hpIV : 5;
    u32 atkIV : 5;
    u32 defIV : 5;
    u32 speedIV : 5;
    u32 spAtkIV : 5;
    u32 spDefIV : 5;
    u32 isEgg : 1;
    u32 hasNickname : 1;
    s8 statChanges[NUM_BATTLE_STATS];
    int weight;
    u8 type1;
    u8 type2;
    u8 form : 5;
    u8 shiny : 1;
    u8 unk26_6 : 2;
    u8 ability;
    u32 sendOutFlag : 1;
    u32 intimidateFlag : 1;
    u32 traceFlag : 1;
    u32 downloadFlag : 1;
    u32 anticipationFlag : 1;
    u32 forewarnFlag : 1;
    u32 slowStartFlag : 1;
    u32 slowStartEnded : 1;
    u32 friskFlag : 1;
    u32 moldBreakerFlag : 1;
    u32 pressureFlag : 1;
    u32 unk28_B : 21;
    u8 movePPCur[MAX_MON_MOVES];
    u8 movePP[MAX_MON_MOVES];
    u8 level;
    u8 friendship;
    u16 nickname[POKEMON_NAME_LENGTH + 1];
    s32 hp;
    u32 maxHp;
    u16 otName[PLAYER_NAME_LENGTH + 1];
    u32 exp;
    u32 personality;
    u32 status;
    u32 status2;
    u32 otid;
    u16 item;
    u16 unk76;
    u8 hitCount;
    u8 msgFlag;
    u8 gender : 4;
    u8 otGender : 4;
    u8 ball;
    u32 moveEffectFlags;
    u32 moveEffectFlagsTemp;
    UnkBattlemonSub unk88;
} BattleMon;

typedef struct PokemonStats {
    u32 stats[6];
} PokemonStats;

typedef struct PlayerActions {
    ControllerCommand command;
    u32 unk4;
    u32 unk8;
    u32 inputSelection;
} PlayerActions;

typedef struct BattleContext {
    u8 unk_0[4];
    u8 unk_4[4];
    ControllerCommand command;
    ControllerCommand commandNext;
    int stateFieldConditionUpdate;
    int fieldConditionUpdateData;
    int stateUpdateMonCondition;
    int updateMonConditionData;
    int stateUpdateFieldConditionExtra;
    int updateFieldConditionExtraData;
    int stateBeforeTurn;
    int beforeTurnData;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3C;
    int unk_40;
    int unk_44;
    int unk_48;
    int unk_4C;
    int unk_50;
    int unk_54;
    int sendOutState;
    int unk_5C;
    int unk_60;
    int battlerIdAttacker;
    int battlerIdAttackerTemp;
    int battlerIdTarget;
    int battlerIdTargetTemp;
    int battlerIdFainted;
    int battlerIdSwitch;
    int battlerIdSwitchTemp;
    int battlerIdAbility;
    int battlerIdMagicCoat;
    int statChangeType;
    int statChangeParam;
    int statChangeFlag;
    int battlerIdStatChange;
    int unk_98;
    int gainedExp;
    int partyGainedExp;
    u32 unk_A4[2];
    NarcId scriptNarcId;
    int scriptFileId;
    int scriptSeqNo;
    int unk_B8;
    NarcId unk_BC[4];
    int unk_CC[4];
    int unk_DC[4];
    int executionIndex;
    int unk_F0;
    BattleMessage buffMsg;
    int battlerIdTemp;
    int battlerIdLeechSeedRecv;
    int battlerIdLeechSeeded;
    int moveTemp;
    int itemTemp;
    int abilityTemp;
    int msgTemp;
    int calcTemp;
    int tempData;
    u32 unk_13C[4];
    u32 unk_14C;
    int totalTurns;
    int totalTimesFainted[4];
    int totalDamage[4];
    int meFirstTotal;
    GetterWork *getterWork;
    PokemonStats *prevLevelStats;
    u32 fieldCondition;
    FieldConditionData fieldConditionData;
    u32 fieldSideConditionFlags[2];
    SideConditionData fieldSideConditionData[2];
    TurnData turnData[4];
    SelfTurnData selfTurnData[4];
    MoveFailFlags moveFail[4];
    TrainerAIData trainerAIData;
    u32 *unk_2134;
    u32 unk_2138;
    u32 battleStatus;
    u32 battleStatus2;
    int damage;
    int hitDamage; // amount of damage dealt on hit, ie ignoring overkill damage
    int criticalCnt;
    int criticalMultiplier;
    int movePower;
    int unk_2158;
    int hpCalc;
    int moveType;
    int unk_2164;
    int prizeMoneyValue;
    u32 moveStatusFlag;
    u32 unk_2170;
    u32 unk_2174;
    u32 unk_2178;
    u8 multiHitCount;
    u8 multiHitCountTemp;
    u8 unk_217E;
    u8 beatUpCount;
    u32 unk_2180;
    u32 unk_2184;
    u32 checkMultiHit;
    u32 unk_218C[4];
    u8 selectedMonIndex[4];
    u8 unk_21A0[4];
    u8 unk_21A4[4];
    PlayerActions playerActions[4];
    u8 executionOrder[4]; // accounts for running, items, etc used in battler
                          // slots
    u8 turnOrder[4];      // by pokemon speed, accounting for trick room
    u32 effectiveSpeed[4];
    u8 linkBuffer[4][4][16];
    u8 battleBuffer[4][256];
    int battleScriptBuffer[400];
    BattleMon battleMons[4];
    u32 moveNoTemp;
    u32 moveNoCur;
    u32 moveNoPrev;
    u32 moveNoLockedInto[4];
    u16 moveNoProtect[4];
    u16 moveNoHit[4];
    u16 moveNoHitBattler[4];
    u16 moveNoHitType[4];
    u16 moveNoBattlerPrev[4];
    u16 moveNoCopied[4];
    u16 moveNoCopiedHit[4][4];
    u16 moveNoSketch[4];
    u16 unk_30B4[4];
    u16 movePos[4];
    u16 conversion2Move[4];
    u16 conversion2BattlerId[4];
    u16 conversion2Type[4];
    u16 moveNoMetronome[4];
    int unk_30E4[4];
    int unk_30F4[4];
    int unk_3104;
    u8 switchInFlag;
    u8 levelUpMons;
    u16 unk_310A;
    u16 unk_310C[4];
    int flingData;
    int flingScript;
    u8 safariCatchRateStage;
    u8 safariRunAttempts;
    u8 runAttempts;
    u8 battleEndFlag;
    u8 magnitude;
    u8 weatherCheckFlag;
    s16 hpTemp;
    u16 recycleItem[4];
    u8 unk_312C[4][6];
    int unk_3144;
    int queueTimeout;
    u8 unk_314C[4];
    int battlersOnField;
    u32 battleContinueFlag : 1;
    u32 unused : 31;
} BattleContext;

typedef struct BattleSystem BattleSystem;

typedef struct BattleHpBar {
    struct {
        u8 script;
    };
    ManagedSprite *boxObj;
    ManagedSprite *arrowObj;
    BattleSystem *battleSystem;
    SysTask *unk10;
    Window unk14;
    u8 battlerId;
    u8 type;
    u8 monId;
    u8 unk27;
    s32 hp;
    s32 maxHp;
    s32 gainedHp;
    s32 hpCalc;
    s32 exp;
    s32 maxExp;
    s32 gainedExp;
    s32 expCalc;
    u8 level;
    u8 unk49;
    u8 unk_4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 expSoundTimer;
    u8 unk_4F_0 : 1;
    u8 unk_4F_1 : 1;
    u8 unk_4F_2 : 1;
    u8 unk_4F_3 : 1;
    SysTask *sysTask;
    u16 unk54;
} BattleHpBar;

typedef struct UnkBallData UnkBallData;

// the input menus' cursor positions, kept per battler (ov12_02261294 returns its address)
typedef struct OpponentDataCursorPos {
    s8 actionMenuX;
    s8 actionMenuY;
    s8 moveMenuX;
    s8 moveMenuY;
    s8 targetSelectX;
    s8 targetSelectY;
    s8 targetingLayout;
    u8 padding;
} OpponentDataCursorPos;

typedef struct OpponentDataSysTaskFuncs {
    SysTaskFunc setCommandSelection;
    SysTaskFunc showMoveSelectMenu;
    SysTaskFunc showTargetSelectMenu;
    SysTaskFunc showBagMenu;
    SysTaskFunc showPartyMenu;
    SysTaskFunc showYesNoMenu;
} OpponentDataSysTaskFuncs;

typedef struct OpponentData {
    OpponentDataSysTaskFuncs taskFuncs;  // 0x00 (were u32)
    ManagedSprite *managedSprite;      // 0x18
    Pokepic *monSpriteBackup;
    Pokepic *monSprite;
    Window *unused_24;
    BattleHpBar healthbox;               // 0x28
    OpponentDataCursorPos savedCursorPos; // 0x80: the saved menu cursor (scalars; was void * + u8[4]: 8 more bytes on the PC)
    UnkBallData *ballRotation;           // 0x88
    struct BattleMonOBJData *btlMonObjData; // 0x8c (was u8[8]: two pointers)
    void *unused_90;                     // 0x90
    u8 data[0x100];
    u8 battler;
    u8 battlerType;
    u8 bootState;
    u8 commandUIReady;
    SysTask *sysTask;
    u16 degrees;
    int isAlternateSprite;
    NARC *narc;
    u8 msgPending;
    u8 unused_1A9[3];
} OpponentData;

typedef struct UnkBattleSystemSub17C {
    ManagedSprite *unk0;
    BattleSystem *battleSystem;
    u8 unk8;
    u8 unk9;
    s16 unkA;
    s16 unkC;
    u16 unused;
} UnkBattleSystemSub17C; // size: 0x10

typedef struct UnkBattleSystemSub220 {
    int unk0;
    int unk4;
    int unk8;
} UnkBattleSystemSub220;

typedef struct BattleInput BattleInput;

struct BattleSystem {
    struct GF3DVramMan *unk0; // the battle's 3D VRAM manager (ov12_02239644), freed by ov12_022396E8
    BgConfig *bgConfig;
    Window *window;
    MsgData *msgData;
    MsgData *unk10;
    MessageFormat *msgFormat;
    String *msgBuffer;
    SysTask *unk1C; // the sprite draw task (ov12_02239810); was u32: these 3 are pointers, 8 bytes each on the PC
    SysTask *unk20; // the critical-HP sound task (ov12_02239854)
    SysTask *unk24; // the message box fly-in task (ov12_0223998C)
    PaletteData *palette;
    u32 battleType;
    BattleContext *ctx;
    OpponentData *opponentData[4];
    int maxBattlers;
    PlayerProfile *playerProfile[4];
    Bag *bag;
    BagCursor *bagCursor;
    Pokedex *pokedex;
    PCStorage *storage;
    Party *trainerParty[4];
    SOUND_CHATOT *chatotVoice[4];
    PokepicManager *pokepicManager;
    struct BattleAnimSystem *unk8C;
    SpriteSystem *spriteRenderer;
    SpriteManager *gfxHandler;
    struct Poketch *unk98;
    struct CaptureAttempt *unk9C;
    u16 trainerId[4];
    u8 trainerGender[4];
    Trainer trainers[4];
    UnkBattleSystemSub17C unk17C[2]; // Battle Background..?
    BattleInput *battleInput;
    u32 *unk1A0[2];
    MessagePrinter *hpNumPrinter;
    MessagePrinter *levelNumPrinter;
    void *msgIcon;
    Options *options;
    struct SavePalPad *unk1B8;
    void *unk1BC;
    u8 *unk1C0;
    struct TrainerIntroData *unk1C4; // the link intro block (ov12_0223A0D4 / ov12_0223A260 / ov12_0223A3F0)
    void *unk1C8; // related to animations
    struct NNSG2dCellTransferState *unk1CC;
    PokemonSpriteData unk1D0[4];
    UnkBattleSystemSub220 unk210;
    GameStats *gameStats;
    u8 *unk220;
    u16 *unk224;
    u8 sendBuffer[0x1000];
    u8 recvBuffer[0x1000];
    u16 unk2228[0x70];
    u16 unk2308[0x70];
    u16 unk23E8;
    u16 unk23EA;
    u16 unk23EC;
    u16 unk23EE;
    u16 unk23F0;
    u16 unk23F2;
    u8 *unk23F4;
    u8 *unk23F8;
    u8 unk23FC;
    u8 unk23FD;
    u8 unk23FE;
    u8 unk240F_0 : 1;
    u8 unk240F_1 : 1;
    u8 unk240E_F : 1;
    u8 criticalHpMusic : 2;
    u8 criticalHpMusicDelay : 3;
    BattleTerrain terrain;
    int backgroundId;
    int location;
    u32 battleSpecial;
    int timezone; // might be timeOfDay? unclear
    int safariBallCnt;
    u8 unk2418[4];
    u32 unk241C;
    u8 battleOutcomeFlag;
    u8 unk2421;
    u16 unk2422;
    int unk2424;
    int unk2428;
    int weather;
    BOOL metBill;
    u32 unk2434;
    int unk2438;
    int unk243C;
    int unk2440;
    u8 unk2442;
    u8 unk2445;
    u16 unk2446;
    u32 rand;
    u32 randTemp;
    u16 unk244C[4];
    u16 unk2454[4];
    u16 unk245C[4];
    int unk2464[4];
    u32 isRecordingPaused : 1;
    u32 unk2474_1 : 1;
    u32 unk2474_2 : 1;
    u32 isFishing : 1;
    u32 unk2474_4 : 28;
    u32 unk2478;
    SysTask *unk247C;
    u8 chatotVoiceParam[4];
    Pokemon *bugContestCaughtMon;
    u8 unk248C[4];
};

struct GetterWork {
    BattleSystem *battleSystem;
    BattleContext *ctx;
    UnkBallData *ballData;
    ManagedSprite *unkC[2];
    TextOBJ *unk14;
    UnkStruct_02021AC8 unk18;
    int captureType;
    int state;
    int ballID;
    int tempData[8];
    void *tempPointers[2];
}; // size: 0x58

typedef BOOL (*BtlCmdFunc)(BattleSystem *, BattleContext *);

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8[4];
    u16 unk10;
} UnkBtlCmdStruct_CPM;

// This is information used for selecting a target on the bottom screen in a
// double battle
typedef struct TargetPokemon {
    u8 selectedMon;
    u8 gender : 2;
    u8 hide : 1;
    u8 unused1_3 : 5;
    u8 status;
    u8 unused3;
    s16 hp;
    u16 hpMax;
} TargetPokemon;

// Information used for selecting an item on the bottom screen
typedef struct BattleItem {
    u16 id;
    u8 page;
    u8 monIndex;
} BattleItem;

typedef struct BattleCursorPosition BattleCursorPosition;

typedef struct BallThrow {
    s32 type;
    enum HeapID heapID;
    s32 mode;
    s32 target;
    int ball;
    s32 bgPrio;
    s32 surface;
    SpriteSystem *spriteSystem;
    PaletteData *paletteData;
    BattleSystem *battleSystem;
} BallThrow;

typedef struct UnkStruct_50C {
    BgConfig *bgConfig;
    PaletteData *paletteData;
    PokepicManager *pokepicManager;
    Pokemon *mon;
    BOOL natDexEnabled;
    enum HeapID heapID;
} UnkStruct_50C;

#include "overlay_07_value_lerp_context.h"
#include "overlay_07_battle_anim_common.h"

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    int unk_08;
    int unk_0C;
    int unk_10;
} UnkStruct_ov12_02237C54_sub1;

struct BallParticleEffect;

// the ball throw/rotation animation object (ov07_02233DB8)
struct UnkBallData {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    BOOL unk_1C;
    u8 unk_20;
    u8 unk_21;
    s8 unk_22;
    u8 pad_23[1];
    BOOL unk_24;
    BOOL unk_28;
    SpriteManager *unk_2C;
    ManagedSprite *unk_30;
    ValueLerpContext unk_34;
    XYTransformContext unk_48[2];
    BallThrow unk_90;
    UnkStruct_ov12_02237C54_sub1 unk_B8;
    SysTask *unk_CC;
    struct BallParticleEffect *unk_D0;
    struct PaletteFadeContext *unk_D4;
    struct BattleMonOBJData *unk_D8;
    int unk_DC;
}; // sizeof == 0xe0

#endif
