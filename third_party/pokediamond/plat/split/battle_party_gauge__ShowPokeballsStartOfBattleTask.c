#include "battle/party_gauge.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "battle/battle_system.h"
#include "battle/message_defs.h"

#include "assert.h"
#include "enums.h"
#include "heap.h"
#include "narc.h"
#include "palette.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "sys_task_manager.h"

enum PartyGaugeAnimIndex {
    PGANM_POKEBALL_HEALTHY_THEIRS = 0,
    PGANM_POKEBALL_STATUSED_THEIRS,
    PGANM_POKEBALL_FAINTED_THEIRS,
    PGANM_POKEBALL_HEALTHY_OURS,
    PGANM_POKEBALL_STATUSED_OURS,
    PGANM_POKEBALL_FAINTED_OURS,
    PGANM_POKEBALL_EMPTY_SLOT,
    PGANM_ARROW_THEIRS,
    PGANM_ARROW_OURS,
};

void ShowArrow(PartyGaugeArrow *arrow, enum PartyGaugeSide side, enum PartyGaugePosition pos, SpriteSystem *spriteSys, SpriteManager *spriteMan);
void HideArrow(PartyGaugeArrow *arrow, enum HideArrowType type);
void ShowPokeballs(PartyGaugePokeballs *pokeballs, s8 *numBalls, enum PartyGaugeSide side, enum ShowPartyGaugeType type, enum PartyGaugePosition pos, int slot, int frame, SpriteSystem *spriteSys, SpriteManager *spriteMan);
void HidePokeballs(PartyGaugePokeballs *pokeballs, int slot, enum HidePartyGaugeType type, s16 *arrowAlpha);
void ShowArrowTask(SysTask *task, void *data);
void HideArrowTask(SysTask *task, void *data);
void ShowPokeballsStartOfBattleTask(SysTask *task, void *data);
void ShowPokeballsMidBattleTask(SysTask *task, void *data);
void HidePokeballsStartOfBattleTask(SysTask *task, void *data);
void HidePokeballsMidBattleTask(SysTask *task, void *data);
int PokeballsAnimationFrame(enum PartyStockStatus status, enum PartyGaugeSide side);
int FlippedAnimationFrame(int frame);
PartyGauge *NewPartyGauge(void);
void FreePartyGauge(PartyGauge *partyGauge);

// TODO: enum?
#define PARTY_GAUGE_PLTT_RES_ID 20037
#define PARTY_GAUGE_CHAR_RES_ID 20413
#define PARTY_GAUGE_CELL_RES_ID 20407
#define PARTY_GAUGE_ANIM_RES_ID 20396

extern const SpriteTemplate sArrowTemplate;

extern const SpriteTemplate sPokeballTemplate;

#define ARROW_TASK_PRIORITY    500
#define POKEBALL_TASK_PRIORITY (ARROW_TASK_PRIORITY + 1)

#define SCREEN_EDGE_RIGHT 256
#define SCREEN_EDGE_LEFT  0

#define ARROW_X_START_OURS   (SCREEN_EDGE_RIGHT + 96) // 96 pixels off-screen
#define ARROW_X_START_THEIRS (SCREEN_EDGE_LEFT - 96) // 96 pixels off-screen
#define ARROW_X_END_OURS     (SCREEN_EDGE_RIGHT - 32)
#define ARROW_X_END_THEIRS   (SCREEN_EDGE_LEFT + 32)
#define ARROW_Y_POS_OURS     120
#define ARROW_Y_POS_THEIRS   56

#define POKEBALL_X_START_OURS   (SCREEN_EDGE_RIGHT + 20)
#define POKEBALL_X_START_THEIRS (SCREEN_EDGE_LEFT - 20)
#define POKEBALL_X_END_OURS     (SCREEN_EDGE_RIGHT - 128 + 34)
#define POKEBALL_X_END_THEIRS   (SCREEN_EDGE_LEFT + 128 - 34)
#define POKEBALL_Y_POS_OURS     (ARROW_Y_POS_OURS - 6)
#define POKEBALL_Y_POS_THEIRS   (ARROW_Y_POS_THEIRS - 6)

#define POKEBALL_SPACING          16
#define POKEBALL_OVERFLOW_SPACING 15
#define POKEBALL_OVERFLOW_LEN     6

#define ARROW_IN_SPEED   (14 << 8)
#define ARROW_OUT_SPEED  (4 << 8)
#define ARROW_FADE_SPEED (1 << 8)

#define POKEBALL_IN_SPEED      (14 << 8)
#define POKEBALL_IN_SPEED_SLOW (6 << 8)
#define POKEBALL_OUT_SPEED     (12 << 8)

#define POKEBALL_SLOT_SHOW_DELAY 3
#define POKEBALL_FLAT_SHOW_DELAY 5

#define HIGH_LOW_Y_POS_DIFF 36

extern __attribute__((aligned(4))) const u16 sArrowYPosOurs[];

extern __attribute__((aligned(4))) const u16 sArrowYPosTheirs[];

extern __attribute__((aligned(4))) const u16 sPokeballYPosOurs[];

extern __attribute__((aligned(4))) const u16 sPokeballYPosTheirs[];

// TODO: naix?
#define PARTY_GAUGE_NCLR     110
#define PARTY_GAUGE_NCGR_BIN 340
#define PARTY_GAUGE_NCER_BIN 341
#define PARTY_GAUGE_NANR_BIN 342

void PartyGauge_LoadGraphics(SpriteSystem *spriteSys, SpriteManager *spriteMan, PaletteData *palette);

void PartyGauge_FreeGraphics(SpriteManager *spriteMan);

PartyGauge *NewPartyGauge();

void FreePartyGauge(PartyGauge *gauge);

PartyGauge *PartyGauge_Show(u8 ballStatus[], enum PartyGaugeSide side, enum ShowPartyGaugeType showType, enum PartyGaugePosition pos, SpriteSystem *spriteSys, SpriteManager *spriteMan);

BOOL PartyGauge_ShowIsDone(PartyGauge *gauge);

void PartyGauge_Hide(PartyGauge *gauge, enum HideArrowType hideArrowType, enum HidePartyGaugeType hideGaugeType);

BOOL PartyGauge_HideIsDone(PartyGauge *gauge);

void PartyGauge_Free(PartyGauge *gauge);

enum ShowArrowState {
    SHOW_ARROW_INIT = 0,
    SHOW_ARROW_DRAW,
    SHOW_ARROW_DONE,
};

void ShowArrow(PartyGaugeArrow *arrow, enum PartyGaugeSide side, enum PartyGaugePosition pos, SpriteSystem *spriteSys, SpriteManager *spriteMan);

void ShowArrowTask(SysTask *task, void *data);

enum HideArrowState {
    HIDE_ARROW_INIT = 0,
    HIDE_ARROW_DELAY,
    HIDE_ARROW_FADE,
    HIDE_ARROW_DONE,
};

void HideArrow(PartyGaugeArrow *arrow, enum HideArrowType type);

void HideArrowTask(SysTask *task, void *data);

enum ShowPokeballsState {
    SHOW_POKEBALLS_INIT = 0,
    SHOW_POKEBALLS_DELAY,
    SHOW_POKEBALLS_DRAW,
    SHOW_POKEBALLS_INCREMENT,
    SHOW_POKEBALLS_SET_FRAME,
    SHOW_POKEBALLS_ANIMATE,
    SHOW_POKEBALLS_SCROLL,
    SHOW_POKEBALLS_DONE,
};

void ShowPokeballs(PartyGaugePokeballs *pokeballs, s8 *numBalls, enum PartyGaugeSide side, enum ShowPartyGaugeType type, enum PartyGaugePosition pos, int slot, int frame, SpriteSystem *spriteSys, SpriteManager *spriteMan);

void ShowPokeballsStartOfBattleTask(SysTask *task, void *data);

void ShowPokeballsMidBattleTask(SysTask *task, void *data);

void HidePokeballs(PartyGaugePokeballs *pokeballs, int slot, enum HidePartyGaugeType type, s16 *arrowAlpha);

enum HidePokeballsState {
    HIDE_POKEBALLS_INIT = 0,
    HIDE_POKEBALLS_DELAY,
    HIDE_POKEBALLS_FADE,
    HIDE_POKEBALLS_DONE,

    HIDE_POKEBALLS_BREAK = 100,
};

void HidePokeballsStartOfBattleTask(SysTask *task, void *data);

void HidePokeballsMidBattleTask(SysTask *task, void *data);

int PokeballsAnimationFrame(enum PartyStockStatus status, enum PartyGaugeSide side);

int FlippedAnimationFrame(int frame);

void ShowArrowTask(SysTask *task, void *data);

void ShowPokeballsStartOfBattleTask(SysTask *task, void *data)
{
    PartyGaugePokeballs *pokeballs = data;

    switch (pokeballs->state) {
    case SHOW_POKEBALLS_INIT:
        s16 x, y;
        ManagedSprite_GetPositionXY(pokeballs->managedSprite, &x, &y);
        pokeballs->xStart = x << 8;

        pokeballs->state++;
        // fall-through
    case SHOW_POKEBALLS_DELAY:
        if (pokeballs->delay > 0) {
            pokeballs->delay--;
            break;
        }
        // fall-through
    case SHOW_POKEBALLS_DRAW:
        if (pokeballs->side == PARTY_GAUGE_OURS) {
            pokeballs->xStart -= POKEBALL_IN_SPEED;

            if (pokeballs->xStart <= pokeballs->xOverflow << 8) {
                pokeballs->xStart = pokeballs->xOverflow << 8;
                Sound_PlayEffect(pokeballs->sdatID);
                pokeballs->state++;
            }

            ManagedSprite_SetPositionXY(pokeballs->managedSprite, pokeballs->xStart >> 8, sPokeballYPosOurs[pokeballs->position]);
        } else {
            pokeballs->xStart += POKEBALL_IN_SPEED;

            if (pokeballs->xStart >= pokeballs->xOverflow << 8) {
                pokeballs->xStart = pokeballs->xOverflow << 8;
                pokeballs->state++;
            }

            ManagedSprite_SetPositionXY(pokeballs->managedSprite, pokeballs->xStart >> 8, sPokeballYPosTheirs[pokeballs->position]);
        }

        Sprite_TickFrame(pokeballs->managedSprite->sprite);
        break;

    case SHOW_POKEBALLS_INCREMENT:
        (*(pokeballs->pokeballCount))++;
        pokeballs->state++;
        // fall-through
    case SHOW_POKEBALLS_SET_FRAME:
        if (*(pokeballs->pokeballCount) != 6) {
            Sprite_TickFrame(pokeballs->managedSprite->sprite);
            break;
        }

        if (pokeballs->side == PARTY_GAUGE_OURS) {
            Sprite_SetAnimFrame(pokeballs->managedSprite->sprite, 1);
        } else {
            Sprite_SetAnimFrame(pokeballs->managedSprite->sprite, 1);
        }

        pokeballs->delay = 0;
        pokeballs->state++;
        // fall-through
    case SHOW_POKEBALLS_ANIMATE:
        pokeballs->delay++;

        if (pokeballs->delay < 0) {
            break;
        }

        Sprite_SetAnim(pokeballs->managedSprite->sprite, pokeballs->flipAnimation);
        pokeballs->delay = 0;
        pokeballs->state++;
        // fall-through
    case SHOW_POKEBALLS_SCROLL:
        if (pokeballs->side == PARTY_GAUGE_OURS) {
            pokeballs->xStart += POKEBALL_IN_SPEED_SLOW; // need more dissection on what exactly this is for

            if (pokeballs->xStart >= pokeballs->xEnd << 8) {
                pokeballs->xStart = pokeballs->xEnd << 8;
                pokeballs->state++;
            }

            ManagedSprite_SetPositionXY(pokeballs->managedSprite, pokeballs->xStart >> 8, sPokeballYPosOurs[pokeballs->position]);
        } else {
            pokeballs->xStart -= POKEBALL_IN_SPEED_SLOW;

            if (pokeballs->xStart <= pokeballs->xEnd << 8) {
                pokeballs->xStart = pokeballs->xEnd << 8;
                pokeballs->state++;
            }

            ManagedSprite_SetPositionXY(pokeballs->managedSprite, pokeballs->xStart >> 8, sPokeballYPosTheirs[pokeballs->position]);
        }

        Sprite_TickFrame(pokeballs->managedSprite->sprite);
        break;

    default:
        Sprite_SetAnimFrame(pokeballs->managedSprite->sprite, 0);
        SysTask_Done(task);
        pokeballs->task = NULL;
    }
}

void ov11_0225D0C4(SysTask *task, void *data)
{
    PartyGaugePokeballs *pokeballs = data;

    switch (pokeballs->state) {
    case SHOW_POKEBALLS_INIT:
        s16 x, y;
        ManagedSprite_GetPositionXY(pokeballs->managedSprite, &x, &y);
        pokeballs->xStart = x << 8;

        Sprite_SetAnimFrame(pokeballs->managedSprite->sprite, 0);
        pokeballs->state++;
        // fall-through
    case SHOW_POKEBALLS_DELAY:
        if (pokeballs->delay > 0) {
            pokeballs->delay--;
            break;
        }
        // fall-through
    case SHOW_POKEBALLS_DRAW:
        if (pokeballs->side == PARTY_GAUGE_OURS) {
            pokeballs->xStart -= POKEBALL_IN_SPEED;

            if (pokeballs->xStart <= pokeballs->xEnd << 8) {
                pokeballs->xStart = pokeballs->xEnd << 8;
                pokeballs->state++;
            }

            ManagedSprite_SetPositionXY(pokeballs->managedSprite, pokeballs->xStart >> 8, sPokeballYPosOurs[pokeballs->position]);
        } else {
            pokeballs->xStart += POKEBALL_IN_SPEED;

            if (pokeballs->xStart >= pokeballs->xEnd << 8) {
                pokeballs->xStart = pokeballs->xEnd << 8;
                pokeballs->state++;
            }

            ManagedSprite_SetPositionXY(pokeballs->managedSprite, pokeballs->xStart >> 8, sPokeballYPosTheirs[pokeballs->position]);
        }
        break;

    default:
        SysTask_Done(task);
        pokeballs->task = NULL;
    }
}
