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

int ov83_0223B5B0(ApplicationManager *appMan, int *param1);
int ov83_0223B65C(ApplicationManager *appMan, int *param1);
int ov83_0223B710(ApplicationManager *appMan, int *param1);
int ov83_0223C344(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B78C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B920(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B950(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B964(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223B9EC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223BB40(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223BCEC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223BF74(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223C24C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
int ov83_0223C258(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);
void ov83_0223C3E8(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C480(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C558(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C600(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C6D4(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C758(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C7FC(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C90C(UnkStruct_ov83_0223B784 *param0);
void ov83_0223C82C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1);
void ov83_0223C87C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1);
BOOL ov83_0223C8B0(PoffinBerrySelectionData *param0, Poffin *param1, int param2);

extern const UnkStruct_ov83_0224024C Unk_ov83_0224024C[14];

void ov83_0223B5A0(void *param0)
{
    PoffinBerrySelectionData *v0 = (PoffinBerrySelectionData *)param0;
    UnkStruct_ov83_0223B784 *v1 = v0->buffer;

    ov83_0223CBFC(v1);
    VramTransfer_Process();
}

int ov83_0223B5B0(ApplicationManager *appMan, int *param1);

int ov83_0223B65C(ApplicationManager *appMan, int *param1);

int ov83_0223B710(ApplicationManager *appMan, int *param1);

void ov83_0223B774(UnkStruct_ov83_0223B784 *param0, int param1);

void ov83_0223B77C(UnkStruct_ov83_0223B784 *param0, int param1);

void ov83_0223B784(UnkStruct_ov83_0223B784 *param0);

int ov83_0223B78C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223B920(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223B950(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223B964(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223B9EC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223BB40(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223BCEC(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223BF74(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223C24C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223C258(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov83_0223C344(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

void ov83_0223C3E8(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C480(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C558(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C600(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C6D4(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C758(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C7FC(UnkStruct_ov83_0223B784 *param0);

void ov83_0223C82C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1);

void ov83_0223C87C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1);

BOOL ov83_0223C8B0(PoffinBerrySelectionData *param0, Poffin *param1, int param2);

void ov83_0223C90C(UnkStruct_ov83_0223B784 *param0);
