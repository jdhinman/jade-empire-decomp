// Function: je_game_00483fc0
// Address:  0x00483fc0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:43.644Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483fc0
/*
 * Notes:
 * NWScript / Aurora virtual machine command handler in `BioWare_GameLogic.cpp` (`CSWVirtualMachineCommands::ExecuteCommandPushZero`) that pushes integer 0 onto the VM stack and returns an execution status code.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX (unused), two 32-bit integer parameters (`nCommandId`, `nNumParams`) passed on the stack and cleaned up by callee (`ret 0x8`).
 * - Returns `0` on success or `-99` (`-0x63`, VM stack error code) if the VM push fails.
 * 
 * Algorithm and side effects:
 * 1. Loads the global application manager pointer (`g_pAppManager`) and dereferences the virtual machine pointer at offset +0x9c (`m_pVirtualMachine`) into ECX.
 * 2. Calls `CVirtualMachine::StackPushInteger(0)` (`__thiscall`, pushing 0 on the stack).
 * 3. Converts the boolean-like integer return value in EAX branchlessly using MSVC's `neg eax; sbb eax, eax; and eax, 0x63; add eax, -0x63` idiom: a non-zero return yields `0` (success), while a zero return yields `-99` (failure).
 * 4. Cleans 8 bytes of stack arguments (`ret 0x8`).
 * 
 * Edge cases and codegen notes:
 * - Completely branchless 31-byte function (9 instructions, `stack_delta=0`).
 * - Assumes `g_pAppManager` and `g_pAppManager->m_pVirtualMachine` are initialized and non-null whenever VM commands are dispatched.
 */

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandPushZero(int nCommandId, int nNumParams);
};

int CSWVirtualMachineCommands::ExecuteCommandPushZero(int nCommandId, int nNumParams) {
    return g_pAppManager->m_pVirtualMachine->StackPushInteger(0) ? 0 : -99;
}
