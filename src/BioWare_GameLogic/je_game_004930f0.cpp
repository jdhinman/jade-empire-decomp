// Function: je_game_004930f0
// Address:  0x004930f0 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:56.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004930f0
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandSetCreatureFloatParam (0x004930f0, 162 B) implements an NWScript VM command that applies a non-negative floating-point parameter to a target creature.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Pops a creature object ID, a float value, and an optional third integer argument (defaulting to `1` when `nParameters <= 2`), resolves the creature, and calls `CNWSCreature::SetFloatParam(float)` at 0x004b7570 when `fValue >= 0.0f`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`, unused), `nCommandId` (`[esp+0x14]`), `nParameters` (`[esp+0x18]`, cleaned via `ret 0x8`).
 * - `g_pGameApp + 0x9c` (`m_pVM`): `CVirtualMachine*`.
 * - `g_pGameApp + 0xa0` (`m_pWorld`): `CWorldManager*`.
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nObjId` (`StackPopObject`) and `fValue` (`StackPopFloat`); returns `-100` (`0xffffff9c`) if either fails.
 * 2. Sets `nExtraFlag = 1`; if `nParameters > 2`, pops `nExtraFlag` (`StackPopInteger`), returning `-100` on failure.
 * 3. Resolves `pCreature` via `GetCreatureById(&nLookupId)` (0x004611b0); if non-null and `fValue >= 0.0f`, calls `pCreature->SetFloatParam(fValue)`.
 * 4. Returns `0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates a 12-byte frame (`sub esp, 0xc`) for `fValue`, `nExtraFlag`, and `nObjId`, reuses the dead `nParameters` slot (`[esp+0x18]`) for `nLookupId`, and tests `fValue >= 0.0f` via `fcomp 0.0f; fnstsw ax; test ah, 1; jne`.
 */

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjId);
    int StackPopFloat(float* pValue);
    int StackPopInteger(int* pValue);
};

class CNWSCreature {
public:
    void SetFloatParam(float fValue);
};

struct CWorldManager {
    CNWSCreature* GetCreatureById(unsigned int* pObjId);
    inline CNWSCreature* GetCreature(unsigned int nId) {
        return GetCreatureById(&nId);
    }
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CWorldManager* m_pWorld;
    inline CWorldManager* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandSetCreatureFloatParam(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetCreatureFloatParam(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    unsigned int nObjId;
    int nExtraFlag;
    float fValue;

    if (!pVM->StackPopObject(&nObjId) || !pVM->StackPopFloat(&fValue)) {
        return -100;
    }

    nExtraFlag = 1;
    if (nParameters > 2) {
        if (!pVM->StackPopInteger(&nExtraFlag)) {
            return -100;
        }
    }

    CNWSCreature* pCreature = g_pGameApp->m_pWorld->GetCreature(nObjId);
    if (pCreature != 0 && fValue >= 0.0f) {
        pCreature->SetFloatParam(fValue);
    }

    return 0;
}
