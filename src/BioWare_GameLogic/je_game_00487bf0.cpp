// Function: je_game_00487bf0
// Address:  0x00487bf0 (357 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:17:54.954Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00487bf0
/*
 * Notes:
 * This NWScript command reads or writes area-settings fields selected by command id. Ids 0x3c9-0x3cc and 0x3ce-0x3d2 push a float from CAreaSettings offsets 0x64, 0x68, 0x6c, 0x70, 0x80, 0x84, 0x88, 0x94, and 0x98. Id 0x3cd pops a string from the VM and assigns it into the CExoString at settings+0x74, which sits between the two float groups. The object must resolve and AsArea must succeed; otherwise the command returns 0 without pushing. Stack underflow and a failed float push both return -100, unlike the more common -99 push error. Modders editing area audio or environment tables should keep the 0x74 string between those float slots.
 */

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nAlloc;
    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CAreaSettings {
    unsigned char m_pad00[0x64];
    float m_fField64;
    float m_fField68;
    float m_fField6C;
    float m_fField70;
    CExoString m_sField74;
    float m_fField80;
    float m_fField84;
    float m_fField88;
    unsigned char m_pad8c[0x08];
    float m_fField94;
    float m_fField98;
};

struct CArea {
    unsigned char m_pad00[0x1b8];
    CAreaSettings* m_pSettings;
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20();
    virtual CArea* AsArea();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPopString(CExoString* pOut);
    int StackPushFloat(float* pVal);
};

class CObjectManager {
public:
    CGameObject* GetGameObject(const unsigned int* pObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;
    CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CAppManager* g_pAppManager;

class CScriptCommands {
public:
    int ExecuteCommandGetAreaAudio(int nCommandId, int nParameters);
};

int CScriptCommands::ExecuteCommandGetAreaAudio(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int oidTarget;
    int nPushed = 1;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    unsigned int oidLookup = oidTarget;
    CGameObject* pObj = g_pAppManager->GetObjectManager()->GetGameObject(&oidLookup);
    if (pObj != 0 && pObj->AsArea() != 0) {
        CExoString sTmp;
        CAreaSettings* pSet = pObj->AsArea()->m_pSettings;
        int bPush = 1;
        switch (nCommandId) {
        case 0x3c9:
            pSet = (CAreaSettings*)((char*)pSet + 0x64);
            break;
        case 0x3ca:
            pSet = (CAreaSettings*)((char*)pSet + 0x68);
            break;
        case 0x3cb:
            pSet = (CAreaSettings*)((char*)pSet + 0x6c);
            break;
        case 0x3cc:
            pSet = (CAreaSettings*)((char*)pSet + 0x70);
            break;
        case 0x3cd:
            nPushed = pVM->StackPopString(&sTmp);
            if (nPushed != 0) {
                pSet->m_sField74 = sTmp;
            }
            bPush = 0;
            break;
        case 0x3ce:
            pSet = (CAreaSettings*)((char*)pSet + 0x80);
            break;
        case 0x3cf:
            pSet = (CAreaSettings*)((char*)pSet + 0x84);
            break;
        case 0x3d0:
            pSet = (CAreaSettings*)((char*)pSet + 0x88);
            break;
        case 0x3d1:
            pSet = (CAreaSettings*)((char*)pSet + 0x94);
            break;
        case 0x3d2:
            pSet = (CAreaSettings*)((char*)pSet + 0x98);
            nPushed = pVM->StackPushFloat((float*)pSet);
            bPush = 0;
            break;
        default:
            bPush = 0;
            break;
        }
        if (bPush != 0) {
            nPushed = pVM->StackPushFloat((float*)pSet);
        }
    }
    if (!nPushed) {
        return -100;
    }
    return 0;
}
