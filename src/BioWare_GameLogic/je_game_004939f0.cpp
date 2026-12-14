// Function: je_game_004939f0
// Address:  0x004939f0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:38.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004939f0
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandSetCreatureAIFlag (0x004939f0, 159 B) implements an NWScript VM command that sets a boolean flag on a creature's AI subobject.
 * 
 * Subsystem & Role:
 * Part of the Aurora NWScript virtual machine command dispatcher (`CNWSVirtualMachineCommands`). Pops an integer boolean flag and a target object ID from the VM stack, resolves the object via `CWorldManager::ResolveObject`, and writes `(nFlag != 0)` into `pObj->GetAI()->m_bFlagA8` when the AI controller is present.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CNWSVirtualMachineCommands` with `m_nCurrentObjId` at `+0x08` used to initialize `nObjId`.
 * - `nCommandId`, `nParameters`: unused stack arguments cleaned via `ret 0x8`.
 * - `CGameObject::GetAI()` (vtable `+0x7c`), `CCreatureAI::m_bFlagA8` (`+0xa8`).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nObjId = m_nCurrentObjId`, then pops `nFlag` (`StackPopInteger`) and `nObjId` (`StackPopObject`); returns `-100` (`0xffffff9c`) if either pop fails.
 * 2. Calls `g_pGameApp->m_pWorld->ResolveObject(&nLookupId, &pObj)` and compares the returned byte status against `g_nObjLookupSuccess` (`0x006e8470`).
 * 3. If lookup succeeds and `pObj->GetAI() != 0`, sets `pObj->GetAI()->m_bFlagA8 = (nFlag != 0)`.
 * 4. Returns `0`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` allocates a 16-byte stack frame (`sub esp, 0x10`), shrink-wraps `push edi` inside the successful lookup branch, and converts `nFlag != 0` via `xor eax, eax; cmp [esp+0xc], eax; setne al`.
 */

extern unsigned char g_nObjLookupSuccess;

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopObject(unsigned int* pObjId);
};

struct CCreatureAI {
    unsigned char m_pad00[0xa8];
    int m_bFlagA8;
};

class CGameObject {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30();
    virtual CCreatureAI* GetAI();
};

struct CWorldManager {
    unsigned char ResolveObject(unsigned int* pObjId, CGameObject** ppObj);
    inline unsigned char ResolveById(unsigned int nObjId, CGameObject** ppObj) {
        return ResolveObject(&nObjId, ppObj);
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
    unsigned char m_pad00[0x08];
    unsigned int m_nCurrentObjId;

    int ExecuteCommandSetCreatureAIFlag(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandSetCreatureAIFlag(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    unsigned int nObjId = m_nCurrentObjId;
    int nFlag;

    if (!pVM->StackPopInteger(&nFlag)) {
        return -100;
    }
    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }

    unsigned int nLookupId = nObjId;
    CGameObject* pObj;
    if (g_pGameApp->GetWorld()->ResolveObject(&nLookupId, &pObj) == g_nObjLookupSuccess) {
        int bVal = (nFlag != 0);
        CGameObject* pTarget = pObj;
        if (pTarget->GetAI() != 0) {
            pTarget->GetAI()->m_bFlagA8 = bVal;
        }
    }

    return 0;
}
