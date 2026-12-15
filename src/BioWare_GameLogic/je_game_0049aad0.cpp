// Function: je_game_0049aad0
// Address:  0x0049aad0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:33:22.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049aad0
/*
 * Notes:
 * NWScript virtual machine command handler that pops a target object ID and an integer parameter from the VM stack and forwards the integer to the target creature's animation controller (CNWVirtualMachineCommands::ExecuteCommandSetAnimationParam, __thiscall, 2 stack arguments, ret 0x8).
 * 
 * Parameters and key fields:
 * - nCommandId / nNumParams (int, int): standard Aurora VM command dispatcher arguments (unused in body).
 * - g_pAppManager->m_pVirtualMachine (+0x9C): CVirtualMachine instance used to pop script arguments via StackPopObject and StackPopInteger.
 * - g_pAppManager->m_pGameObjectManager (+0xA0): CGameObjectManager instance resolving a CObjectId reference into a CGameObject pointer.
 * - CGameObject::AsCreature (vtable offset +0x24): dynamic cast accessor returning CCreatureObject* or null.
 * - CCreatureObject::m_pAnimController (+0x1B8): CAnimationController* receiving SetAnimationParam(nValue).
 * 
 * Algorithm and edge cases:
 * 1. Initializes oidTarget to OBJECT_INVALID (0xFFFFFFFF), nValue to 0, and nErr to 0.
 * 2. Pops oidTarget and nValue from the VM stack; if either pop fails, sets nErr to -100 (stack underflow error) and returns -100 without touching game state.
 * 3. Resolves oidTarget via GetGameObjectById(CObjectId(oidTarget)); if the object exists, casts to CCreatureObject via AsCreature(), and has a non-null m_pAnimController, calls SetAnimationParam(nValue). Returns 0 on success (including no-op when the object is invalid or lacks an animation controller).
 * 
 * Compiler codegen notes (MSVC 7.1 /O2):
 * Holding the return status in `int nErr = 0;` across the if/else causes MSVC to allocate `edi = 0` (`xor edi, edi`) and reuse `edi` for `nValue = 0`, null pointer comparisons, and the success return. Accessing m_pVirtualMachine and m_pGameObjectManager via inline getters plus constructing a temporary CObjectId(oidTarget) reproduces the exact scratch register phase and 0x0c-byte stack frame.
 */

struct CObjectId {
    unsigned long m_nId;
    CObjectId(unsigned long id) : m_nId(id) {}
};

class CAnimationController {
public:
    void SetAnimationParam(int nParam);
};

class CCreatureObject {
public:
    unsigned char m_pad00[0x1B8];
    CAnimationController* m_pAnimController;
};

class CGameObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual CCreatureObject* AsCreature() = 0;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pObjectId);
    int StackPopInteger(int* pValue);
};

class CGameObjectManager {
public:
    CGameObject* GetGameObjectById(const CObjectId& oidTarget);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectManager* m_pGameObjectManager;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameObjectManager* GetGameObjectManager() { return m_pGameObjectManager; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetAnimationParam(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetAnimationParam(int nCommandId, int nNumParams) {
    unsigned long oidTarget = 0xFFFFFFFF;
    int nValue = 0;
    int nErr = 0;

    if (!g_pAppManager->GetVirtualMachine()->StackPopObject(&oidTarget) ||
        !g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)) {
        nErr = -100;
    } else {
        CGameObject* pObject = g_pAppManager->GetGameObjectManager()->GetGameObjectById(CObjectId(oidTarget));
        if (pObject != 0 && pObject->AsCreature() != 0 && pObject->AsCreature()->m_pAnimController != 0) {
            CCreatureObject* pCreature = pObject->AsCreature();
            pCreature->m_pAnimController->SetAnimationParam(nValue);
        }
    }
    return nErr;
}
