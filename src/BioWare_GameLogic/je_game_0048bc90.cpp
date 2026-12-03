// Function: je_game_0048bc90
// Address:  0x0048bc90 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:20:47.697Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048bc90
/*
 * Notes:
 * Purpose: Scripting VM command handler in BioWare_GameLogic.cpp (sub_0048bc90) that reads three 32-bit arguments from the Jade Empire virtual machine stack, constructs a 0x2c-byte animation/game command object (je_anim_00455bb0), and immediately dispatches it via je_crt_00455ce0 before returning success (0). Struct offsets & callees: Reads the global game context pointer and loads CVirtualMachine* at offset +0x9c. Calls je_crt_00694970 twice (popping firstParam and secondParam) and je_crt_006948f0 once (popping thirdParam), all as 1-arg __thiscall methods returning nonzero on success. Allocates 0x2c bytes via operator new (je_crt_006b27aa), invokes the 4-arg __thiscall constructor je_anim_00455bb0(0, firstParam, secondParam, thirdParam), and calls the 0-arg __thiscall method je_crt_00455ce0(). ABI & codegen rationale: Uses __stdcall with 2 unused 32-bit stack parameters (commandId, numParams) matching the standard VM command dispatch signature (ret 0x8, ecx unused on entry). Under MSVC .NET 2003 /EHsc, the throwing new expression generates the exact fs:0x0 SEH prologue/epilogue with unwind state 0 guarding the constructor call and state -1 restored before Execute(). Using three separate early-return if statements causes MSVC to invert the third test to jne over an inline return -100 (0xffffff9c) epilogue that the first two checks tail-merge into, matching all 60 instructions and stack slots exactly. Edge cases: If any stack pop fails, no heap allocation occurs and -100 (VM stack underflow) is returned. If operator new returns NULL, the constructor is skipped and je_crt_00455ce0 is invoked with a null this pointer without a guard, matching the original binary.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopParamA(int* outValue);
    int StackPopParamB(int* outValue);
};

struct CGameContext {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CGameContext* g_pGameContext;

class CAnimCommand {
public:
    uint8_t m_data[0x2c];
    CAnimCommand(int flags, int firstParam, int secondParam, int thirdParam);
    void Execute();
};

int __stdcall sub_0048bc90(int commandId, int numParams) {
    CVirtualMachine* vm = g_pGameContext->m_pVirtualMachine;
    int firstParam;
    int secondParam;
    int thirdParam;
    if (!vm->StackPopParamA(&firstParam)) {
        return -100;
    }
    if (!vm->StackPopParamA(&secondParam)) {
        return -100;
    }
    if (!vm->StackPopParamB(&thirdParam)) {
        return -100;
    }
    CAnimCommand* cmd = new CAnimCommand(0, firstParam, secondParam, thirdParam);
    cmd->Execute();
    return 0;
}
