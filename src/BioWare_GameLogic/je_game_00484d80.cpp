// Function: je_game_00484d80
// Address:  0x00484d80 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:21:28.871Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484d80
/*
 * Notes:
 * CScriptCommandHandler::ExecuteGetCreaturePropCmd (0x00484d80, 148 B) implements an NWScript built-in command handler (command ID 0x31) that pops an object ID from the virtual machine stack, resolves the game object to a creature, queries an integer creature property, and pushes the result onto the VM stack.
 * 
 * Parameters & struct offsets:
 * - `__thiscall` taking `(int nCommandId, int nNumParams)` (`ret 0x8`); dispatches on `nCommandId == 0x31`.
 * - `g_pWorld` (`0x0076c924`): global world/app singleton with `CVirtualMachine* m_pVirtualMachine` at `+0x9c` and `CObjectManager* m_pObjectMgr` at `+0xa0` (accessed via inline `GetObjectManager()`).
 * - `CVirtualMachine`: `StackPopObject(unsigned int*)` (`0x00694ca0`) and `StackPushInteger(int)` (`0x00694940`).
 * - `CObjectManager::GetObjectById(const CObjectId&)` (`0x00461950`): resolves a 4-byte `CObjectId` to a `CGameObject*`.
 * - `CGameObject`: virtual `AsCreature()` at vtable offset `+0x18`, returning `CCreature*` (whose integer getter `0x00404e40` is invoked when non-null).
 * 
 * Algorithm & edge cases:
 * 1. Initializes `nResult = 0` and pops an object ID via `StackPopObject(&oid)`; returns `-100` (`0xffffff9c`, VM stack underflow) on failure.
 * 2. Resolves `pObj = g_pWorld->GetObjectManager()->GetObjectById(CObjectId(oid))`.
 * 3. If `pObj != NULL && nCommandId == 0x31`, calls `pObj->AsCreature()`; if non-null, calls `AsCreature()` again and reads `GetProperty()`, otherwise sets `nResult = 0`.
 * 4. Pushes `nResult` via `StackPushInteger(nResult)`, returning `0` on success or `-99` (`0xffffff9d`, VM stack overflow) on failure.
 * 
 * Codegen notes:
 * Using the inline `GetObjectManager()` getter with `CObjectId(oid)` passed by const reference reproduces MSVC 7.1's exact temporary-construction ordering, shrink-wrapped `push esi`, and `eax`/`edx` scratch register phase across both virtual `AsCreature()` calls.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

struct CCreature {
    int GetProperty();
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
    int ExecuteGetCreaturePropCmd(int nCommandId, int nNumParams);
};

int CScriptCommandHandler::ExecuteGetCreaturePropCmd(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pWorld->m_pVirtualMachine;
    unsigned int oid;
    int nResult = 0;

    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }

    CGameObject* pObj = g_pWorld->GetObjectManager()->GetObjectById(CObjectId(oid));
    if (pObj != 0 && nCommandId == 0x31) {
        if (pObj->AsCreature() != 0) {
            nResult = pObj->AsCreature()->GetProperty();
        } else {
            nResult = 0;
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
