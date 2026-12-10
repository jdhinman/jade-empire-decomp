// Function: je_game_0047f5a0
// Address:  0x0047f5a0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:46:23.277Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f5a0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CVirtualMachineCmdImplementer::ExecuteCommandConvertToMeters` in `BioWare_GameLogic.cpp`). Handles the unit-conversion script intrinsics `FeetToMeters` (command ID `218` / `0xda`) and `YardsToMeters` (command ID `219` / `0xdb`), popping a single floating-point distance from the VM stack and pushing the converted metric value.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CVirtualMachineCmdImplementer*` in `ecx` (unused).
 * - `nCommandId` (`int`, `[esp+0x4]`): NWScript opcode ID (`218` for feet, `219` for yards).
 * - `nParameters` (`int`, `[esp+0x8]`): parameter count passed by the VM dispatcher (`ret 0x8`).
 * - `g_pAppManager` (`0x76c924`) -> `+0x9c` (`m_pVirtualMachine`): `CVirtualMachine*` providing `StackPopFloat` (`0x694970`) and `StackPushFloat` (`0x6949c0`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `fResult = 0.0f` and pops `fValue` from the VM stack; returns `-100` (`0xffffff9c`, stack underflow error) on failure.
 * 2. Multiplies `fValue` by `0.3048f` (`0x6eb364`) when `nCommandId == 218` or by `0.9144f` (`0x6eb368`) when `nCommandId == 219`.
 * 3. Pushes `fResult` back onto the VM stack, returning `0` on success or `-99` (`0xffffff9d`, stack overflow error) on failure.
 * 
 * Modding & Codegen Notes:
 * NWScript authors calling `FeetToMeters` or `YardsToMeters` invoke this shared command handler. MSVC 7.1 lowers the two-branch `nCommandId` comparison to sequential `sub eax, 0xda` / `sub eax, 1` tests and compiles `(!ok) ? -99 : 0` branchlessly via `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99`.
 */

class CVirtualMachine {
public:
    int StackPopFloat(float* pfOut);
    int StackPushFloat(float fValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandConvertToMeters(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandConvertToMeters(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fValue;
    float fResult = 0.0f;
    if (!pVM->StackPopFloat(&fValue)) {
        return -100;
    }
    switch (nCommandId) {
    case 218:
        fResult = fValue * 0.3048f;
        break;
    case 219:
        fResult = fValue * 0.9144f;
        break;
    }
    if (!pVM->StackPushFloat(fResult)) {
        return -99;
    }
    return 0;
}
