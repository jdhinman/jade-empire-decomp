// Function: je_game_00480b10
// Address:  0x00480b10 (275 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:17:22.221Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480b10
/*
 * Notes:
 * ### Overview
 * `sub_00480b10` (`CNWVirtualMachineCommands::ExecuteCommandStringCompare`) is an NWScript VM string command handler (such as `TestStringAgainstPattern` or `FindSubString`) that pops two 12-byte strings from the VM stack, evaluates `s1.Find(s2)` (`sub_00653f20`), and pushes the resulting integer onto the VM stack.
 * 
 * ### Execution Flow
 * 1. Default-constructs two `CString0C` locals (`s1`, `s2` at EH `trylevel 0` and `1`) via `sub_00653480`.
 * 2. Pops `s1` then `s2` via `g_pApp->m_p9C->StackPopString` (`sub_00694af0`). If either fails, destroys `s2` and `s1` (`sub_005a1a50`) and returns `-100` (`0xFFFFFF9C`).
 * 3. Invokes `s1.Find(s2)` (`sub_00653f20`) and pushes its integer return value via `StackPushInteger` (`sub_00694940`).
 * 4. Destroys `s2` and `s1`, returning `-99` (`0xFFFFFF9D`) on stack overflow or `0` on success.
 * 
 * ### Modding Notes
 * - Note the pop order: the first string popped (`s1`) is the receiver (`this`) of `sub_00653f20`, and the second string popped (`s2`) is passed as the `const CString0C&` argument.
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
    int32_t Find(const CString0C& rhs) const;
};

struct CVirtualMachine {
    int32_t StackPopString(CString0C* pOut);
    int32_t StackPushInteger(int32_t nVal);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_p9C;
};

extern CAppManager* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandStringCompare(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandStringCompare(int32_t nCmdId, int32_t nNumParams) {
    CString0C s1;
    CString0C s2;
    CVirtualMachine* pVM = g_pApp->m_p9C;
    if (!pVM->StackPopString(&s1)) {
        return -100;
    }
    if (!pVM->StackPopString(&s2)) {
        return -100;
    }
    if (!pVM->StackPushInteger(s1.Find(s2))) {
        return -99;
    }
    return 0;
}
