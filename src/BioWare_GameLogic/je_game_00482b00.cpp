// Function: je_game_00482b00
// Address:  0x00482b00 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:29:15.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482b00
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetMovementRate implements an Aurora NWScript virtual machine command handler that queries a floating-point movement rate factor from a creature's stats block. Using __thiscall with two unused 32-bit stack arguments (nCommandId and nParameters, cleaned via ret 0x8), the function retrieves the global CVirtualMachine pointer from g_pAppManager->m_pVirtualMachine (offset +0x9C) and initializes fResult to 0.0f.
 * 
 * It pops a target object ID from the VM stack via CVirtualMachine::StackPopObject. If the pop fails, the handler immediately returns VM error code -100 (0xFFFFFF9C). Otherwise, it wraps the raw 32-bit object ID into a CObjectId and looks up the object via g_pAppManager->m_pServerExoApp->GetGameObjectById (m_pServerExoApp at offset +0xA0). If the object exists and its virtual AsCreature() cast (vtable offset +0x18) returns non-null, the handler reads the creature's CCreatureStats pointer at offset +0x524 and invokes GetMovementRateFactor(), storing the x87 return value into fResult.
 * 
 * Finally, the handler pushes fResult onto the VM stack via CVirtualMachine::StackPushFloat and returns 0 on success or -99 (0xFFFFFF9D) on stack overflow. Under MSVC 7.1 /O2, caching CServerExoApp* after constructing CObjectId aligns the scratch register phase (eax/ecx/edx) and branchless ternary sequence (neg/sbb/and 0x63/add -99).
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

class CCreatureStats {
public:
    float GetMovementRateFactor();
};

class CCreature {
public:
    unsigned char m_pad00[0x524];
    CCreatureStats* m_pStats;
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual CCreature* AsCreature();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutId);
    int StackPushFloat(float fVal);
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
    int ExecuteCommandGetMovementRate(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetMovementRate(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fResult = 0.0f;
    unsigned int oidTarget;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }

    CObjectId oidLookup(oidTarget);
    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pApp->GetGameObjectById(oidLookup);
    if (pObj && pObj->AsCreature()) {
        fResult = pObj->AsCreature()->m_pStats->GetMovementRateFactor();
    }

    return pVM->StackPushFloat(fResult) ? 0 : -99;
}
