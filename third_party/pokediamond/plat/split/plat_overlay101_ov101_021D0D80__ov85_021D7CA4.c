#include "overlay101/ov101_021D0D80.h"

#include <nitro.h>
#include <string.h>

#include "generated/game_records.h"

#include "struct_defs/struct_0203E348.h"

#include "overlay101/ov101_021D1A28.h"
#include "overlay101/ov101_021D59AC.h"
#include "overlay101/ov101_021D7E48.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D148C.h"
#include "overlay101/struct_ov101_021D1894.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "enums.h"
#include "font.h"
#include "game_records.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "overworld_anim_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "vram_transfer.h"

typedef struct {
    UnkStruct_0203E348 *unk_00;
    UnkStruct_ov101_021D13C8 *unk_04;
} UnkStruct_ov101_021D0F3C;

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);
UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);
void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1098(void);
void ov101_021D10B8(BgConfig *param0);
void ov101_021D11A4(BgConfig *param0);
void ov101_021D11D0(void);
void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D150C(void);
void ov101_021D1544(void);
void ov101_021D1550(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D15A4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D15BC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1868(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D186C(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D1884(UnkStruct_ov101_021D13C8 *param0);
int ov101_021D18B4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18C0(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18E4(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D18F4(SysTask *param0, void *param1);
void ov101_021D197C(void *param0);
void ov101_021D19BC(UnkStruct_ov101_021D13C8 *param0);
void ov101_021D19D4(UnkStruct_ov101_021D13C8 *param0);
extern const WindowTemplate Unk_ov101_021D8588[1];
void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

int ov101_021D0D80(ApplicationManager *appMan, int *param1);

int ov101_021D0E40(ApplicationManager *appMan, int *param1);

int ov101_021D0EE4(ApplicationManager *appMan, int *param1);

void ov101_021D0F3C(UnkStruct_ov101_021D0F3C *param0, UnkStruct_ov101_021D13C8 *param1);

UnkStruct_ov101_021D13C8 *ov101_021D0F6C(UnkStruct_0203E348 *param0);

void ov101_021D0F94(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D0F9C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D107C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1098(void);

void ov101_021D10B8(BgConfig *param0);

void ov101_021D11A4(BgConfig *param0);

void ov101_021D11D0(void);

void ov101_021D121C(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D13C8(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D1458(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D148C(UnkStruct_ov101_021D13C8 *param0, u32 param1);

void ov101_021D14E4(UnkStruct_ov101_021D13C8 *param0);

void ov101_021D150C(void);

void ov101_021D1544(void)
{
    CharTransfer_Free();
    PlttTransfer_Free();
}

void ov101_021D1550(UnkStruct_ov101_021D13C8 *param0)
{
    NNS_G2dInitOamManagerModule();

    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, 79);
    param0->unk_450 = ov101_021D7E48(HEAP_ID_79, 64, 32, 64, 16, 64, 32, 11, 8, 11, 11);
    ov101_021D15BC(param0);
}

void ov101_021D15A4(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D1868(param0);
    ov101_021D7FB4(param0->unk_450);
    RenderOam_Free();
}

void ov101_021D15BC(UnkStruct_ov101_021D13C8 *param0)
{
    ov101_021D80E4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DMAIN, param0->unk_438, 11, 0);
    ov101_021D80E4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DMAIN, param0->unk_438, 21, 1);
    ov101_021D80E4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DSUB, param0->unk_438, 68, 6);
    ov101_021D80E4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DSUB, param0->unk_438, 71, 7);
    ov101_021D80E4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DSUB, param0->unk_438, 64, 8);
    ov101_021D80E4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DSUB, param0->unk_438, 60, 9);

    ov101_021D81B4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DBOTH, param0->unk_438, 10, 0);
    ov101_021D81B4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DMAIN, param0->unk_438, 20, 1);
    ov101_021D81B4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DSUB, param0->unk_438, 67, 6);
    ov101_021D81B4(param0->unk_450, NNS_G2D_VRAM_TYPE_2DSUB, param0->unk_438, 63, 7);

    ov101_021D8288(param0->unk_450, param0->unk_438, 12, 0);
    ov101_021D8288(param0->unk_450, param0->unk_438, 22, 1);
    ov101_021D8288(param0->unk_450, param0->unk_438, 69, 6);
    ov101_021D8288(param0->unk_450, param0->unk_438, 72, 7);
    ov101_021D8288(param0->unk_450, param0->unk_438, 65, 8);
    ov101_021D8288(param0->unk_450, param0->unk_438, 61, 9);

    ov101_021D82F0(param0->unk_450, param0->unk_438, 13, 0);
    ov101_021D82F0(param0->unk_450, param0->unk_438, 23, 1);
    ov101_021D82F0(param0->unk_450, param0->unk_438, 70, 6);
    ov101_021D82F0(param0->unk_450, param0->unk_438, 73, 7);
    ov101_021D82F0(param0->unk_450, param0->unk_438, 66, 8);
    ov101_021D82F0(param0->unk_450, param0->unk_438, 62, 9);

    ov101_021D814C(param0->unk_450, 0);
    ov101_021D814C(param0->unk_450, 1);
    ov101_021D814C(param0->unk_450, 6);
    ov101_021D814C(param0->unk_450, 7);
    ov101_021D814C(param0->unk_450, 8);
    ov101_021D814C(param0->unk_450, 9);
    ov101_021D8180(param0->unk_450, 0);
    ov101_021D8180(param0->unk_450, 1);
    ov101_021D8180(param0->unk_450, 6);
    ov101_021D8180(param0->unk_450, 7);
    ov101_021D8180(param0->unk_450, 8);
    ov101_021D8180(param0->unk_450, 9);

    ov101_021D8220(param0->unk_450, 0);
    ov101_021D8220(param0->unk_450, 1);
    ov101_021D8220(param0->unk_450, 6);
    ov101_021D8220(param0->unk_450, 7);
    ov101_021D8254(param0->unk_450, 0);
    ov101_021D8254(param0->unk_450, 1);
    ov101_021D8254(param0->unk_450, 6);
    ov101_021D8254(param0->unk_450, 7);
}

void ov101_021D1868(UnkStruct_ov101_021D13C8 *param0)
{
    return;
}

void ov101_021D186C(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_44C = OverworldAnimManagerList_New(HEAP_ID_79, 128);
}

void ov101_021D1884(UnkStruct_ov101_021D13C8 *param0)
{
    OverworldAnimManagerList_FinishAndFree(param0->unk_44C);
}

void ov101_021D1894(UnkStruct_ov101_021D13C8 *param0, UnkEnum_ov101_021D1894 param1)
{
    UnkStruct_ov101_021D1894 *v0 = &param0->unk_424;

    if ((v0->unk_08 == param1) || (v0->unk_0C == param1)) {
        return;
    }

    v0->unk_0C = param1;
    v0->unk_00 = 1;
    v0->unk_04 = 1;
}

int ov101_021D18B4(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D1894 *v0 = &param0->unk_424;
    return v0->unk_04;
}

void ov101_021D18C0(UnkStruct_ov101_021D13C8 *param0)
{
    UnkStruct_ov101_021D1894 *v0 = &param0->unk_424;

    v0->unk_08 = UnkEnum_ov101_021D1894_00;
    v0->unk_0C = UnkEnum_ov101_021D1894_03;
    v0->unk_10 = SysTask_Start(ov101_021D18F4, param0, 144);
}

void ov101_021D18E4(UnkStruct_ov101_021D13C8 *param0)
{
    SysTask_Done(param0->unk_424.unk_10);
}

void ov101_021D18F4(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D13C8 *v0 = param1;
    UnkStruct_ov101_021D1894 *v1 = &v0->unk_424;

    switch (v1->unk_00) {
    case 0:
        break;
    case 1:
        switch (v1->unk_08) {
        case UnkEnum_ov101_021D1894_00:
            Sound_SetBGMPlayerPaused(PLAYER_FIELD, TRUE);
            break;
        case UnkEnum_ov101_021D1894_01:
            Sound_StopBGM(SEQ_SLOT_ATARI_sseq, 0);
            break;
        case UnkEnum_ov101_021D1894_02:
            Sound_StopBGM(SEQ_SLOT_OOATARI_sseq, 0);
            break;
        }

        v1->unk_00++;
        break;
    case 2:
        switch (v1->unk_0C) {
        case UnkEnum_ov101_021D1894_00:
            Sound_SetBGMPlayerPaused(PLAYER_FIELD, FALSE);
            break;
        case UnkEnum_ov101_021D1894_01:
            Sound_PlayBasicBGM(SEQ_SLOT_ATARI_sseq);
            break;
        case UnkEnum_ov101_021D1894_02:
            Sound_PlayBasicBGM(SEQ_SLOT_OOATARI_sseq);
            break;
        }

        v1->unk_08 = v1->unk_0C;
        v1->unk_0C = UnkEnum_ov101_021D1894_03;
        v1->unk_04 = 0;
        v1->unk_00 = 0;
    }
}

void ov101_021D197C(void *param0)
{
    UnkStruct_ov101_021D13C8 *v0 = param0;

    VramTransfer_Process();
    RenderOam_Transfer();
    Bg_RunScheduledUpdates(v0->unk_43C);
}

void *ov101_021D1998(u32 param0)
{
    void *v0 = Heap_Alloc(HEAP_ID_79, param0);

    GF_ASSERT(v0 != NULL);
    memset(v0, 0, param0);

    return v0;
}

void ov101_021D19BC(UnkStruct_ov101_021D13C8 *param0)
{
    param0->unk_438 = NARC_ctor(NARC_INDEX_DATA__SLOT, HEAP_ID_79);
}

void ov101_021D19D4(UnkStruct_ov101_021D13C8 *param0)
{
    NARC_dtor(param0->unk_438);
}

void *ov101_021D19E4(UnkStruct_ov101_021D13C8 *param0, u32 param1, int param2)
{
    void *v0;
    u32 v1 = NARC_GetMemberSize(param0->unk_438, param1);

    if (param2 == 1) {
        v0 = Heap_Alloc(HEAP_ID_79, v1);
    } else {
        v0 = Heap_AllocAtEnd(HEAP_ID_79, v1);
    }

    GF_ASSERT(v0 != NULL);
    NARC_ReadWholeMember(param0->unk_438, param1, v0);

    return v0;
}

extern const WindowTemplate Unk_ov101_021D8588[1];
