// Function: je_game_0048c020
// Address:  0x0048c020 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:20:21.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048c020
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp (sub_0048c020) that pops three arguments from the active script VM stack and dispatches a heap-allocated 44-byte (0x2c) animation/action command object with opcode/type 2.
 * 
 * Struct Offsets & Callees:
 * - Global manager pointer (g_pAppManager): offset +0x9c holds CVirtualMachine* m_pVirtualMachine.
 * - CVirtualMachine::StackPopInteger (je_crt_00694970, __thiscall, 1 stack arg) is called twice to pop value1 ([esp+0xc]) and value2 ([esp+0x8]).
 * - CVirtualMachine::StackPopObject / 32-bit pop helper (je_crt_006948f0, __thiscall, 1 stack arg) pops the third 32-bit parameter ([esp+0x4]).
 * - CAnimCommand (sizeof 0x2c) is allocated via operator new (je_crt_006b27aa), constructed via je_anim_00455bb0(2, value1, value2, objectId), and dispatched via je_crt_00455ce0() with no arguments.
 * 
 * ABI, SEH & Codegen Rationale:
 * - Uses __stdcall (or member function with unused this) taking two ignored 32-bit stack arguments (commandId, numParams) with ret 0x8.
 * - Compiled under /EHsc, the non-nothrow new CAnimCommand(...) expression automatically emits the fs:0x0 SEH frame with local frame size 0x10 (3 stack locals plus the 4-byte allocation spill slot at [esp+0x10]) and EH state transitions 0 around the constructor call and -1 afterwards.
 * - Sequential if (!pop) return -100; checks (rather than a single || expression) cause MSVC 13.10 to place the -100 (0xffffff9c, VM stack underflow error) epilogue directly before the operator new block.
 * 
 * Edge Cases:
 * - Returns -100 immediately on any VM stack underflow or type mismatch without allocating memory.
 * - If operator new returns NULL, the constructor is skipped (eax=0), but Execute() is invoked unconditionally on the resulting pointer, matching original engine behavior where allocation failure is unchecked.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* outValue);
    int32_t StackPopObject(uint32_t* outObjectId);
};

struct CScriptAppManager {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CScriptAppManager* g_pAppManager;

class CAnimCommand {
public:
    uint8_t m_data[0x2c];
    CAnimCommand(int32_t type, int32_t arg1, int32_t arg2, uint32_t arg3);
    void Execute();
};

int32_t __stdcall sub_0048c020(int32_t commandId, int32_t numParams) {
    CVirtualMachine* vm = g_pAppManager->m_pVirtualMachine;
    int32_t value1;
    int32_t value2;
    uint32_t objectId;
    if (!vm->StackPopInteger(&value1)) {
        return -100;
    }
    if (!vm->StackPopInteger(&value2)) {
        return -100;
    }
    if (!vm->StackPopObject(&objectId)) {
        return -100;
    }
    CAnimCommand* cmd = new CAnimCommand(2, value1, value2, objectId);
    cmd->Execute();
    return 0;
}
