// Function: je_game_00486e20
// Address:  0x00486e20 (285 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:14:51.358Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00486e20
/*
 * Notes:
 * This NWScript command reads an object and a small integer index from the VM stack, resolves the object through the global object manager at g_pAppManager+0xa0, and returns a resource-reference string for that index. The index is accepted only in the closed-open range 0..29; values outside that range, a missing object, or a null holder all push an empty string rather than failing the command. Stack underflow returns -100 and a failed StackPushString returns -99. Modders changing the 30-slot table or the +0xc0 getter must keep the same bounds, because scripts rely on the empty-string fallback instead of a VM error. The local CExoString is EH-guarded, so any replacement must preserve the constructor/destructor pair around both pop-failure exits and the final push.
 */

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nAlloc;
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szVal);
};

struct CResRefHolder {
    const char* GetResRefStr();
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual CResRefHolder* GetIndexedResRef(int nIndex);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPopInteger(int* pValue);
    int StackPushString(const CExoString& sVal);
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
    int ExecuteCommandGetIndexedResRef(int nCommandId, int nParameters);
};

int CScriptCommands::ExecuteCommandGetIndexedResRef(int nCommandId, int nParameters) {
    CExoString sResult;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int oidTarget;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    int nIndex;
    if (!pVM->StackPopInteger(&nIndex)) {
        return -100;
    }
    unsigned int oidLookup = oidTarget;
    CGameObject* pObj = g_pAppManager->GetObjectManager()->GetGameObject(&oidLookup);
    if (pObj != 0 && nIndex >= 0 && nIndex < 0x1e) {
        CResRefHolder* pHolder = pObj->GetIndexedResRef(nIndex);
        if (pHolder != 0) {
            sResult = pHolder->GetResRefStr();
        }
    }
    if (!pVM->StackPushString(sResult)) {
        return -99;
    }
    return 0;
}
