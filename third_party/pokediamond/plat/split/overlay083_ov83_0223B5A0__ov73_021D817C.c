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

int ov73_021D769C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D7C9C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D7F74(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

int ov73_021D806C(PoffinBerrySelectionData *param0, UnkStruct_ov83_0223B784 *param1, int *param2);

void ov73_021D817C(UnkStruct_ov83_0223B784 *param0)
{
    UnkStruct_ov83_0223FCE8 *v0 = &param0->unk_1494.unk_90[0].unk_08;
    static const u8 v1[3][7] = {
        { 1, 1, 0, 1, 0, 0, 5 },
        { 0, 1, 1, 0, 1, 0, 6 },
        { 0, 0, 1, 0, 0, 1, 8 },
    };

    ov83_0223E484(&param0->unk_608, 5, v1[v0->unk_0D][0]);
    ov83_0223E484(&param0->unk_608, 6, v1[v0->unk_0D][1]);
    ov83_0223E484(&param0->unk_608, 7, v1[v0->unk_0D][2]);
    ov83_0223E484(&param0->unk_608, 0, v1[v0->unk_0D][3]);
    ov83_0223E484(&param0->unk_608, 1, v1[v0->unk_0D][4]);
    ov83_0223E484(&param0->unk_608, 2, v1[v0->unk_0D][5]);

    if (v1[v0->unk_0D][6] != 8) {
        if (v0->unk_10 > 0) {
            ov83_0223E4E0(&param0->unk_608, v1[v0->unk_0D][6], v0->unk_10);
        } else {
            ov83_0223E484(&param0->unk_608, v1[v0->unk_0D][6], 0);
        }
    }
}

void ov73_021D8254(UnkStruct_ov83_0223B784 *param0)
{
    UnkStruct_ov83_0223FCE8 *v0 = &param0->unk_1494.unk_90[0].unk_08;

    if ((v0->unk_11 == v0->unk_0C) || (v0->unk_0A == 0) || (param0->unk_324 != 0)) {
        ov83_0223F3D0(&param0->unk_AEC, 1);
        ov83_0223F3D0(&param0->unk_AEC, 3);
        param0->unk_328 = 0;
    } else {
        if (v0->unk_11 == 0) {
            if (param0->unk_328 != 1) {
                ov83_0223F3A0(&param0->unk_AEC, 1);
                param0->unk_328 = 1;
                ov83_0223F3D0(&param0->unk_AEC, 3);
                Sound_PlayEffect(SEQ_SE_DP_NM12_2_sseq);
            }
        } else {
            if (param0->unk_328 != 2) {
                ov83_0223F3A0(&param0->unk_AEC, 3);
                param0->unk_328 = 2;
                ov83_0223F3D0(&param0->unk_AEC, 1);
                Sound_PlayEffect(SEQ_SE_DP_NM12_2_sseq);
            }
        }
    }
}

void ov73_021D82FC(UnkStruct_ov83_0223B784 *param0)
{
    UnkStruct_ov83_0223FCE8 *v0 = &param0->unk_1494.unk_90[0].unk_08;
    static const u8 v1[3] = {
        1, 3, 0
    };
    static const u8 v2[3] = {
        0, 2, 4
    };

    if ((param0->unk_328 != 0) || (param0->unk_324 != 0)) {
        ov83_0223E994(&param0->unk_6A0);
        param0->unk_330 = 0;
        param0->unk_32C = 0;
    } else {
        if (param0->unk_330 == 0) {
            if (v0->unk_13) {
                ov83_0223E994(&param0->unk_6A0);
                ov83_0223E908(&param0->unk_6A0, v1[v0->unk_0D]);
                param0->unk_330 = 1;
                param0->unk_32C = 0;
            }
        } else {
            if (ov83_0223E984(&param0->unk_6A0)) {
                param0->unk_330 = 0;
            }
        }

        if (param0->unk_32C == 0) {
            if (v0->unk_12) {
                ov83_0223E994(&param0->unk_6A0);
                ov83_0223E908(&param0->unk_6A0, v2[v0->unk_0D]);
                param0->unk_32C = 1;
                param0->unk_330 = 0;
            }
        } else {
            if (ov83_0223E984(&param0->unk_6A0)) {
                param0->unk_32C = 0;
            }
        }
    }
}

void ov73_021D8458(UnkStruct_ov83_0223B784 *param0);

void ov73_021D84FC(UnkStruct_ov83_0223B784 *param0);

void ov73_021D85E4(UnkStruct_ov83_0223B784 *param0);
