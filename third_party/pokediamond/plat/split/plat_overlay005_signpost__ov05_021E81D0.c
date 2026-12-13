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
static BOOL Signpost_ScrollIn(FieldSystem *fieldSystem);
static BOOL Signpost_ScrollOut(FieldSystem *fieldSystem);

void *Signpost_Init(enum HeapID heapID);

void Signpost_Free(Signpost *signpost);

void Signpost_SetTypeAndNARCMemberIdx(Signpost *signpost, u16 type, u16 NARCMemberIdx);

void Signpost_SetCommand(Signpost *signpost, u8 command);

Window *Signpost_GetWindow(Signpost *signpost);

u8 Signpost_GetType(Signpost *signpost);

BOOL Signpost_IsDone(Signpost *signpost);

void Signpost_DoCurrentCommand(FieldSystem *fieldSystem);

void Signpost_DoCommand(FieldSystem *fieldSystem, u8 command);

void Signpost_Draw(FieldSystem *fieldSystem)
{
    Bg_SetOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SET_Y, -48);

    if (fieldSystem->signpost->active == FALSE) {
        FieldMessage_AddSignpostWindow(fieldSystem->bgConfig, &fieldSystem->signpost->window, fieldSystem->signpost->type, BG_LAYER_MAIN_3);
        fieldSystem->signpost->active = TRUE;
    }

    FieldMessage_LoadAndDrawSignpost(&fieldSystem->signpost->window, fieldSystem->signpost->type, fieldSystem->signpost->NARCMemberIdx);
}

void Signpost_Remove(FieldSystem *fieldSystem)
{
    if (fieldSystem->signpost->active == FALSE) {
        return;
    }

    Window_Remove(&fieldSystem->signpost->window);
    Bg_FillTilemapRect(fieldSystem->bgConfig, BG_LAYER_MAIN_3, 0, 0, 18, 32, 6, 16);
    Bg_CopyTilemapBufferToVRAM(fieldSystem->bgConfig, 3);
    Bg_SetOffset(fieldSystem->bgConfig, BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SET_Y, 0);

    fieldSystem->signpost->active = FALSE;
}

BOOL Signpost_ScrollIn(FieldSystem *fieldSystem);

BOOL Signpost_ScrollOut(FieldSystem *fieldSystem);
