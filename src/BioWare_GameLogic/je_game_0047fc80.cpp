// Function: je_game_0047fc80
// Address:  0x0047fc80 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:44:58.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047fc80
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandEffectStatBonus implements an Aurora NWScript virtual machine command that constructs a type-10 (0xA) CGameEffect engine structure from a single integer parameter and pushes it onto the VM stack. Using the __thiscall convention with two unused stack arguments (nCommandId and nParameters, ret 0x8), it fetches g_pAppManager->m_pVirtualMachine (+0x9C) and pops an integer nAmount via StackPopInt(&nAmount), returning VM error code -100 (0xFFFFFF9C) on failure.
 * 
 * It allocates a new CGameEffect via g_pAppManager->m_pServerExoApp->CreateEffect(0xA, 0) (+0xA0), sets bits 0x18 on m_nFlags at offset +0x0A, assigns the creator object ID from this->m_oidObjectSelf (+0x08) via SetCreator, and stores nAmount into integer slot 0 via SetIntParam(0, nAmount). It then pushes the effect onto the VM stack via StackPushEngineStructure(0, pEffect), recording -99 (0xFFFFFF9D) if the push fails (0 otherwise), and unconditionally destroys the temporary CGameEffect via delete (invoking ~CGameEffect and operator delete) before returning nResult.
 * 
 * Under MSVC 7.1 /O2, deleting pEffect after StackPushEngineStructure omits the null test on pEffect because pEffect was already dereferenced, matching all 56 instructions exactly.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

class CGameEffect {
public:
    unsigned char m_pad00[0xa];
    unsigned char m_nFlags;

    ~CGameEffect();
    void SetCreator(const CObjectId& oid);
    void SetIntParam(int nIndex, int nVal);
};

class CVirtualMachine {
public:
    int StackPopInt(int* pOutInt);
    int StackPushEngineStructure(int nStructType, void* pStruct);
};

class CServerExoApp {
public:
    CGameEffect* CreateEffect(int nEffectId, int nParam);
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

    int ExecuteCommandEffectStatBonus(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandEffectStatBonus(int nCommandId, int nParameters) {
    int nAmount = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (!pVM->StackPopInt(&nAmount)) {
        return -100;
    }

    CGameEffect* pEffect = g_pAppManager->m_pServerExoApp->CreateEffect(0xa, 0);
    pEffect->m_nFlags |= 0x18;
    pEffect->SetCreator(CObjectId(m_oidObjectSelf));
    pEffect->SetIntParam(0, nAmount);

    int nResult = 0;
    if (!pVM->StackPushEngineStructure(0, pEffect)) {
        nResult = -99;
    }

    if (pEffect) {
        delete pEffect;
    }

    return nResult;
}
