// Function: je_game_00494580
// Address:  0x00494580 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:52:09.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494580
/*
 * Notes:
 * Implements the NWScript virtual machine command handler `CNWVirtualMachineCommands::ExecuteCommandSetMinHealth(int32_t nCommandId, int32_t nParameters)` (`__thiscall`, `ret 0x8`, 163 bytes) in the BioWare Aurora game logic subsystem (`BioWare_GameLogic.cpp`).
 * 
 * Role & Algorithm:
 * Pops two script arguments from the global virtual machine stack (`g_pAppManager->m_pVirtualMachine` at `CAppManager+0x9c`): first a target `OBJECT_ID` (`uint32_t`, initialized to `0xFFFFFFFF` / `OBJECT_INVALID`) via `CVirtualMachine::StackPopObject`, then an integer minimum-health floor (`int32_t`, initialized to `0`) via `CVirtualMachine::StackPopInteger`. If both pops succeed, copies the object ID into a local slot and resolves the target creature through `g_pAppManager->m_pGameObjectArray->GetCreature(const uint32_t&)` (`CAppManager+0xa0`), which looks up the game object and validates it via its `AsCreature()` vtable check. When a valid `CGameCreature*` is found, calls the inlined `CGameCreature::SetMinHealth(int32_t)`, which emits the on-screen debug notice `DisplayDebugMessage("Setting Min Health", 6, 6, 3.0f)` (`__cdecl`) and writes the minimum health value to `CGameCreature+0x4c8` (`m_nMinHealth`). Always returns `0` (`VM_ERROR_NONE`) regardless of whether stack pops or creature lookup succeed.
 * 
 * Compiler Codegen Notes:
 * Using nested positive `if` blocks causes MSVC 7.1 `/O2` to shrink-wrap `esi` (`pCreature`) and `edi` (`nMinHealth`) and emit three distinct `xor eax, eax; ...; ret 0x8` epilogues. Routing global lookups through inline `GetAppManager()`, `GetVirtualMachine()`, and `GetGameObjectArray()` accessors reproduces the exact scratch register assignment (`eax`/`edx`/`ecx`) across all three call sites, while inlining `SetMinHealth` preserves the pre-call load of `nMinHealth` into `edi`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
};

extern "C" void DisplayDebugMessage(const char* szText, int32_t nX, int32_t nY, float fDuration);

class CGameCreature {
public:
    uint8_t m_pad000[0x4c8];
    int32_t m_nMinHealth;

    void SetMinHealth(int32_t nMinHealth) {
        DisplayDebugMessage("Setting Min Health", 6, 6, 3.0f);
        m_nMinHealth = nMinHealth;
    }
};

class CGameObjectArray {
public:
    CGameCreature* GetCreature(const uint32_t& oidObject);
};

class CAppManager {
public:
    uint8_t m_pad000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pGameObjectArray;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }

    CGameObjectArray* GetGameObjectArray() {
        return m_pGameObjectArray;
    }
};

extern CAppManager* g_pAppManager;

inline CAppManager* GetAppManager() {
    return g_pAppManager;
}

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandSetMinHealth(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandSetMinHealth(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget = 0xFFFFFFFF;
    int32_t nMinHealth = 0;

    if (GetAppManager()->GetVirtualMachine()->StackPopObject(&oidTarget)) {
        if (GetAppManager()->GetVirtualMachine()->StackPopInteger(&nMinHealth)) {
            uint32_t oidCopy = oidTarget;
            CGameCreature* pCreature = GetAppManager()->GetGameObjectArray()->GetCreature(oidCopy);
            if (pCreature) {
                pCreature->SetMinHealth(nMinHealth);
            }
        }
    }
    return 0;
}
