// Function: je_game_0048bf50
// Address:  0x0048bf50 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T03:51:19.248Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048bf50
/*
 * Notes:
 * ScriptCmdImplementer::sub_0048bf50 is the VM handler for an animation script opcode. Calling convention is stdcall with two stack arguments, commandId and paramCount, and ret 8. Neither argument is read. The operands come off the live script stack at g_pScriptRuntime->m_pStack (ScriptRuntime +0x9c). It pops two ints and then an object id. Each Pop returns nonzero on success. If either int pop fails, or the object pop fails, the function returns -100 (0xFFFFFF9C), which is the usual short-stack / bad-parameter code, and it does not allocate. On success it operator-news a 0x2C-byte AnimCommand constructed as (mode 1, first int, second int, target object id), calls Execute on it, and returns 0. The two ints and the object id are the only payload. commandId and paramCount are caller bookkeeping from the opcode dispatcher and can be ignored by a mod that replaces the command. A -100 return means the script stack was short; a 0 return means the animation command was constructed and Execute was called. The object id is a game object reference popped as a uint32, not a pointer.
 */

#include "je_common.h"

struct ScriptStack {
    int32_t PopInt(int32_t* outValue);
    int32_t PopObject(uint32_t* outValue);
};

struct ScriptRuntime {
    uint8_t m_pad00[0x9c];
    ScriptStack* m_pStack;
};

extern ScriptRuntime* g_pScriptRuntime;

struct AnimCommand {
    uint8_t m_data[0x2c];
    AnimCommand(int32_t mode, int32_t firstArg, int32_t secondArg, uint32_t targetId);
    void Execute();
};

struct ScriptCmdImplementer {
    int32_t sub_0048bf50(int32_t commandId, int32_t paramCount);
};

int32_t ScriptCmdImplementer::sub_0048bf50(int32_t commandId, int32_t paramCount) {
    ScriptStack* stack = g_pScriptRuntime->m_pStack;
    int32_t firstArg;
    int32_t secondArg;
    uint32_t targetId;

    if (!stack->PopInt(&firstArg))
        return -100;
    if (!stack->PopInt(&secondArg))
        return -100;
    if (!stack->PopObject(&targetId))
        return -100;

    AnimCommand* cmd = new AnimCommand(1, firstArg, secondArg, targetId);
    cmd->Execute();
    return 0;
}
