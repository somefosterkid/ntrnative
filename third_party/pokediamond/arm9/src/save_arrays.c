#include "global.h"

#include "bag.h"
#include "daycare.h"
#include "easy_chat.h"
#include "hall_of_fame.h"
#include "party.h"
#include "player_data.h"
#include "pokedex.h"
#include "pokemon_storage_system.h"
#include "poketch.h"
#include "sav_chatot.h"
#include "save.h"
#include "save_system_info.h"
#include "save_vars_flags.h"
#include "seal.h"
#include "unk_02024E64.h"
#include "unk_020254B8.h"
#include "unk_020286F8.h"
#include "unk_0202A1E0.h"

extern u32 sub_0202AC20(void);
extern u32 FieldOverworldState_Size(void);
extern u32 FieldOverworldSave_Size(void);
extern u32 Underground_SaveSize(void);
extern u32 BattleRegulation_SaveSize(void);
extern u32 ImageClips_SaveSize(void);
extern u32 PoffinCase_SaveSize(void);
extern u32 Journal_SaveSize(void);
extern u32 TrainerCaseSaveData_Size(void);
extern u32 Save_GameStats_sizeof(void);
extern u32 Save_Chatot_sizeof(void);
extern u32 sub_0202A8F4(void);
extern u32 sub_0202A924(void);
extern u32 sub_0202ABC8(void);
extern u32 TVBroadcast_SaveSize(void);
extern u32 Rankings_SaveSize(void);
extern u32 sub_020281E0(void);
extern u32 WiFiHistory_SaveSize(void);
extern u32 MigratedPokemon_SaveSize(void);
extern u32 sub_0202C0E0(void);
extern void MysteryGift_TryGetPgt(void *);
extern void FieldOverworldState_Init(void *);
extern void FieldOverworldSave_Init(void *);
extern void Underground_Init(void *);
extern void RegulationBattles_Init(void *);
extern void ImageClips_Init(void *);
extern void PoffinCase_Init(void *);
extern void Journal_Init10(void *);
extern void TrainerCaseSaveData_Init(void *);
extern void Save_GameStats_Init(void *);
extern void sub_0202A8F8(void *);
extern void SpecialEncounter_Init(void *);
extern void sub_0202ABCC(void *);
extern void TVBroadcast_Init(void *);
extern void Rankings_Init(void *);
extern void WiFiList_Init(void *);
extern void WiFiHistory_Init(void *);
extern void PalParkTransfer_Init(void *);
extern void sub_0202C0E4(void *);

const struct SaveChunkHeader UNK_020EE6E0[] = {
    { 0, 0, (SAVSIZEFN)Save_HOF_sizeof, (SAVINITFN)Save_HOF_Init },
    { 0, 0, (SAVSIZEFN)sub_0202AC20,    (SAVINITFN)MysteryGift_TryGetPgt  }
};

const struct SaveChunkHeader UNK_020EE700[] = {
    { 0,  0, (SAVSIZEFN)Save_SysInfo_sizeof,    (SAVINITFN)Save_SysInfo_Init    },
    { 0,  0, (SAVSIZEFN)Save_PlayerData_sizeof, (SAVINITFN)Save_PlayerData_Init },
    { 0,  0, (SAVSIZEFN)SaveArray_Party_sizeof, (SAVINITFN)SaveArray_Party_Init },
    { 0,  0, (SAVSIZEFN)Save_Bag_sizeof,        (SAVINITFN)Save_Bag_Init        },
    { 0,  0, (SAVSIZEFN)Save_VarsFlags_sizeof,  (SAVINITFN)Save_VarsFlags_Init  },
    { 0,  0, (SAVSIZEFN)Save_Poketch_sizeof,    (SAVINITFN)Save_Poketch_Init    },
    { 0,  0, (SAVSIZEFN)FieldOverworldState_Size,           (SAVINITFN)FieldOverworldState_Init         },
    { 0,  0, (SAVSIZEFN)Save_Pokedex_sizeof,    (SAVINITFN)Save_Pokedex_Init    },
    { 0,  0, (SAVSIZEFN)Save_Daycare_sizeof,    (SAVINITFN)Save_Daycare_Init    },
    { 0,  0, (SAVSIZEFN)sub_020254B8,           (SAVINITFN)sub_020254CC         },
    { 0, 0, (SAVSIZEFN)sub_02024E64,           (SAVINITFN)sub_02024E6C         },
    { 0, 0, (SAVSIZEFN)FieldOverworldSave_Size,           (SAVINITFN)FieldOverworldSave_Init         },
    { 0, 0, (SAVSIZEFN)Underground_SaveSize,           (SAVINITFN)Underground_Init         },
    { 0, 0, (SAVSIZEFN)BattleRegulation_SaveSize,           (SAVINITFN)RegulationBattles_Init         },
    { 0, 0, (SAVSIZEFN)ImageClips_SaveSize,           (SAVINITFN)ImageClips_Init         },
    { 0, 0, (SAVSIZEFN)Save_Mailbox_sizeof,    (SAVINITFN)Save_Mailbox_Init    },
    { 0, 0, (SAVSIZEFN)PoffinCase_SaveSize,           (SAVINITFN)PoffinCase_Init         },
    { 0, 0, (SAVSIZEFN)sub_020286F8,           (SAVINITFN)sub_02028724         },
    { 0, 0, (SAVSIZEFN)Journal_SaveSize,           (SAVINITFN)Journal_Init10         },
    { 0, 0, (SAVSIZEFN)TrainerCaseSaveData_Size,           (SAVINITFN)TrainerCaseSaveData_Init         },
    { 0, 0, (SAVSIZEFN)Save_GameStats_sizeof,  (SAVINITFN)Save_GameStats_Init  },
    { 0, 0, (SAVSIZEFN)Save_SealCase_sizeof,   (SAVINITFN)Save_SealCase_Init   },
    { 0, 0, (SAVSIZEFN)Save_Chatot_sizeof,     (SAVINITFN)Save_Chatot_Init     },
    { 0, 0, (SAVSIZEFN)SaveStruct23_sizeof,    (SAVINITFN)SaveStruct23_Init    },
    { 0, 0, (SAVSIZEFN)sub_0202A8F4,           (SAVINITFN)sub_0202A8F8         },
    { 0, 0, (SAVSIZEFN)sub_0202A924,           (SAVINITFN)SpecialEncounter_Init         },
    { 0, 0, (SAVSIZEFN)sub_0202ABC8,           (SAVINITFN)sub_0202ABCC         },
    { 0, 0, (SAVSIZEFN)TVBroadcast_SaveSize,           (SAVINITFN)TVBroadcast_Init         },
    { 0, 0, (SAVSIZEFN)Rankings_SaveSize,           (SAVINITFN)Rankings_Init         },
    { 0, 0, (SAVSIZEFN)sub_020281E0,           (SAVINITFN)WiFiList_Init         },
    { 0, 0, (SAVSIZEFN)WiFiHistory_SaveSize,           (SAVINITFN)WiFiHistory_Init         },
    { 0, 0, (SAVSIZEFN)sub_0202AC20,           (SAVINITFN)MysteryGift_TryGetPgt         },
    { 0, 0, (SAVSIZEFN)MigratedPokemon_SaveSize,           (SAVINITFN)PalParkTransfer_Init         },
    { 0, 0, (SAVSIZEFN)sub_0202C0E0,           (SAVINITFN)sub_0202C0E4         },
    { 0, 0, (SAVSIZEFN)Save_EasyChat_sizeof,   (SAVINITFN)Save_EasyChat_Init   },
    { 0, 0, (SAVSIZEFN)PCStorage_sizeof,       (SAVINITFN)PCStorage_Init       },
};

const int UNK_020EE6D8 = NELEMS(UNK_020EE6E0);
const int UNK_020EE6DC = NELEMS(UNK_020EE700);
