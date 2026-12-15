// Function: je_game_00492460
// Address:  0x00492460 (446 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:49:12.340Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492460
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandSetObjectState (BioWare_GameLogic.cpp) is an NWScript VM action handler serving two related script commands (command ID 0x3d6 with an explicit string name parameter, and its sibling using the target object's tag).
 * 
 * Parameters & Layout:
 * - nCommandId ([esp+0x70]): NWScript command ID (branches on 0x3d6 = 982).
 * - nNumParams ([esp+0x74]): VM parameter count (unused).
 * - g_pClientExoApp (0x76c924): +0x9c CVirtualMachine* m_pVirtualMachine, +0xa0 CWorldManager* m_pWorldManager.
 * - CGameObject: +0x20 CExoString m_sTag, vtable +0x24 AsCreature() -> CCreature (+0x1b8 anim controller, 0x4fb1e0 GetStateController).
 * 
 * Algorithm & Side Effects:
 * Pops an object ID (initialized to g_oidInvalid) and an integer value from the VM stack, returning -100 (VM_ERROR_STACK_UNDERFLOW) on failure. Resolves the target CGameObject via CWorldManager::GetGameObject (0x461950). For command 0x3d6, it pops a CExoString name (returning -100 on underflow), then if pObject is non-null it constructs a 0x44-byte CStateController (0x479fc0), loads the state from pObject->GetArea()->m_pResourceTable (+0x248, 0x466b90), and applies it via 0x467600(pObject, nValue, 1). For the non-0x3d6 command, it copies pObject->m_sTag and applies the state through the creature's existing controller if AsCreature() and its +0x1b8 anim controller are non-null.
 * 
 * Codegen:
 * Separate early-return checks keep the first return -100 inline, caching pResTable matches argument push ordering, and the inline GetWorldManager() accessor matches the exact eax/edx register phase across all 128 instructions.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocId;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CObjectId {
    unsigned long m_nId;
    CObjectId(unsigned long nId) : m_nId(nId) {}
};

extern unsigned long g_oidInvalid;

class CGameObject;

class CStateController {
public:
    int m_nFields[17];

    CStateController();
    ~CStateController();

    void LoadFromResource(void* pResourceTable, CExoString* pName);
    void ApplyState(CGameObject* pTarget, int nValue, int bFlag);
};

class CArea {
public:
    int m_nPad000[146];
    void* m_pResourceTable;
};

class CCreature {
public:
    int m_nPad000[110];
    void* m_pAnimController;

    CStateController* GetStateController();
};

class CGameObject {
public:
    int m_nPad004[7];
    CExoString m_sTag;

    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual CCreature* AsCreature();

    CArea* GetArea();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOutId);
    int StackPopInteger(int* pOutValue);
    int StackPopString(CExoString* pOutString);
};

class CWorldManager {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CClientExoApp {
public:
    int m_nPad000[39];
    CVirtualMachine* m_pVirtualMachine;
    CWorldManager* m_pWorldManager;
    CWorldManager* GetWorldManager() { return m_pWorldManager; }
};

extern CClientExoApp* g_pClientExoApp;

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandSetObjectState(int nCommandId, int nNumParams);
};

int CSWVirtualMachineCommands::ExecuteCommandSetObjectState(int nCommandId, int nNumParams) {
    unsigned long oidTarget;
    int nValue;
    CExoString sName;

    oidTarget = g_oidInvalid;
    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CGameObject* pObject = g_pClientExoApp->GetWorldManager()->GetGameObject(oidTarget);
    if (nCommandId == 0x3d6) {
        if (!pVM->StackPopString(&sName)) {
            return -100;
        }
    } else {
        if (pObject != 0) {
            sName = pObject->m_sTag;
        }
    }

    if (pObject != 0) {
        if (nCommandId != 0x3d6) {
            if (pObject->AsCreature() != 0 && pObject->AsCreature()->m_pAnimController != 0) {
                pObject->AsCreature()->GetStateController()->ApplyState(pObject, nValue, 1);
            }
        } else {
            CStateController controller;
            void* pResTable = pObject->GetArea()->m_pResourceTable;
            controller.LoadFromResource(pResTable, &sName);
            controller.ApplyState(pObject, nValue, 1);
        }
    }

    return 0;
}
