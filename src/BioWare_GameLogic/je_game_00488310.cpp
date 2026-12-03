// Function: je_game_00488310
// Address:  0x00488310 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:13:04.599Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488310
/*
 * Notes:
 * Purpose: BioWare NWScript virtual machine command handler in BioWare_GameLogic.cpp (follows the standard ExecuteCommand(int nCommandId, int nParameters) convention used by Jade Empire's scripting engine). It pops a 12-byte managed script object (e.g., string/resource wrapper) from the VM stack, queries an integer property from that object (such as length or integer conversion), and pushes the resulting 32-bit integer back onto the VM stack.
 * 
 * Struct Offsets & Types:
 * - Global pointer g_pAppManager dereferences offset +0x9c to retrieve CVirtualMachine* (cached in callee-saved register esi across both VM stack operations).
 * - Local stack object CScriptString occupies 12 bytes (sub esp, 0xc) with non-trivial constructor (je_crt_00653480), destructor (je_render_005a1a50), and member query method (je_game_006540a0).
 * - CVirtualMachine exposes StackPopString (je_crt_00694af0) and StackPushInteger (je_crt_00694940), both returning 32-bit int status tested via test eax, eax.
 * 
 * ABI & Codegen Rationale:
 * - Compiled with MSVC .NET 2003 /O2 /EHsc as __stdcall with 2 stack arguments (ret 0x8); neither nCommandId nor nParameters is referenced in the body.
 * - The non-trivial local destructor triggers standard /EHsc fs:0x0 SEH frame setup, setting unwind state to 0 after construction and resetting to -1 prior to destruction on each exit path. MSVC hoists lea ecx, [esp+0x4] before both branches and shares the state=-1 store before the second jne.
 * 
 * Edge Cases:
 * - Returns -100 (0xffffff9c, VM stack underflow/pop error) if popping the argument fails, cleanly invoking the local destructor before unwinding.
 * - Returns -99 (0xffffff9d, VM stack overflow/push error) if pushing the computed integer fails, likewise destroying the local object.
 * - Returns 0 on success after running the local destructor and restoring fs:0x0.
 */

#include "je_common.h"

struct CScriptString {
    uint32_t m_data[3];
    CScriptString();
    ~CScriptString();
    int GetValue();
};

struct CVirtualMachine {
    int StackPopString(CScriptString* pValue);
    int StackPushInteger(int nValue);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

int __stdcall sub_00488310(int nCommandId, int nParameters) {
    CScriptString str;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopString(&str)) {
        return -100;
    }
    if (!pVM->StackPushInteger(str.GetValue())) {
        return -99;
    }
    return 0;
}
