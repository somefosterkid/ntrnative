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

void *Signpost_Init(enum HeapID heapID)
{
    void *signpost = Heap_Alloc(heapID, sizeof(Signpost));

    memset(signpost, 0, sizeof(Signpost));
    return signpost;
}

void Signpost_Free(Signpost *signpost)
{
    if (signpost->active != FALSE) {
        Window_Remove(&signpost->window);
    }

    Heap_Free(signpost);
}

void Signpost_SetTypeAndNARCMemberIdx(Signpost *signpost, u16 type, u16 NARCMemberIdx)
{
    signpost->type = type;
    signpost->NARCMemberIdx = NARCMemberIdx;
}

void Signpost_SetCommand(Signpost *signpost, u8 command)
{
    signpost->command = command;
}

Window *Signpost_GetWindow(Signpost *signpost)
{
    return &signpost->window;
}

u8 Signpost_GetType(Signpost *signpost)
{
    return signpost->type;
}

BOOL Signpost_IsDone(Signpost *signpost)
{
    if (signpost->command == SIGNPOST_CMD_DO_NOTHING) {
        return TRUE;
    }

    return FALSE;
}

void Signpost_DoCurrentCommand(FieldSystem *fieldSystem)
{
    Signpost *signpost = fieldSystem->signpost;

    switch (signpost->command) {
    case SIGNPOST_CMD_DO_NOTHING:
        break;
    case SIGNPOST_CMD_DRAW:
        Signpost_Draw(fieldSystem);
        signpost->command = SIGNPOST_CMD_DO_NOTHING;
        break;
    case SIGNPOST_CMD_SCROLL_OUT:
        if (Signpost_ScrollOut(fieldSystem) == TRUE) {
            signpost->command = SIGNPOST_CMD_DO_NOTHING;
        }
        break;
    case SIGNPOST_CMD_SCROLL_IN:
        if (Signpost_ScrollIn(fieldSystem) == TRUE) {
            signpost->command = SIGNPOST_CMD_DO_NOTHING;
        }
        break;
    case SIGNPOST_CMD_REMOVE:
        Signpost_Remove(fieldSystem);
        signpost->command = SIGNPOST_CMD_DO_NOTHING;
        break;
    }
}

void Signpost_DoCommand(FieldSystem *fieldSystem, u8 command);

void Signpost_Draw(FieldSystem *fieldSystem);

void Signpost_Remove(FieldSystem *fieldSystem);

BOOL Signpost_ScrollIn(FieldSystem *fieldSystem);

BOOL Signpost_ScrollOut(FieldSystem *fieldSystem);
