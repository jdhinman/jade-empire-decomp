// Function: je_game_004827c0
// Address:  0x004827c0 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:33:16.094Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004827c0
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetObjectStateValue implements an Aurora NWScript virtual machine command handler that queries an integer state field from an object's sub-data record. Using __thiscall with two unused stack arguments (nCommandId and nParameters, ret 0x8), it fetches the global CVirtualMachine pointer from g_pAppManager->m_pVirtualMachine (+0x9C), initializes nResult to 0, and pops an object ID via StackPopObject(&oidTarget), returning -100 (0xFFFFFF9C) on stack underflow.
 * 
 * Notably, the handler then overwrites oidTarget with this->m_oidObjectSelf (offset +0x08 on CVirtualMachineCommands), wraps it into a CObjectId, and resolves it via g_pAppManager->m_pServerExoApp->GetGameObjectById (+0xA0). If the object is non-null and its virtual cast at vtable offset +0x7C (AsSpecialObject) succeeds, the function dereferences m_pSubData at offset +0x74 and reads m_nStateValue at offset +0x78 (or 0 if m_pSubData is null). Finally, it pushes nResult via StackPushInt and returns 0 on success or -99 (0xFFFFFF9D) on failure.
 * 
 * Under MSVC 7.1 /O2, constructing CObjectId(oidTarget) before caching CServerExoApp* matches the exact stack slot reuse ([esp+0xc]/[esp+0x10]) and branchless ternary return sequence (neg/sbb/and 0x63/add -99).
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

struct CObjectSubData {
    unsigned char m_pad00[0x78];
    int m_nStateValue;
};

class CSpecialObject {
public:
    unsigned char m_pad00[0x74];
    CObjectSubData* m_pSubData;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual CSpecialObject* AsSpecialObject();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutId);
    int StackPushInt(int nVal);
};

class CServerExoApp {
public:
    CGameObject* GetGameObjectById(const CObjectId& oid);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x8];
    unsigned int m_oidObjectSelf;

    int ExecuteCommandGetObjectStateValue(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetObjectStateValue(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nResult = 0;
    unsigned int oidTarget;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    oidTarget = m_oidObjectSelf;
    CObjectId oidLookup(oidTarget);
    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pApp->GetGameObjectById(oidLookup);
    if (pObj && pObj->AsSpecialObject()) {
        CObjectSubData* pData = pObj->AsSpecialObject()->m_pSubData;
        nResult = pData ? pData->m_nStateValue : 0;
    }

    return pVM->StackPushInt(nResult) ? 0 : -99;
}
