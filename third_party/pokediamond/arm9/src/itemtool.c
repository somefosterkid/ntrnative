#include "itemtool.h"

#include "global.h"

#include "constants/moves.h"

#include "msgdata/msg.naix"

#include "heap.h"
#include "msgdata.h"

static const u16 sMailIdxs[] = {
    ITEM_GRASS_MAIL,
    ITEM_FLAME_MAIL,
    ITEM_BUBBLE_MAIL,
    ITEM_BLOOM_MAIL,
    ITEM_TUNNEL_MAIL,
    ITEM_STEEL_MAIL,
    ITEM_HEART_MAIL,
    ITEM_SNOW_MAIL,
    ITEM_SPACE_MAIL,
    ITEM_AIR_MAIL,
    ITEM_MOSAIC_MAIL,
    ITEM_BRICK_MAIL,
};

static const u16 sBerryIdxs[] = {
    ITEM_CHERI_BERRY,
    ITEM_CHESTO_BERRY,
    ITEM_PECHA_BERRY,
    ITEM_RAWST_BERRY,
    ITEM_ASPEAR_BERRY,
    ITEM_LEPPA_BERRY,
    ITEM_ORAN_BERRY,
    ITEM_PERSIM_BERRY,
    ITEM_LUM_BERRY,
    ITEM_SITRUS_BERRY,
    ITEM_FIGY_BERRY,
    ITEM_WIKI_BERRY,
    ITEM_MAGO_BERRY,
    ITEM_AGUAV_BERRY,
    ITEM_IAPAPA_BERRY,
    ITEM_RAZZ_BERRY,
    ITEM_BLUK_BERRY,
    ITEM_NANAB_BERRY,
    ITEM_WEPEAR_BERRY,
    ITEM_PINAP_BERRY,
    ITEM_POMEG_BERRY,
    ITEM_KELPSY_BERRY,
    ITEM_QUALOT_BERRY,
    ITEM_HONDEW_BERRY,
    ITEM_GREPA_BERRY,
    ITEM_TAMATO_BERRY,
    ITEM_CORNN_BERRY,
    ITEM_MAGOST_BERRY,
    ITEM_RABUTA_BERRY,
    ITEM_NOMEL_BERRY,
    ITEM_SPELON_BERRY,
    ITEM_PAMTRE_BERRY,
    ITEM_WATMEL_BERRY,
    ITEM_DURIN_BERRY,
    ITEM_BELUE_BERRY,
    ITEM_OCCA_BERRY,
    ITEM_PASSHO_BERRY,
    ITEM_WACAN_BERRY,
    ITEM_RINDO_BERRY,
    ITEM_YACHE_BERRY,
    ITEM_CHOPLE_BERRY,
    ITEM_KEBIA_BERRY,
    ITEM_SHUCA_BERRY,
    ITEM_COBA_BERRY,
    ITEM_PAYAPA_BERRY,
    ITEM_TANGA_BERRY,
    ITEM_CHARTI_BERRY,
    ITEM_KASIB_BERRY,
    ITEM_HABAN_BERRY,
    ITEM_COLBUR_BERRY,
    ITEM_BABIRI_BERRY,
    ITEM_CHILAN_BERRY,
    ITEM_LIECHI_BERRY,
    ITEM_GANLON_BERRY,
    ITEM_SALAC_BERRY,
    ITEM_PETAYA_BERRY,
    ITEM_APICOT_BERRY,
    ITEM_LANSAT_BERRY,
    ITEM_STARF_BERRY,
    ITEM_ENIGMA_BERRY,
    ITEM_MICLE_BERRY,
    ITEM_CUSTAP_BERRY,
    ITEM_JABOCA_BERRY,
    ITEM_ROWAP_BERRY,
};

static const u16 sTMHMMoves[] = {
    MOVE_FOCUS_PUNCH,
    MOVE_DRAGON_CLAW,
    MOVE_WATER_PULSE,
    MOVE_CALM_MIND,
    MOVE_ROAR,
    MOVE_TOXIC,
    MOVE_HAIL,
    MOVE_BULK_UP,
    MOVE_BULLET_SEED,
    MOVE_HIDDEN_POWER,
    MOVE_SUNNY_DAY,
    MOVE_TAUNT,
    MOVE_ICE_BEAM,
    MOVE_BLIZZARD,
    MOVE_HYPER_BEAM,
    MOVE_LIGHT_SCREEN,
    MOVE_PROTECT,
    MOVE_RAIN_DANCE,
    MOVE_GIGA_DRAIN,
    MOVE_SAFEGUARD,
    MOVE_FRUSTRATION,
    MOVE_SOLAR_BEAM,
    MOVE_IRON_TAIL,
    MOVE_THUNDERBOLT,
    MOVE_THUNDER,
    MOVE_EARTHQUAKE,
    MOVE_RETURN,
    MOVE_DIG,
    MOVE_PSYCHIC,
    MOVE_SHADOW_BALL,
    MOVE_BRICK_BREAK,
    MOVE_DOUBLE_TEAM,
    MOVE_REFLECT,
    MOVE_SHOCK_WAVE,
    MOVE_FLAMETHROWER,
    MOVE_SLUDGE_BOMB,
    MOVE_SANDSTORM,
    MOVE_FIRE_BLAST,
    MOVE_ROCK_TOMB,
    MOVE_AERIAL_ACE,
    MOVE_TORMENT,
    MOVE_FACADE,
    MOVE_SECRET_POWER,
    MOVE_REST,
    MOVE_ATTRACT,
    MOVE_THIEF,
    MOVE_STEEL_WING,
    MOVE_SKILL_SWAP,
    MOVE_SNATCH,
    MOVE_OVERHEAT,
    MOVE_ROOST,
    MOVE_FOCUS_BLAST,
    MOVE_ENERGY_BALL,
    MOVE_FALSE_SWIPE,
    MOVE_BRINE,
    MOVE_FLING,
    MOVE_CHARGE_BEAM,
    MOVE_ENDURE,
    MOVE_DRAGON_PULSE,
    MOVE_DRAIN_PUNCH,
    MOVE_WILL_O_WISP,
    MOVE_SILVER_WIND,
    MOVE_EMBARGO,
    MOVE_EXPLOSION,
    MOVE_SHADOW_CLAW,
    MOVE_PAYBACK,
    MOVE_RECYCLE,
    MOVE_GIGA_IMPACT,
    MOVE_ROCK_POLISH,
    MOVE_FLASH,
    MOVE_STONE_EDGE,
    MOVE_AVALANCHE,
    MOVE_THUNDER_WAVE,
    MOVE_GYRO_BALL,
    MOVE_SWORDS_DANCE,
    MOVE_STEALTH_ROCK,
    MOVE_PSYCH_UP,
    MOVE_CAPTIVATE,
    MOVE_DARK_PULSE,
    MOVE_ROCK_SLIDE,
    MOVE_X_SCISSOR,
    MOVE_SLEEP_TALK,
    MOVE_NATURAL_GIFT,
    MOVE_POISON_JAB,
    MOVE_DREAM_EATER,
    MOVE_GRASS_KNOT,
    MOVE_SWAGGER,
    MOVE_PLUCK,
    MOVE_U_TURN,
    MOVE_SUBSTITUTE,
    MOVE_FLASH_CANNON,
    MOVE_TRICK_ROOM,
    MOVE_CUT,
    MOVE_FLY,
    MOVE_SURF,
    MOVE_STRENGTH,
    MOVE_DEFOG,
    MOVE_ROCK_SMASH,
    MOVE_WATERFALL,
    MOVE_ROCK_CLIMB,
};

// TODO: use narc constants
static const u16 sItemIndexMappings[][4] = {
    /* Col 1: Offset in item_data.narc
     * Col 2: Gfx offset in item_icon.narc
     * Col 3: Pal offset in item_icon.narc
     * Col 4: Gen 3 item index (for Pal Park conversion)
     */
    { 0,   0, 0, 0   },
    { 0,   0,   0,   0   },
    { 0,   0,   0,   0   },
    { 0,   0,   0,   0   },
    { 0,   0,   0,   0   },
    { 0,   0,  0,  0   },
    { 0,   0,  0,  0   },
    { 0,   0,  0,  0   },
    { 0,   0,  0,  0   },
    { 0,   0,  0,  0   },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0   },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0, 0, 0   },
    { 0,  0, 0,  0  },
    { 0,  0, 0,  0  },
    { 0,  0, 0,  0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0,  0,  0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0  },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0 },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0   },
    { 0,  0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0,   0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0,  0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0,  0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0   },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0   },
};

void MoveItemSlotInList(ItemSlot *itemSlots, u16 from, u16 to) {
    if (from != to) {
        s16 i;
        ItemSlot firstSlot = itemSlots[from];
        if (to > from) {
            to--;
            for (i = (s16)from; i < (s16)to; i++) {
                itemSlots[i] = itemSlots[i + 1];
            }
        } else {
            for (i = (s16)from; i > (s16)to; i--) {
                itemSlots[i] = itemSlots[i - 1];
            }
        }
        itemSlots[to] = firstSlot;
    }
}

u16 GetItemIndexMapping(u16 a0, u16 a1) {
    switch (a1) {
    case 0:
        if (a0 == 0) {
            break;
        }
        if (a0 == 0xFFFF) {
            break;
        }
        return sItemIndexMappings[a0][0];
    case 1:
        if (a0 == 0) {
            return 699;
        }
        if (a0 == 0xFFFF) {
            return 701;
        }
        return sItemIndexMappings[a0][1];
    case 2:
        if (a0 == 0) {
            return 700;
        }
        if (a0 == 0xFFFF) {
            return 702;
        }
        return sItemIndexMappings[a0][2];
    case 3:
        if (a0 == 0) {
            break;
        }
        if (a0 == 0xFFFF) {
            break;
        }
        return sItemIndexMappings[a0][3];
    }
    return 0;
}

u16 UpConvertItemId_Gen3to4(u16 a0) {
    u16 i;
    for (i = 1; i <= NELEMS(sItemIndexMappings) - 1; i++) {
        if (a0 == sItemIndexMappings[i][3]) {
            return i;
        }
    }
    return 0;
}

int sub_0206E708() {
    return 1;
}

int sub_0206E70C() {
    return 0;
}

void *LoadItemDataOrGfx(u16 a0, u16 a1, enum HeapID heapID) {
    if (a0 > NELEMS(sItemIndexMappings) - 1) {
        a0 = 0;
    }
    switch (a1) {
    case 0:
        return AllocAndReadWholeNarcMemberByIdPair(NARC_ITEMTOOL_ITEMDATA_ITEM_DATA, sItemIndexMappings[a0][0], heapID);
    case 1:
        return AllocAndReadWholeNarcMemberByIdPair(NARC_ITEMTOOL_ITEMDATA_ITEM_ICON, sItemIndexMappings[a0][1], heapID);
    case 2:
        return AllocAndReadWholeNarcMemberByIdPair(NARC_ITEMTOOL_ITEMDATA_ITEM_ICON, sItemIndexMappings[a0][2], heapID);
    default:
        return NULL;
    }
}

void GetItemNameIntoString(struct String *dest, u16 item_id, enum HeapID heapID) {
    struct MsgData *msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_MSGDATA_MSG, NARC_msg_narc_0344_bin, heapID);
    ReadMsgDataIntoString(msgData, item_id, dest);
    DestroyMsgData(msgData);
}

void GetItemDescIntoString(struct String *dest, u16 item_id, enum HeapID heapID) {
    struct MsgData *msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_MSGDATA_MSG, NARC_msg_narc_0343_bin, heapID);
    ReadMsgDataIntoString(msgData, item_id, dest);
    DestroyMsgData(msgData);
}

u32 GetItemAttr(u16 item, u32 attr, enum HeapID heapID) {
    u32 ret;
    struct ItemData *itemData = (struct ItemData *)LoadItemDataOrGfx(item, 0, heapID);
    ret = GetItemAttr_PreloadedItemData(itemData, attr);
    Heap_FreeExplicit(heapID, itemData);
    return ret;
}

u32 GetItemAttr_PreloadedItemData(struct ItemData *itemData, u32 attr) {
    switch (attr) {
    case ITEMATTR_PRICE:
        return itemData->price;
    case ITEMATTR_HOLD_EFFECT:
        return itemData->holdEffect;
    case ITEMATTR_HOLD_EFFECT_PARAM:
        return itemData->holdEffectParam;
    case ITEMATTR_PREVENT_TOSS:
        return itemData->prevent_toss;
    case ITEMATTR_SELECTABLE:
        return itemData->selectable;
    case ITEMATTR_POCKET:
        return itemData->pocket;
    case ITEMATTR_UNKA:
        return itemData->unkA;
    case ITEMATTR_UNKB:
        return itemData->unkB;
    case ITEMATTR_UNK4:
        return itemData->unk4;
    case ITEMATTR_UNK5:
        return itemData->unk5;
    case ITEMATTR_UNK6:
        return itemData->unk6;
    case ITEMATTR_NATURAL_GIFT_POWER:
        return itemData->naturalGiftPower;
    case ITEMATTR_NATURAL_GIFT_TYPE:
        return itemData->naturalGiftType;
    case ITEMATTR_UNK8_B:
        return itemData->unk8_B;
    case ITEMATTR_PARTY_USE:
        return itemData->partyUse;
    default:
        switch (itemData->partyUse) {
        case 0:
            return itemData->partyUseParam.flat;
        case 1:
            return GetItemAttrSub(&itemData->partyUseParam.sub, attr);
        default:
            return 0;
        }
    }
}

u32 GetItemAttrSub(struct ItemPartyUseParam *sub, u32 attr) {
    switch (attr) {
    case ITEMATTR_SLP_HEAL:
        return sub->slp_heal;
    case ITEMATTR_PSN_HEAL:
        return sub->psn_heal;
    case ITEMATTR_BRN_HEAL:
        return sub->brn_heal;
    case ITEMATTR_FRZ_HEAL:
        return sub->frz_heal;
    case ITEMATTR_PRZ_HEAL:
        return sub->prz_heal;
    case ITEMATTR_CFS_HEAL:
        return sub->cfs_heal;
    case ITEMATTR_INF_HEAL:
        return sub->inf_heal;
    case ITEMATTR_GUARD_SPEC:
        return sub->guard_spec;
    case ITEMATTR_REVIVE:
        return sub->revive;
    case ITEMATTR_REVIVE_ALL:
        return sub->revive_all;
    case ITEMATTR_LEVEL_UP:
        return sub->level_up;
    case ITEMATTR_EVOLVE:
        return sub->evolve;
    case ITEMATTR_ATK_STAGES:
        return sub->atk_stages;
    case ITEMATTR_DEF_STAGES:
        return sub->def_stages;
    case ITEMATTR_SPATK_STAGES:
        return sub->spatk_stages;
    case ITEMATTR_SPDEF_STAGES:
        return sub->spdef_stages;
    case ITEMATTR_SPEED_STAGES:
        return sub->speed_stages;
    case ITEMATTR_ACCURACY_STAGES:
        return sub->accuracy_stages;
    case ITEMATTR_CRITRATE_STAGES:
        return sub->critrate_stages;
    case ITEMATTR_PP_UP:
        return sub->pp_up;
    case ITEMATTR_PP_MAX:
        return sub->pp_max;
    case ITEMATTR_PP_RESTORE:
        return sub->pp_restore;
    case ITEMATTR_PP_RESTORE_ALL:
        return sub->pp_restore_all;
    case ITEMATTR_HP_RESTORE:
        return sub->hp_restore;
    case ITEMATTR_HP_EV_UP:
        return sub->hp_ev_up;
    case ITEMATTR_ATK_EV_UP:
        return sub->atk_ev_up;
    case ITEMATTR_DEF_EV_UP:
        return sub->def_ev_up;
    case ITEMATTR_SPEED_EV_UP:
        return sub->speed_ev_up;
    case ITEMATTR_SPATK_EV_UP:
        return sub->spatk_ev_up;
    case ITEMATTR_SPDEF_EV_UP:
        return sub->spdef_ev_up;
    case ITEMATTR_FRIENDSHIP_MOD_LO:
        return sub->friendship_mod_lo;
    case ITEMATTR_FRIENDSHIP_MOD_MED:
        return sub->friendship_mod_med;
    case ITEMATTR_FRIENDSHIP_MOD_HI:
        return sub->friendship_mod_hi;
    case ITEMATTR_HP_EV_UP_PARAM:
        return sub->hp_ev_up_param;
    case ITEMATTR_ATK_EV_UP_PARAM:
        return sub->atk_ev_up_param;
    case ITEMATTR_DEF_EV_UP_PARAM:
        return sub->def_ev_up_param;
    case ITEMATTR_SPEED_EV_UP_PARAM:
        return sub->speed_ev_up_param;
    case ITEMATTR_SPATK_EV_UP_PARAM:
        return sub->spatk_ev_up_param;
    case ITEMATTR_SPDEF_EV_UP_PARAM:
        return sub->spdef_ev_up_param;
    case ITEMATTR_HP_RESTORE_PARAM:
        return sub->hp_restore_param;
    case ITEMATTR_PP_RESTORE_PARAM:
        return sub->pp_restore_param;
    case ITEMATTR_FRIENDSHIP_MOD_LO_PARAM:
        return sub->friendship_mod_lo_param;
    case ITEMATTR_FRIENDSHIP_MOD_MED_PARAM:
        return sub->friendship_mod_med_param;
    case ITEMATTR_FRIENDSHIP_MOD_HI_PARAM:
        return sub->friendship_mod_hi_param;
    default:
        return 0;
    }
}

u16 TMHMGetMove(u16 a0) {
    if (a0 < ITEM_TM01 || a0 > ITEM_HM08) {
        return MOVE_NONE;
    }
    a0 -= ITEM_TM01;
    return sTMHMMoves[a0];
}

BOOL MoveIsHM(u16 a0) {
    u8 i;
    for (i = 0; i < 8; i++) {
        if (a0 == sTMHMMoves[i + NUM_TMS]) {
            return TRUE;
        }
    }

    return FALSE;
}

u8 ItemToTMHMId(u16 a0) {
    if (a0 < ITEM_TM01 || a0 > ITEM_HM08) {
        return 0;
    }
    return (u8)(a0 - ITEM_TM01);
}

BOOL ItemIdIsMail(u16 a0) {
    u32 i;
    for (i = 0; i < 12; i++) {
        if (a0 == sMailIdxs[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 ItemToMailId(u16 a0) {
    u32 i;
    for (i = 0; i < 12; i++) {
        if (a0 == sMailIdxs[i]) {
            return (u8)i;
        }
    }
    return 0;
}

u16 MailToItemId(u8 i) {
    if (i >= 12) {
        return 0;
    }
    return sMailIdxs[i];
}

BOOL ItemIdIsBerry(u16 a0) {
    u32 i;
    for (i = 0; i < 64; i++) {
        if (a0 == sBerryIdxs[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 ItemToBerryId(u16 item_id) {
    if (item_id < FIRST_BERRY_IDX) {
        return 0xFF;
    }
    return (u8)(item_id - FIRST_BERRY_IDX);
}

u16 BerryToItemId(u8 a0) {
    if (a0 >= NUM_BERRIES) {
        return 0xFFFF;
    }
    return sBerryIdxs[a0];
}

u8 ItemIsBitter(u16 item_id) {
    return item_id == ITEM_ENERGYPOWDER || item_id == ITEM_ENERGY_ROOT || item_id == ITEM_HEAL_POWDER || item_id == ITEM_REVIVAL_HERB;
}

struct ItemData *LoadAllItemData(enum HeapID heapID) {
    return AllocAndReadFromNarcMemberByIdPair(NARC_ITEMTOOL_ITEMDATA_ITEM_DATA, 0, heapID, 0, sizeof(struct ItemData) * GetItemIndexMapping(ITEM_SECRETPOTION, 0));
}

struct ItemData *GetItemDataPtrFromArray(struct ItemData *a0, u16 item_id) {
    return a0 + item_id;
}
