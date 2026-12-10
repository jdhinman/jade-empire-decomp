// Function: je_game_004854b0
// Address:  0x004854b0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:47:56.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004854b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetLastAttacker implements a NWScript virtual machine command handler that resolves OBJECT_SELF to a creature, reads its last attacker object ID (defaulting to 0xFFFFFFFF if not a creature), and pushes it onto the VM stack.
 * 
 * Parameters: int nCommandId and int nNumParams (standard 8-byte __thiscall script command signature returning with ret 8).
 * 
 * Key globals and fields: CNWVirtualMachineCommands::m_oidObjectSelf (+0x8), g_pAppManager->m_pVirtualMachine (+0x9C, StackPushObject), g_pAppManager->m_pClientExoApp (+0xA0, GetGameObject), CGameObject::AsCreature() (vtable +0x3C), and CNWSCreature::m_oidLastAttacker (+0x3C4).
 * 
 * Algorithm: Copies m_oidObjectSelf onto the stack and calls GetGameObject(&oidSelf). Initializes oidResult = 0xFFFFFFFF (or edi, -1). Calls pObj->AsCreature(); if non-null, calls AsCreature() again and copies m_oidLastAttacker through CObjectId::operator= (which guards against self-assignment). Pushes oidResult via StackPushObject and returns 0 on success or -99 on overflow.
 * 
 * Compiler codegen details: MSVC 7.1 inlines CObjectId::operator='s self-assignment check (lea ecx, [esp+0xC]; cmp ecx, eax; je) and lowers the final push check to branchless neg/sbb/and 0x63/add -99.
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId& operator=(const CObjectId& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }
};

class CNWSCreature {
public:
    int m_nPad0[241];
    CObjectId m_oidLastAttacker;
    CObjectId& GetLastAttacker() { return m_oidLastAttacker; }
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CNWSCreature* AsCreature();
};

class CVirtualMachine {
public:
    int StackPushObject(CObjectId oid);
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(const CObjectId& oid);
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int m_nPad0[2];
    CObjectId m_oidObjectSelf;

    CObjectId GetObjectSelf() { return m_oidObjectSelf; }
    int ExecuteCommandGetLastAttacker(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandGetLastAttacker(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CGameObject* pObj = g_pAppManager->GetClientExoApp()->GetGameObject(GetObjectSelf());
    CObjectId oidResult;
    oidResult.m_nId = 0xffffffff;
    if (pObj->AsCreature()) {
        CObjectId oidTmp;
        oidTmp = pObj->AsCreature()->GetLastAttacker();
        oidResult = oidTmp;
    }
    return pVM->StackPushObject(oidResult) ? 0 : -99;
}
