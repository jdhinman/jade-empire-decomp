// Function: je_game_00492b80
// Address:  0x00492b80 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:33:40.923Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492b80
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandGetCreatureAbility (0x00492b80, 151 B) implements an NWScript VM command that queries an integer stat/ability value from a target creature's stats subobject.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Pops a creature object ID and an integer selector from the VM stack, resolves the creature, queries its subobject at `+0x620`, and pushes the resulting integer back onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`, unused), `nCommandId`, `nParameters` (cleaned via `ret 0x8`).
 * - `g_pGameApp + 0x9c` (`m_pVM`): `CVirtualMachine*`.
 * - `g_pGameApp + 0xa0` (`m_pWorld`): `CWorldManager*`.
 * - `CNWSCreature + 0x620` (`m_pStats`): pointer to the creature's stats/abilities controller queried via 0x004397a0.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nAbilityId = -1` and `nResult = 0`.
 * 2. Pops `nObjId` (`StackPopObject`) and `nAbilityId` (`StackPopInteger`); returns `-100` (`0xffffff9c`, VM stack underflow) if either pop fails.
 * 3. Resolves `pCreature` via `GetCreatureById(&nLookupId)` (0x004611b0); if non-null, calls `pCreature->m_pStats->GetAbilityValue(nAbilityId)`.
 * 4. Pushes `nResult` via `StackPushInteger` and returns `0` on success or `-99` (`0xffffff9d`, VM stack overflow) on failure.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` compiles the ternary return `pVM->StackPushInteger(nResult) ? 0 : -99` branchlessly into `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` with a 12-byte local frame (`sub esp, 0xc`).
 */

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjId);
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct CCreatureStats {
    int GetAbilityValue(int nAbilityId);
};

struct CNWSCreature {
    unsigned char m_pad00[0x620];
    CCreatureStats* m_pStats;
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
    int ExecuteCommandGetCreatureAbility(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetCreatureAbility(int nCommandId, int nParameters) {
    int nAbilityId = -1;
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    unsigned int nObjId;
    int nResult = 0;

    if (!pVM->StackPopObject(&nObjId) || !pVM->StackPopInteger(&nAbilityId)) {
        return -100;
    }

    unsigned int nLookupId = nObjId;
    CNWSCreature* pCreature = g_pGameApp->GetWorld()->GetCreatureById(&nLookupId);
    if (pCreature != 0) {
        CCreatureStats* pStats = pCreature->m_pStats;
        nResult = pStats->GetAbilityValue(nAbilityId);
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
