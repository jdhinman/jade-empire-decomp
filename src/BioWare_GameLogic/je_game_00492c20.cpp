// Function: je_game_00492c20
// Address:  0x00492c20 (164 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:53.485Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492c20
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandGetCreatureStatPair (0x00492c20, 164 B) implements an NWScript VM command that queries a two-parameter integer stat from a creature's stats subobject.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Pops a target creature object ID and two integer selectors from the VM stack, resolves the creature, calls `CCreatureStats::GetStatValue(nParam1, nParam2)` at 0x00437f70, and pushes the resulting integer onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`, unused), `nCommandId`, `nParameters` (cleaned via `ret 0x8`).
 * - `g_pGameApp + 0x9c` (`m_pVM`): `CVirtualMachine*`.
 * - `g_pGameApp + 0xa0` (`m_pWorld`): `CWorldManager*`.
 * - `CNWSCreature + 0x620` (`m_pStats`): pointer to `CCreatureStats`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nResult = 0`, then pops `nObjId` (`StackPopObject`), `nParam1` (`StackPopInteger`), and `nParam2` (`StackPopInteger`); returns `-100` (`0xffffff9c`) if any pop fails.
 * 2. Resolves `pCreature` via `GetCreatureById(&nLookupId)` (0x004611b0); if non-null, calls `pCreature->m_pStats->GetStatValue(nParam1, nParam2)`.
 * 3. Pushes `nResult` via `StackPushInteger` and returns `0` on success or `-99` (`0xffffff9d`) on failure.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates a 16-byte stack frame (`sub esp, 0x10`) for `nObjId`, `nLookupId`, `nParam2`, and `nParam1`, and emits branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d` for the push-status return.
 */

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjId);
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct CCreatureStats {
    int GetStatValue(int nParam1, int nParam2);
};

struct CNWSCreature {
    unsigned char m_pad00[0x620];
    CCreatureStats* m_pStats;
};

struct CWorldManager {
    CNWSCreature* GetCreatureById(unsigned int* pObjId);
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
    int ExecuteCommandGetCreatureStatPair(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetCreatureStatPair(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    int nResult = 0;
    unsigned int nObjId;
    unsigned int nLookupId;
    int nParam2;
    int nParam1;

    if (!pVM->StackPopObject(&nObjId) || !pVM->StackPopInteger(&nParam1) || !pVM->StackPopInteger(&nParam2)) {
        return -100;
    }

    nLookupId = nObjId;
    CNWSCreature* pCreature = g_pGameApp->GetWorld()->GetCreatureById(&nLookupId);
    if (pCreature != 0) {
        CCreatureStats* pStats = pCreature->m_pStats;
        nResult = pStats->GetStatValue(nParam1, nParam2);
    }

    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
