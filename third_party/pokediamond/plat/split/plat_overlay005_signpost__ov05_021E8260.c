#include "overlay005/signpost.h"

#include <nitro.h>
#include <string.h>

#include "generated/signpost_commands.h"

#include "field/field_system.h"

#include "bg_window.h"
#include "field_message.h"
#include "heap.h"

void Signpost_Draw(FieldSystem *fieldSystem);
void Signpost_Remove(FieldSystem *fieldSystem);
BOOL Signpost_ScrollIn(FieldSystem *fieldSystem);
BOOL Signpost_ScrollOut(FieldSystem *fieldSystem);

void *Signpost_Init(enum HeapID heapID);

void Signpost_Free(Signpost *signpost);

void Signpost_SetTypeAndNARCMemberIdx(Signpost *signpost, u16 type, u16 NARCMemberIdx);

void Signpost_SetCommand(Signpost *signpost, u8 command);

Window *Signpost_GetWindow(Signpost *signpost);

u8 Signpost_GetType(Signpost *signpost);

BOOL Signpost_IsDone(Signpost *signpost);

void Signpost_DoCurrentCommand(FieldSystem *fieldSystem);

void Signpost_DoCommand(FieldSystem *fieldSystem, u8 command);

void Signpost_Draw(FieldSystem *fieldSystem);

void Signpost_Remove(FieldSystem *fieldSystem);

BOOL Signpost_ScrollIn(FieldSystem *fieldSystem)
{
    int offset = Bg_GetYOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3);

    if (offset == 0) {
        return TRUE;
    }

    if (!(offset > -48 && offset < 0)) {
        Bg_SetOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SET_Y, -48);
    }

    Bg_SetOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_ADD_Y, 16);

    return FALSE;
}

BOOL Signpost_ScrollOut(FieldSystem *fieldSystem)
{
    int offset = Bg_GetYOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3);

    if (offset == -48) {
        Bg_FillTilemapRect(fieldSystem->bgConfig, BG_LAYER_MAIN_3, 0, 0, 18, 32, 6, 16);
        Bg_CopyTilemapBufferToVRAM(fieldSystem->bgConfig, 3);
        Bg_SetOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SET_Y, 0);
        return TRUE;
    }

    if (!(offset > -48 && offset < 0)) {
        Bg_SetOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SET_Y, 0);
    }

    Bg_SetOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SUB_Y, 16);

    return FALSE;
}
