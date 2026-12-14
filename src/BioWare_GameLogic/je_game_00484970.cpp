// Function: je_game_00484970
// Address:  0x00484970 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:55:49.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484970
/*
 * Notes:
 * Role & Subsystem:
 * NWScript virtual machine command handler (`CServerScriptCommands::ExecuteCommandGetWorldFlag`, `BioWare_GameLogic.cpp`) that queries an unsigned active counter on the global world/server state and pushes a boolean integer (`0` or `1`) onto the script VM stack.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` ignored, two 32-bit stack arguments `nCommandId` and `nParameters`, `ret 0x8`), returning an NWScript VM status code in `EAX` (`0` on success, `-99` on stack-push failure):
 * - Global `0x0076c924` (`CAppManager* g_pAppManager`): top-level engine manager singleton.
 * - `g_pAppManager + 0x9c`: `CVirtualMachine* m_pVirtualMachine` — script VM whose `PushStackInt(int)` method resides at `0x00694940`.
 * - `g_pAppManager + 0xa0`: `CGameWorldState* m_pWorldState` — active game/world state object.
 * - `m_pWorldState + 0x1ec`: `unsigned int m_nActiveCount` — unsigned counter tested against `0`.
 * 
 * Algorithm & Compiler Codegen:
 * Loads `pVM` (`+0x9c`) into `ecx` and `pWorldState` (`+0xa0`) into `eax`, evaluates `m_nActiveCount > 0` branchlessly via `xor edx, edx; cmp edx, [eax+0x1ec]; sbb eax, eax; neg eax`, pushes the `0`/`1` result to `0x00694940`, and converts the boolean return value branchlessly to `0` or `-99` via `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d`. Assumes `g_pAppManager`, `m_pVirtualMachine`, and `m_pWorldState` are non-null.
 */

class CVirtualMachine {
public:
    int PushStackInt(int nValue);
};

class CGameWorldState {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nActiveCount;
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorldState* m_pWorldState;
};

extern CAppManager* g_pAppManager;

class CServerScriptCommands {
public:
    int ExecuteCommandGetWorldFlag(int nCommandId, int nParameters);
};

int CServerScriptCommands::ExecuteCommandGetWorldFlag(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (pVM->PushStackInt(g_pAppManager->m_pWorldState->m_nActiveCount > 0)) {
        return 0;
    }
    return -99;
}
