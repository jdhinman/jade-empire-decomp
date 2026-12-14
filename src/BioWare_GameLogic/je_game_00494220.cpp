// Function: je_game_00494220
// Address:  0x00494220 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:51:14.157Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494220
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandSetCreatureStance implements an Aurora NWScript virtual machine command that sets a non-party creature's 16-bit combat stance field when the requested stance index is within [0, 3]. Using the __thiscall convention with two unused stack parameters (nCommandId and nParameters, ret 0x8), it retrieves g_pAppManager->m_pVirtualMachine (+0x9C) and initializes nStance to 0.
 * 
 * It pops a target object ID via StackPopObject(&oidTarget) and an integer stance via StackPopInt(&nStance), returning VM error code -100 (0xFFFFFF9C) immediately if either pop fails. It then wraps oidTarget into a CObjectId and looks up the object via g_pAppManager->m_pServerExoApp->GetGameObjectById (+0xA0). If the object exists, its virtual AsCreature() cast (vtable +0x18) is non-null, and its virtual IsPartyMember() check (vtable +0x28) returns 0, the handler verifies 0 <= nStance < 4 and writes (short)nStance into m_nCombatStance at offset +0x4F8 on CCreature before returning 0.
 * 
 * Under MSVC 7.1 /O2, declaring pVM before nStance = 0 schedules the zero-initialization after push ecx, and capturing (short)nStance into a local short promotes nStance into edi across the second AsCreature() virtual call.
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId(unsigned int nId) : m_nId(nId) {}
};

class CCreature {
public:
    unsigned char m_pad000[0x4f8];
    short m_nCombatStance;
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
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int IsPartyMember();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pOutId);
    int StackPopInt(int* pOutInt);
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
    int ExecuteCommandSetCreatureStance(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandSetCreatureStance(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int oidTarget;
    int nStance = 0;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInt(&nStance)) {
        return -100;
    }

    CObjectId oidLookup(oidTarget);
    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pApp->GetGameObjectById(oidLookup);
    if (pObj && pObj->AsCreature() && !pObj->IsPartyMember()) {
        if (nStance >= 0 && nStance < 4) {
            short nShort = (short)nStance;
            pObj->AsCreature()->m_nCombatStance = nShort;
        }
    }

    return 0;
}
