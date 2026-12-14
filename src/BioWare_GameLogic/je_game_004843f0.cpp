// Function: je_game_004843f0
// Address:  0x004843f0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:38:07.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004843f0
/*
 * Notes:
 * CScriptCommandHandler::ExecuteHasFeatCmd (0x004843f0, 159 B) implements an NWScript built-in command handler that pops a target object ID and an integer feat/property index from the virtual machine stack, resolves the object to a creature, queries whether the creature possesses the specified feat, and pushes the integer result back onto the VM stack.
 * 
 * Parameters & struct offsets:
 * - `__thiscall` taking `(int nCommandId, int nNumParams)` (both unused; `ret 0x8`).
 * - `g_pWorld` (`0x0076c924`): global world/app singleton with `CVirtualMachine* m_pVirtualMachine` at `+0x9c` and `CObjectManager* m_pObjectMgr` at `+0xa0` (accessed via inline `GetObjectManager()`).
 * - `CVirtualMachine`: `StackPopObject(unsigned int*)` (`0x00694ca0`), `StackPopInteger(int*)` (`0x006948f0`), and `StackPushInteger(int)` (`0x00694940`).
 * - `CObjectManager::GetObjectById(const CObjectId&)` (`0x00461950`): resolves a 4-byte `CObjectId` to a `CGameObject*`.
 * - `CGameObject`: virtual `AsCreature()` at vtable `+0x18`, returning `CCreature*` (whose `HasFeat(int)` method at `0x004bd2c0` is invoked).
 * 
 * Algorithm & error handling:
 * 1. Initializes `nResult = 0`, then separately pops `oid` and `nFeat`; if either pop fails, immediately returns `-100` (`0xffffff9c`, VM stack underflow).
 * 2. Resolves `pObj = g_pWorld->GetObjectManager()->GetObjectById(CObjectId(oid))`.
 * 3. If `pObj != NULL && pObj->AsCreature() != NULL`, calls `pObj->AsCreature()->HasFeat(nFeat)` and stores the return value in `nResult`.
 * 4. Pushes `nResult` via `StackPushInteger(nResult)`, returning `0` on success or `-99` (`0xffffff9d`, VM stack overflow) on failure.
 * 
 * Codegen notes:
 * Splitting the two `StackPop*` checks into separate `if` statements keeps the `-100` early-return epilogue inline at L12, and using the inline `GetObjectManager()` getter aligns the `ecx`/`edx` scratch register phase before `GetObjectById`.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

struct CCreature {
    int HasFeat(int nFeat);
};

struct CGameObject {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual CCreature* AsCreature(); // +0x18
};

struct CObjectManager {
    CGameObject* GetObjectById(const CObjectId& oid);
};

struct CVirtualMachine {
    int StackPopInteger(int* pnValue);
    int StackPopObject(unsigned int* pId);
    int StackPushInteger(int nValue);
};

struct CGameWorld {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CObjectManager* m_pObjectMgr;       // +0xa0
    CObjectManager* GetObjectManager() { return m_pObjectMgr; }
};

extern CGameWorld* g_pWorld;

struct CScriptCommandHandler {
    int ExecuteHasFeatCmd(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteHasFeatCmd(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pWorld->m_pVirtualMachine;
    unsigned int oid;
    int nFeat;
    int nResult = 0;

    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nFeat)) {
        return -100;
    }

    CGameObject* pObj = g_pWorld->GetObjectManager()->GetObjectById(CObjectId(oid));
    if (pObj != 0 && pObj->AsCreature() != 0) {
        nResult = pObj->AsCreature()->HasFeat(nFeat);
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
