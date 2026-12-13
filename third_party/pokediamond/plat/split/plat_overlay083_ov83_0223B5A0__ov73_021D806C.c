#include "pch/global_pch.h"
#define ov83_0223B784 ov73_021D7694
#define ov83_0223DB30 ov73_021D96C8
#define ov83_0223DEC4 ov73_021D9A4C
#define ov83_0223E260 ov73_021D9DA0
#define ov83_0223E34C ov73_021D9E8C
#define ov83_0223E5C0 ov73_021DA0FC
#define ov83_0223E6F8 ov73_021DA234
#define ov83_0223ED4C ov73_021DA82C
#define ov83_0223F2A8 ov73_021DAD84
#define ov83_0223F4AC ov73_021DAF88
#define ov83_0223F7A4 ov73_021DB280
#include "pch/global_pch.h"
#include "overlay083/ov83_0223B5A0.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"
#include "generated/trainer_score_events.h"

#include "struct_decls/tv_broadcast.h"
#include "struct_decls/wi_fi_list.h"

#include "applications/poffin_berry_selection.h"
#include "nintendo_wfc/main.h"
#include "overlay083/ov83_0223C958.h"
#include "overlay083/ov83_0223D150.h"
#include "overlay083/ov83_0223D4CC.h"
#include "overlay083/ov83_0223D6A8.h"
#include "overlay083/ov83_0223F7F4.h"
#include "overlay083/struct_ov83_0223B784.h"
#include "overlay083/struct_ov83_0223FCE8.h"
#include "savedata/save_table.h"

#include "bag.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "game_options.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "journal.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "poffin.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "system.h"
#include "tv_segment.h"
#include "unk_020363E8.h"
#include "unk_0203909C.h"
#include "vram_transfer.h"
#include "wifi_list.h"

typedef int (*UnkFuncPtr_ov83_0224024C)(PoffinBerrySelectionData *, UnkStruct_ov83_0223B784 *, int *);

typedef struct {
    UnkFuncPtr_ov83_0224024C unk_00;
    int unk_04;
} UnkStruct_ov83_0224024C;

int ov73_021D74F0(ApplicationManager *appMan, int *param1);
int ov73_021D758C(ApplicationManager *appMan, int *param1);
int ov83_0223B710(ApplicationManager *appMan, int *param1);
int ov73_021D806C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov73_021D769C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B920(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B950(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov73_021D785C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B9EC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223BB40(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov73_021D7AAC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov73_021D7C9C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223C24C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov73_021D7F74(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
void ov83_0223C3E8(UnkStruct_ov83_0223B784 *param0);
void ov73_021D817C(UnkStruct_ov83_0223B784 *param0);
void ov73_021D8254(UnkStruct_ov83_0223B784 *param0);
void ov73_021D82FC(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C6D4(UnkStruct_ov83_0223B784 *param0);
void ov73_021D8458(UnkStruct_ov83_0223B784 *param0);
void ov73_021D84FC(UnkStruct_ov83_0223B784 *param0);
void ov73_021D85E4(UnkStruct_ov83_0223B784 *param0);
void ov73_021D852C(UnkStruct_ov83_0223B784 *param0);
void ov73_021D856C(UnkStruct_ov83_0223B784 *param0);
BOOL ov73_021D8590(PoffinBerrySelectionData *param0, Poffin *param1, int param2);

extern const UnkStruct_ov83_0224024C Unk_ov83_0224024C[14];

void ov83_0223B5A0(void *param0);

int ov73_021D74F0(ApplicationManager *appMan, int *param1);

int ov73_021D758C(ApplicationManager *appMan, int *param1);

int ov83_0223B710(ApplicationManager *appMan, int *param1);

void ov83_0223B774(UnkStruct_ov83_0223B784 *param0, int param1);


void ov83_0223B784(UnkStruct_ov83_0223B784 *param0);

int ov73_021D769C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223B920(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223B950(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D785C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223B9EC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223BB40(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D7AAC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D7C9C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223C24C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D7F74(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D806C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2)
{
    ov83_0223DB30(&param1->unk_3C0);
    ov83_0223DEC4(&param1->unk_5B0);
    ov83_0223E260(&param1->unk_5E4);
    ov83_0223E260(&param1->unk_5F0);
    ov83_0223E260(&param1->unk_5FC);
    ov83_0223E34C(&param1->unk_608);
    ov83_0223E5C0(&param1->unk_680);
    ov83_0223E6F8(&param1->unk_6A0);
    ov83_0223ED4C(&param1->unk_6D8);
    ov83_0223F2A8(&param1->unk_AEC);
    ov83_0223F4AC(&param1->unk_B6C);
    ov83_0223F7A4(&param1->unk_1480);
    ov73_021D856C(param1);
    ov83_0223B784(param1);

    return param1->unk_0C;
}

void ov83_0223C3E8(UnkStruct_ov83_0223B784 *param0);

void ov73_021D817C(UnkStruct_ov83_0223B784 *param0);

void ov73_021D8254(UnkStruct_ov83_0223B784 *param0);

void ov73_021D82FC(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C6D4(UnkStruct_ov83_0223B784 *param0);

void ov73_021D8458(UnkStruct_ov83_0223B784 *param0);

void ov73_021D84FC(UnkStruct_ov83_0223B784 *param0);

void ov73_021D852C(UnkStruct_ov83_0223B784 *param0);

void ov73_021D856C(UnkStruct_ov83_0223B784 *param0);

BOOL ov73_021D8590(PoffinBerrySelectionData *param0, Poffin *param1, int param2);

void ov73_021D85E4(UnkStruct_ov83_0223B784 *param0);
