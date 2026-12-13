// ScriptReadAddr (script.h's port contract): the script commands 0006-0010 take a DS RAM address in the script and read, write or
// compare the byte at it. The word is read once, as the DS does, and the byte is a scratch one: the port has no DS RAM image for the
// address to point into, and a host pointer made of the DS value would fault. Reads give 0, writes land in the scratch byte.
#include <nitro.h>

struct ScriptContext;
u32 ScriptReadWord(struct ScriptContext *ctx);

static u8 sScratchByte;

u8 *ScriptReadAddr(struct ScriptContext *ctx)
{
    ScriptReadWord(ctx);
    sScratchByte = 0;
    return &sScratchByte;
}
