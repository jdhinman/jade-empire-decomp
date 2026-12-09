// Function: je_game_00482cf0
// Address:  0x00482cf0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:45:13.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482cf0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetFactionMember implements an NWScript VM command that pops a creature object ID and two integer filter parameters, looks up a matching member in the creature's faction, and pushes that member's object ID (or OBJECT_INVALID) onto the VM stack.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`, unused `nCmdId`/`nNumParams`): `CNWVirtualMachineCommands*`.
 * - `g_pGameApp` (`0x76c924`): exposes `CVirtualMachine* m_pVirtualMachine` (+0x9C, cached in `esi`) and `CGameObjectManager* m_pObjMgr` (+0xA0, `GetCreatureById` at `0x4611b0`).
 * - `CGameCreature`: holds `CCreatureFaction* m_pFaction` at `+0x550`, exposing `GetNearestMember(int nType, int nNth)` (`0x4fc6b0`).
 * - `CFoundObject`: holds `unsigned int m_oidSelf` at `+0x8`.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nType = 0`, `nNth = 1`, and `nResult = 0xFFFFFFFF` (`OBJECT_INVALID` in `edi`).
 * 2. Pops `nObjId` (`0x694ca0`), `nType` (`0x6948f0`), and `nNth` (`0x6948f0`), returning `-100` (`0xffffff9c`) if any pop fails.
 * 3. Resolves `pCreature = g_pGameApp->GetObjMgr()->GetCreatureById(id)`. If non-null, calls `pCreature->GetFaction()->GetNearestMember(nType, nNth)`; if a member is found, sets `nResult = pFound->m_oidSelf`.
 * 4. Pushes `nResult` via `pVM->StackPushObject(nResult)` (`0x694cf0`), returning `0` on success or `-99` (`0xffffff9d`) on failure.
 * 
 * Edge Cases and Compiler Details:
 * - Using inline `GetObjMgr()` and `GetFaction()` accessors aligns the `edx`/`eax` phase around `GetCreatureById` and produces the exact `mov eax, [eax+0x550]; mov edx, [esp+0xc]; push ecx; push edx; mov ecx, eax` schedule in a 0x10-byte stack frame.
 */

struct CObjectID {
    unsigned int m_id;
};

struct CFoundObject {
    unsigned char m_pad00[0x8];
    unsigned int m_oidSelf;
};

struct CCreatureFaction {
    CFoundObject* GetNearestMember(int nType, int nNth);
};

struct CGameCreature {
    unsigned char m_pad00[0x550];
    CCreatureFaction* m_pFaction;
    CCreatureFaction* GetFaction() { return m_pFaction; }
};

struct CVirtualMachine {
    int StackPopObject(unsigned int* pOutId);
    int StackPopInteger(int* pOutVal);
    int StackPushObject(unsigned int nObjId);
};

struct CGameObjectManager {
    CGameCreature* GetCreatureById(const CObjectID& id);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pObjMgr;
    CGameObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetFactionMember(int nCmdId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetFactionMember(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    unsigned int nObjId;
    int nType = 0;
    int nNth = 1;
    unsigned int nResult = 0xffffffff;

    if (!pVM->StackPopObject(&nObjId) || !pVM->StackPopInteger(&nType) || !pVM->StackPopInteger(&nNth)) {
        return -100;
    }

    CObjectID id;
    id.m_id = nObjId;
    CGameCreature* pCreature = g_pGameApp->GetObjMgr()->GetCreatureById(id);
    if (pCreature) {
        CFoundObject* pFound = pCreature->GetFaction()->GetNearestMember(nType, nNth);
        if (pFound) {
            nResult = pFound->m_oidSelf;
        }
    }

    return pVM->StackPushObject(nResult) ? 0 : -99;
}
