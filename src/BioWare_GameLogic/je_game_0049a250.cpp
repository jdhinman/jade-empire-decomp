// Function: je_game_0049a250
// Address:  0x0049a250 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:41:59.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049a250
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetVisualParam implements an Aurora NWScript virtual machine command handler that sets a floating-point parameter on an object's Aurora visual node. Using the __thiscall convention with two unused stack arguments (nCommandId and nParameters, ret 0x8), it initializes a local CObjectId oidTarget from g_oidInvalid (0xFFFFFFFF), initializes fVal to 0.0f, and retrieves g_pAppManager->m_pVirtualMachine (+0x9C).
 * 
 * It pops an object ID via StackPopObject(&oidTarget) and a float via StackPopFloat(&fVal), returning -100 (0xFFFFFF9C) if either pop fails. It then loads g_pAppManager->m_pServerExoApp (+0xA0) and checks whether the unsigned m_nVisualEnabled field at offset +0x1EC is greater than zero. When visual updates are enabled, it looks up the target via GetGameObjectById(oidTarget); if found, it chains three virtual calls—pObj->GetVisualProxy() (vtable +0xCC), GetVisualNode(0xFF) (vtable +0x0C), and SetVisualParam(fVal) (vtable +0x210)—before returning 0.
 * 
 * Under MSVC 7.1 /O2, keeping both StackPop calls in a single || condition shares the tail -100 epilogue, and checking m_nVisualEnabled > 0 on an unsigned int produces the exact cmp/jbe sequence across all 48 instructions.
 */

#define VPAD4(p) virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3();
#define VPAD16(p) VPAD4(p##a) VPAD4(p##b) VPAD4(p##c) VPAD4(p##d)

struct CObjectId {
    unsigned int m_nId;
};

extern CObjectId g_oidInvalid;

class CAurVisualNode {
public:
    VPAD16(v0) VPAD16(v1) VPAD16(v2) VPAD16(v3)
    VPAD16(v4) VPAD16(v5) VPAD16(v6) VPAD16(v7)
    VPAD4(v8)
    virtual void SetVisualParam(float fVal);
};

class CAurVisualProxy {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CAurVisualNode* GetVisualNode(int nFlags);
};

class CGameObject {
public:
    VPAD16(g0) VPAD16(g1) VPAD16(g2)
    virtual void GFuncC0();
    virtual void GFuncC4();
    virtual void GFuncC8();
    virtual CAurVisualProxy* GetVisualProxy();
};

class CVirtualMachine {
public:
    int StackPopObject(CObjectId* pOutId);
    int StackPopFloat(float* pOutFloat);
};

class CServerExoApp {
public:
    unsigned char m_pad000[0x1ec];
    unsigned int m_nVisualEnabled;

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
    int ExecuteCommandSetVisualParam(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetVisualParam(int nCommandId, int nParameters) {
    CObjectId oidTarget = g_oidInvalid;
    float fVal = 0.0f;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopFloat(&fVal)) {
        return -100;
    }

    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    if (pApp->m_nVisualEnabled > 0) {
        CGameObject* pObj = pApp->GetGameObjectById(oidTarget);
        if (pObj) {
            pObj->GetVisualProxy()->GetVisualNode(0xff)->SetVisualParam(fVal);
        }
    }

    return 0;
}
