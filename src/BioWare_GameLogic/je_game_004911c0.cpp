// Function: je_game_004911c0
// Address:  0x004911c0 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:20:41.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004911c0
/*
 * Notes:
 * Role and subsystem:
 * NWScript virtual machine command handler on CNWVirtualMachineCommands (BioWare_GameLogic.cpp) that pops a single integer flag index from the script VM stack and sets the corresponding bit in the game flag manager.
 * 
 * Parameters and return value (__thiscall, ret 0x8):
 * - nCommandId (esp+0x04, int): NWScript command opcode identifier (unused in body).
 * - nParameters (esp+0x08, int): Parameter count passed by the script dispatcher (unused in body).
 * - Returns 0 (VM_ERROR_NONE) on success, or -100 (0xFFFFFF9C, VM_ERROR_STACK_UNDERFLOW / type mismatch) if StackPopInteger fails.
 * 
 * Struct offsets and callees:
 * - g_pAppManager (0x0076c924): global CAppManager singleton pointer.
 *   - +0x9C: CVirtualMachine* m_pVirtualMachine — StackPopInteger (0x006948f0) pops a type-0x3 integer entry from the VM stack into `&nFlagIndex`.
 *   - +0xB8: CGameFlagManager* m_pGameFlagManager — SetFlag (0x00457b90) checks `0 <= nFlagIndex < 32`, ORs `1 << nFlagIndex` into the 32-bit flag bitmask at `[this+0x194]`, and triggers an update callback at 0x00457610.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) allocates `nFlagIndex` via `push ecx` and initializes it to 0 on `[esp]`. Using inline getters `GetVirtualMachine()` and `GetGameFlagManager()` on CAppManager reproduces the exact scratch register phase (`mov eax, g_pAppManager; lea edx, [esp]; mov ecx, [eax+0x9c]; push edx` and `mov eax, [esp]; mov ecx, g_pAppManager; mov ecx, [ecx+0xb8]; push eax`), while placing the success path inside `if (StackPopInteger(&nFlagIndex))` emits `test eax, eax; je <return_-100>` with inline `xor eax, eax; pop ecx; ret 0x8`.
 */

#include "je_common.h"

class CVirtualMachine
{
public:
    int StackPopInteger(int* pValue);
};

class CGameFlagManager
{
public:
    int SetFlag(int nFlagIndex);
};

class CAppManager
{
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x18];
    CGameFlagManager* m_pGameFlagManager;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameFlagManager* GetGameFlagManager() { return m_pGameFlagManager; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands
{
public:
    int ExecuteCommandSetGameFlag(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetGameFlag(int nCommandId, int nParameters)
{
    int nFlagIndex = 0;
    if (g_pAppManager->GetVirtualMachine()->StackPopInteger(&nFlagIndex))
    {
        g_pAppManager->GetGameFlagManager()->SetFlag(nFlagIndex);
        return 0;
    }
    return -100;
}
