// Function: je_game_00493bb0
// Address:  0x00493bb0 (185 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:35.416Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493bb0
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp (VA 0x00493bb0, 185 bytes). It retrieves the VM pointer from the global application object at offset +0x9c, constructs a 12-byte local managed script string/object (je_crt_00653480), and pops two arguments from the script stack: a 32-bit scalar via je_crt_006948f0 and the 12-byte string/object via je_crt_00694af0. If either pop fails, it destroys the local object (je_render_005a1a50) and returns -100 (0xffffff9c, standard Aurora/Odyssey VM stack-underflow error code). On success, it fetches the subsystem pointer at global offset +0x10, invokes je_res_0065b170(value, text), destroys the local object, and returns 0.
 * 
 * Struct offsets & stack layout: Global root pointer exposes m_pResSubsystem at +0x10 and m_pVirtualMachine at +0x9c. Local frame is 0x10 bytes: 4-byte value at [esp+0x4] (after push esi) and 12-byte local object at [esp+0x8..0x13].
 * 
 * ABI & codegen rationale: Uses __stdcall with two unused 32-bit stack arguments (commandId, paramCount; ret 0x8) and standard MSVC .NET 2003 /EHsc fs:0 SEH unwinding (state 0 after construction, -1 before each destruction). Loading the VM pointer before constructing the local object ensures [eax+0x9c] is cached in esi prior to the constructor call. Using two sequential if (!pop) return -100; checks causes MSVC to merge the error path at L25 and emit je L25 / jne L34. Binding the +0x10 subsystem pointer to a local variable before the call ensures eax/ecx scheduling matches L34-L39 exactly.
 * 
 * Edge cases: Neither stack argument is read; popping stops immediately if the first pop returns 0, leaving the local object default-constructed and cleanly destroyed via both normal and exception unwinding paths.
 */

#include "je_common.h"

struct ScriptString {
    uint32_t m_data[3];
    ScriptString();
    ~ScriptString();
};

struct VirtualMachine {
    int32_t StackPopInt(int32_t* outValue);
    int32_t StackPopString(ScriptString* outValue);
};

struct ResourceSubsystem {
    void ApplyEntry(int32_t value, const ScriptString& text);
};

struct GameApp {
    uint8_t pad0[0x10];
    ResourceSubsystem* m_pResSubsystem;
    uint8_t pad1[0x88];
    VirtualMachine* m_pVirtualMachine;
};

extern GameApp* g_pGameApp;

int32_t __stdcall sub_00493bb0(int32_t commandId, int32_t paramCount) {
    VirtualMachine* vm = g_pGameApp->m_pVirtualMachine;
    int32_t value;
    ScriptString text;
    if (!vm->StackPopInt(&value)) {
        return -100;
    }
    if (!vm->StackPopString(&text)) {
        return -100;
    }
    ResourceSubsystem* res = g_pGameApp->m_pResSubsystem;
    res->ApplyEntry(value, text);
    return 0;
}
