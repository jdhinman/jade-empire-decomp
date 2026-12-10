// Function: je_game_0047b5c0
// Address:  0x0047b5c0 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:53:08.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047b5c0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandActionAttack (0x0047B5C0) handles NWScript action-queueing commands that enqueue action type 0x1A with a target object ID and integer flag onto the currently executing script object's action queue.
 * 
 * Parameters (thiscall):
 * - this (ECX): CNWVirtualMachineCommands* command dispatcher instance.
 * - nCommandId ([esp+4]): int32_t script command ID; value 0xC4 dispatches to AddActionPriority (0x00479BE0) while other IDs dispatch to AddActionNormal (0x00479C90).
 * - nParameters ([esp+8]): int32_t script parameter count.
 * 
 * Key Structure Offsets:
 * - CNWVirtualMachineCommands + 0x08: CObjectId m_oidObjectRunScript (object running the script).
 * - CAppManager + 0x9C: CVirtualMachine* m_pVirtualMachine.
 * - CAppManager + 0xA0: CServerExoApp* m_pServerExoApp.
 * - CGameObject vtable + 0x18: CServerObject* AsServerObject() virtual downcast.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `int32_t bPassive = 1` and pops `oidTarget` via `CVirtualMachine::StackPopObject(&oidTarget)` followed by `bPassive` via `CVirtualMachine::StackPopInteger(&bPassive)`. Returns VM error -100 (0xFFFFFF9C) if either stack pop fails.
 * 2. Resolves `m_oidObjectRunScript` via `CServerExoApp::GetGameObject`, downcasts via `AsServerObject()`, and verifies `CanQueueAction()`.
 * 3. If eligible, enqueues action 0x1A (group 0xFFFF, param 1: type 3 = `&oidTarget`, param 2: type 1 = `&bPassive`, plus 20 zeroed trailing arguments) via `AddActionPriority` when `nCommandId == 0xC4` or `AddActionNormal` otherwise.
 * 4. Returns 0 on completion.
 * 
 * Compiler Codegen Notes:
 * Splitting the two `StackPop` failure checks into separate `if (...) return -100;` statements places the `-100` early-return epilogue inline between `StackPopInteger` and `GetGameObject`. Calling `AddActionPriority` and `AddActionNormal` with identical 26-argument lists lets MSVC 7.1 hoist all 26 `push` instructions and the `AsServerObject()` virtual call above `cmp nCommandId, 0xc4; jne`.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_nId;
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPopObject(uint32_t* pObjectId);
};

class CServerObject {
public:
    int32_t CanQueueAction();
    void AddActionPriority(int32_t nActionId, int32_t nGroupId,
                           int32_t nType1, void* pParam1,
                           int32_t nType2, void* pParam2,
                           int32_t p01, int32_t p02, int32_t p03, int32_t p04, int32_t p05,
                           int32_t p06, int32_t p07, int32_t p08, int32_t p09, int32_t p10,
                           int32_t p11, int32_t p12, int32_t p13, int32_t p14, int32_t p15,
                           int32_t p16, int32_t p17, int32_t p18, int32_t p19, int32_t p20);
    void AddActionNormal(int32_t nActionId, int32_t nGroupId,
                         int32_t nType1, void* pParam1,
                         int32_t nType2, void* pParam2,
                         int32_t p01, int32_t p02, int32_t p03, int32_t p04, int32_t p05,
                         int32_t p06, int32_t p07, int32_t p08, int32_t p09, int32_t p10,
                         int32_t p11, int32_t p12, int32_t p13, int32_t p14, int32_t p15,
                         int32_t p16, int32_t p17, int32_t p18, int32_t p19, int32_t p20);
};

class CGameObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual CServerObject* AsServerObject();
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    uint8_t m_pad00[0x08];
    CObjectId m_oidObjectRunScript;

    int32_t ExecuteCommandActionAttack(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandActionAttack(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    uint32_t oidTarget;
    int32_t bPassive = 1;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bPassive)) {
        return -100;
    }

    CObjectId oidSelf = m_oidObjectRunScript;
    CGameObject* pObj = g_pAppManager->GetServerExoApp()->GetGameObject(oidSelf);
    if (pObj && pObj->AsServerObject() && pObj->AsServerObject()->CanQueueAction()) {
        if (nCommandId == 0xC4) {
            pObj->AsServerObject()->AddActionPriority(0x1A, 0xFFFF, 3, &oidTarget, 1, &bPassive,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            pObj->AsServerObject()->AddActionNormal(0x1A, 0xFFFF, 3, &oidTarget, 1, &bPassive,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }

    return 0;
}
