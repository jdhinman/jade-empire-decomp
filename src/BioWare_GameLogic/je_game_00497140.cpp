// Function: je_game_00497140
// Address:  0x00497140 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:07:31.965Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497140
/*
 * Notes:
 * BioWare_GameLogic.cpp script command handler (VA 0x00497140, 178 bytes, __stdcall/callee-cleanup ret 0x8 with two unused 32-bit parameters typical of NWScript virtual machine command dispatchers for commandId and paramCount). Purpose: drains three arguments from the active script virtual machine stack—first a 12-byte managed string object via StackPopString (je_crt_00694af0), followed by two 32-bit scalar values via StackPopInt (je_crt_006948f0)—and returns 0 without side effects, matching a release-build no-op or stripped debug/telemetry script command. Struct layout and offsets: reads the global application manager pointer and loads the VirtualMachine instance pointer from offset +0x9c into esi; the 0x14-byte local frame holds firstArg at [esp+0x4], secondArg at [esp+0x8], and the 12-byte ScriptString (constructed by je_crt_00653480, destroyed by je_render_005a1a50) at [esp+0xc]. ABI and codegen rationale: fetching the VM pointer prior to declaring ScriptString forces MSVC 2003 (/O2 /EHsc) to dereference the global before invoking the constructor, while three sequential early-return checks returning -100 (0xffffff9c, VM stack underflow error) produce exact EH state transitions (0 on entry, -1 before destructor) and tail-merged epilogues. Edge cases: any failed stack pop immediately unwinds the EH state to -1, invokes the ScriptString destructor to avoid leaks, and returns -100; when all three pops succeed, the destructor runs and the function returns 0.
 */

#include "je_common.h"

struct ScriptString {
    char *m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    ScriptString();
    ~ScriptString();
};

struct VirtualMachine {
    int32_t StackPopString(ScriptString *outValue);
    int32_t StackPopInt(int32_t *outValue);
};

struct AppManager {
    uint8_t m_pad00[0x9c];
    VirtualMachine *m_pVirtualMachine;
};

extern AppManager *g_pAppManager;

int32_t __stdcall sub_00497140(int32_t commandId, int32_t paramCount) {
    VirtualMachine *vm = g_pAppManager->m_pVirtualMachine;
    ScriptString text;
    if (!vm->StackPopString(&text)) {
        return -100;
    }
    int32_t firstArg;
    if (!vm->StackPopInt(&firstArg)) {
        return -100;
    }
    int32_t secondArg;
    if (!vm->StackPopInt(&secondArg)) {
        return -100;
    }
    return 0;
}
