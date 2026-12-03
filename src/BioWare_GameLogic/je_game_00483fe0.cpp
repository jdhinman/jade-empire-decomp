// Function: je_game_00483fe0
// Address:  0x00483fe0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:36:11.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483fe0
/*
 * Notes:
 * Purpose: sub_00483fe0 is a BioWare NWScript virtual machine command handler (CVirtualMachineCommands member function) that queries one of three integer game configuration/settings fields based on a selector integer popped from the script VM stack and pushes the retrieved value back onto the VM stack.
 * 
 * Struct Layout & Offsets:
 * - g_pAppManager (global pointer): holds CVirtualMachine* at +0x9c and CGameSettings* at +0xb8.
 * - CGameSettings: stores three consecutive signed 32-bit integer fields at +0xb0 (default/fallback selector), +0xb4 (selector == 1), and +0xb8 (selector == 2).
 * - CVirtualMachine exposes two __thiscall stack operations: StackPopInteger(int32_t*) (je_crt_006948f0) and StackPushInteger(int32_t) (je_crt_00694940), both returning nonzero on success and 0 on stack error.
 * 
 * ABI & Codegen Rationale:
 * - Non-static member function taking two int32_t arguments (nCommandId, nParameters) yields MSVC __thiscall with callee stack cleanup (ret 0x8), matching the standard VM command dispatcher signature even though neither this nor the two arguments are read.
 * - Under /O2 /Oy, the single 4-byte local variable nType is allocated via `push ecx` and freed via `pop ecx`.
 * - The switch(nType) with cases 1, 2, and default lowers to the chained `sub eax, 1; je` dispatch, reloading g_pAppManager in each arm after the StackPopInteger call barrier, and ordering default, case 2, and fallthrough case 1 identically.
 * - The conditional return `pVM->StackPushInteger(nResult) ? 0 : -99` compiles to the branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` idiom.
 * 
 * Edge Cases:
 * - If StackPopInteger fails (e.g., VM stack underflow), the function immediately returns -100 (0xffffff9c) without touching settings or pushing a result.
 * - For selector == 2, the signed value read from CGameSettings+0xb8 is clamped to an upper bound of 2 (`if (nResult > 2) nResult = 2;`), leaving negative values or values <= 2 intact; modders raising this setting above 2 will still observe 2 from scripts using this command.
 * - Any selector value other than 1 or 2 (including 0 or negative integers) falls through to the default arm reading CGameSettings+0xb0.
 * - If StackPushInteger fails (e.g., VM stack overflow), the function returns -99 (0xffffff9d); otherwise it returns 0.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pnValue);
    int32_t StackPushInteger(int32_t nValue);
};

struct CGameSettings {
    uint8_t m_pad0[0xb0];
    int32_t m_nOptionDefault;
    int32_t m_nOptionOne;
    int32_t m_nOptionTwo;
};

struct CAppManager {
    uint8_t m_pad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_pad1[0x18];
    CGameSettings* m_pGameSettings;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t sub_00483fe0(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCommands::sub_00483fe0(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nType;
    if (!pVM->StackPopInteger(&nType)) {
        return -100;
    }
    int32_t nResult;
    switch (nType) {
        case 1:
            nResult = g_pAppManager->m_pGameSettings->m_nOptionOne;
            break;
        case 2:
            nResult = g_pAppManager->m_pGameSettings->m_nOptionTwo;
            if (nResult > 2) {
                nResult = 2;
            }
            break;
        default:
            nResult = g_pAppManager->m_pGameSettings->m_nOptionDefault;
            break;
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
