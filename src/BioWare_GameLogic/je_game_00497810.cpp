// Function: je_game_00497810
// Address:  0x00497810 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:08:36.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497810
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandConvertToSeconds implements the NWScript time-unit conversion commands (`RoundsToSeconds`, `HoursToSeconds`, and `TurnsToSeconds`), popping an integer duration, converting it to floating-point seconds based on `nCommandID`, and pushing the float result onto the VM stack.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CNWVirtualMachineCommands*` (unused in this handler).
 * - `nCommandID` (stack arg 1, `[esp+0x10]`): NWScript command opcode (`0x79` = rounds, `0x7A` = hours, `0x7B` = turns).
 * - `nNumParams` (stack arg 2): parameter count (`ret 0x8`).
 * - `g_pGameApp`: global application singleton holding `CVirtualMachine* m_pVirtualMachine` (`+0x9C`) and `CWorldTimer* m_pWorldTimer` (`+0xD0`, storing `uint8_t m_nMinutesPerHour` at `+0x34`).
 * - Local 8-byte stack frame (`sub esp, 0x8`): `float fSeconds` at `[esp+0x4]` (default `0.0f`) and `int nInput` at `[esp+0x8]`.
 * 
 * Algorithm and Side Effects:
 * 1. Pops `int nInput` via `pVM->StackPopInteger(&nInput)`, returning `-100` (`0xFFFFFF9C`) on underflow.
 * 2. Dispatches on `nCommandID`:
 *    - `0x79` (rounds): `fSeconds = (float)nInput * 6.0f`.
 *    - `0x7A` (hours): `fSeconds = (float)g_pGameApp->m_pWorldTimer->m_nMinutesPerHour * nInput * 60.0f`.
 *    - `0x7B` (turns): `fSeconds = (float)nInput * 60.0f`.
 * 3. Pushes `fSeconds` via `pVM->StackPushFloat(fSeconds)`, returning `0` on success or `-99` (`0xFFFFFF9D`) on overflow.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2 /G7` compiles the 3-case `switch` into a `sub eax, 0x79` / `sub eax, 1` chain, reuses the dead `nCommandID` stack slot (`[esp+0x10]`) to widen `m_nMinutesPerHour` for `fild`/`fimul`/`fmul 60.0f`, and shares a single `fstp DWORD PTR [esp+0x4]` store across all three branches.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopInteger(int* pValue);
    int StackPushFloat(float fValue);
};

struct CWorldTimer {
    uint8_t m_pad00[0x34];
    uint8_t m_nMinutesPerHour;
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_padA0[0x30];
    CWorldTimer* m_pWorldTimer;
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandConvertToSeconds(int nCommandID, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandConvertToSeconds(int nCommandID, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    int nInput;
    float fSeconds = 0.0f;

    if (!pVM->StackPopInteger(&nInput)) {
        return -100;
    }

    switch (nCommandID) {
    case 0x79:
        fSeconds = (float)nInput * 6.0f;
        break;
    case 0x7A:
        fSeconds = (float)g_pGameApp->m_pWorldTimer->m_nMinutesPerHour * nInput * 60.0f;
        break;
    case 0x7B:
        fSeconds = (float)nInput * 60.0f;
        break;
    }

    return pVM->StackPushFloat(fSeconds) ? 0 : -99;
}
