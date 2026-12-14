// Function: je_game_00483530
// Address:  0x00483530 (163 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:19.254Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483530
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetLastEnteredBy implements an Aurora NWScript virtual machine command that returns the object ID of the creature that last entered a trigger or opened a door. Using the __thiscall convention with two unused stack arguments (nCommandId and nParameters, ret 0x8), it initializes nResult to 0xFFFFFFFF (OBJECT_INVALID) and retrieves g_pAppManager->m_pVirtualMachine (+0x9C).
 * 
 * If this->m_bObjectSelfValid (+0x04) equals 1, it resolves this->m_oidObjectSelf (+0x08) via g_pAppManager->m_pServerExoApp->GetGameObjectById (+0xA0). When the object exists, it extracts the 5-bit object type from pObj->m_oidSelf (+0x08) using (m_nId & g_nObjectTypeMask) >> g_nObjectTypeShift (mask 0xF8000000, shift 27) and dispatches via a switch statement: for type 4 (trigger), it calls virtual AsTrigger() (vtable +0x24) and copies m_oidLastEntered (+0x188); for type 9 (door), it calls virtual AsDoor() (vtable +0x3C) and copies m_oidLastOpened (+0x3C4). Finally, it pushes nResult via StackPushObject and returns 0 on success or -99 (0xFFFFFF9D) on failure.
 * 
 * Under MSVC 7.1 /O2, using a switch on nObjType places the case 9 block before case 4, and assigning through a local CObjectId with an explicit self-assignment check reproduces the exact cmp ecx, eax; je sequence across all 59 instructions.
 */

struct CObjectId {
    unsigned int m_nId;

    CObjectId() {}
    CObjectId(unsigned int nId) : m_nId(nId) {}
    CObjectId& operator=(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
        return *this;
    }
};

class CTriggerObject {
public:
    unsigned char m_pad000[0x188];
    CObjectId m_oidLastEntered;
};

class CDoorObject {
public:
    unsigned char m_pad000[0x3c4];
    CObjectId m_oidLastOpened;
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
    virtual CTriggerObject* AsTrigger();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CDoorObject* AsDoor();

    unsigned char m_pad04[0x4];
    CObjectId m_oidSelf;
};

class CVirtualMachine {
public:
    int StackPushObject(unsigned int nObjId);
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
extern unsigned int g_nObjectTypeMask;
extern unsigned int g_nObjectTypeShift;

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x4];
    int m_bObjectSelfValid;
    unsigned int m_oidObjectSelf;

    int ExecuteCommandGetLastEnteredBy(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetLastEnteredBy(int nCommandId, int nParameters) {
    unsigned int nResult = 0xffffffff;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;

    if (m_bObjectSelfValid == 1) {
        CGameObject* pObj = g_pAppManager->m_pServerExoApp->GetGameObjectById(CObjectId(m_oidObjectSelf));
        if (pObj) {
            unsigned int nObjType = (pObj->m_oidSelf.m_nId & g_nObjectTypeMask) >> g_nObjectTypeShift;
            switch (nObjType) {
                case 4: {
                    CTriggerObject* pTrig = pObj->AsTrigger();
                    if (pTrig) {
                        CObjectId oidTmp;
                        oidTmp = pTrig->m_oidLastEntered;
                        nResult = oidTmp.m_nId;
                    }
                    break;
                }
                case 9: {
                    CDoorObject* pDoor = pObj->AsDoor();
                    if (pDoor) {
                        CObjectId oidTmp;
                        oidTmp = pDoor->m_oidLastOpened;
                        nResult = oidTmp.m_nId;
                    }
                    break;
                }
            }
        }
    }

    return pVM->StackPushObject(nResult) ? 0 : -99;
}
