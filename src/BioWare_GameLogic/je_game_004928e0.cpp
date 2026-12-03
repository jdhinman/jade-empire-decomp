// Function: je_game_004928e0
// Address:  0x004928e0 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:47.341Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004928e0
/*
 * Notes:
 * Script command handler in BioWare_GameLogic.cpp (sub_004928e0 / je_game_004928e0) following the BioWare NWScript virtual machine command signature taking two unused 32-bit stack arguments (commandId, paramCount) with callee stack cleanup (ret 0x8). On entry, it installs a standard MSVC /EHsc SEH frame (fs:0x0) with a 0x10-byte local frame containing a 4-byte integer at [esp+0x4] and a 12-byte RAII string/resource object (ScriptString, ctor je_crt_00653480, dtor je_render_005a1a50) at [esp+0x8]. It caches the virtual machine pointer from global context offset +0x9c in esi before constructing the local ScriptString, then pops the string argument via je_crt_00694af0 and the 32-bit integer argument via je_crt_006948f0. Using separate early-return checks ensures MSVC emits the failure path (destroying ScriptString with SEH state -1 and returning -100 / 0xffffff9c) before the success path. On success, storing the target subsystem pointer from global context offset +0xa0 in a local before invoking je_crt_00429960(&text, value) matches the exact eax/edx/ecx load and push schedule, after which ScriptString is destroyed and 0 is returned. Edge cases: either failed VM stack pop aborts cleanly without invoking the subsystem; g_pContext and its +0x9c/+0xa0 pointers are assumed non-null.
 */

#include "je_common.h"

struct ScriptString {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    ScriptString();
    ~ScriptString();
};

struct VirtualMachine {
    int32_t PopString(ScriptString* outStr);
    int32_t PopInt(int32_t* outVal);
};

struct TargetSubsystem {
    void Apply(const ScriptString* str, int32_t val);
};

struct GlobalContext {
    uint8_t pad0[0x9c];
    VirtualMachine* vm;
    TargetSubsystem* subsys;
};

extern GlobalContext* g_pContext;

int32_t __stdcall sub_004928e0(int32_t commandId, int32_t paramCount) {
    VirtualMachine* vm = g_pContext->vm;
    ScriptString text;
    int32_t value;
    if (!vm->PopString(&text)) {
        return -100;
    }
    if (!vm->PopInt(&value)) {
        return -100;
    }
    TargetSubsystem* subsys = g_pContext->subsys;
    subsys->Apply(&text, value);
    return 0;
}
