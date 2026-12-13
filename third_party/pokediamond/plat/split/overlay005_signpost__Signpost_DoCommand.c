#include "overlay005/signpost.h"
#include <nitro.h>
#include <string.h>
#include "generated/signpost_commands.h"
#include "field/field_system.h"
#include "bg_window.h"
#include "field_message.h"
#include "heap.h"


void Signpost_DoCommand(FieldSystem *fieldSystem, u8 command)
{
    Signpost_SetCommand(fieldSystem->signpost, command);
    Signpost_DoCurrentCommand(fieldSystem);
}
