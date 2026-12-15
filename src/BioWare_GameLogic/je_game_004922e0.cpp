// Function: je_game_004922e0
// Address:  0x004922e0 (377 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:33:21.815Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004922e0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandCreateObject implements the NWScript CreateObject(int nObjectType, string sTemplate, location lLocation) VM command, instantiating a game object from a template ResRef, positioning and orienting it at the popped CScriptLocation, and pushing the resulting object ID onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - (nCommandId, nParameters): unused __thiscall VM command arguments (ret 0x8).
 * - g_pAppManager: +0x9c m_pVirtualMachine (StackPopInteger, StackPopString, StackPopEngineStructure, StackPushObject), +0xa0 m_pServerExoApp (CreateObject(CResRef, int)).
 * - CGameObject: +0x08 m_oidSelf, vtable +0x74 AsNWSObject() -> CNWSObject*, vtable +0xac FinalizeCreation().
 * - CScriptLocation (popped as engine structure type 2): +0x00 m_vPosition (CVector), +0x0c m_vOrientation (CVector).
 * 
 * Algorithm & Return Codes:
 * 1. Initializes oidResult = g_oidInvalid (OBJECT_INVALID) and pops nObjectType, sTemplate, and pLocation via three separate checks, returning -100 (0xffffff9c) on any stack underflow.
 * 2. Calls pApp->CreateObject(sTemplate.CStr(), nObjectType) using implicit CResRef(const char*) construction directly into the stack argument slot.
 * 3. If pObj and pObj->AsNWSObject() are non-NULL, applies SetPosition, SetOrientation, FinalizeCreation(), and captures pObj->m_oidSelf.
 * 4. Deletes pLocation if non-NULL, pushes oidResult via StackPushObject, and returns -99 (0xffffff9d) on push failure or 0 on success.
 * 
 * Codegen: Separate if (!StackPop...) checks merge into a single inline -100 epilogue right after the third pop, and caching pApp loads m_pServerExoApp into esi before CResRef construction.
 */

struct CVector {
    float x;
    float y;
    float z;
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
    const char* CStr() const;
};

struct CResRef {
    unsigned int m_resRef[4];

    CResRef(const char* szName);
};

struct CScriptLocation {
    CVector m_vPosition;
    CVector m_vOrientation;
    unsigned int m_oidArea;

    ~CScriptLocation();
};

class CNWSObject {
public:
    void SetPosition(const CVector& vPos);
    void SetOrientation(const CVector& vOrient);
};

class CGameObject {
public:
    unsigned char m_pad04[0x04];
    unsigned int m_oidSelf;

    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28();
    virtual CNWSObject* AsNWSObject();
    virtual void VFunc30(); virtual void VFunc31(); virtual void VFunc32(); virtual void VFunc33();
    virtual void VFunc34(); virtual void VFunc35(); virtual void VFunc36(); virtual void VFunc37();
    virtual void VFunc38(); virtual void VFunc39(); virtual void VFunc40(); virtual void VFunc41();
    virtual void VFunc42();
    virtual void FinalizeCreation();
};

class CServerExoApp {
public:
    CGameObject* CreateObject(CResRef cResRef, int nObjectType);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
    int StackPopString(CExoString* pOutString);
    int StackPopEngineStructure(int nStructureType, void** ppOutStructure);
    int StackPushObject(unsigned int oidValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;
extern unsigned int g_oidInvalid;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandCreateObject(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandCreateObject(int nCommandId, int nParameters) {
    CScriptLocation* pLocation;
    int nObjectType;
    CExoString sTemplate;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int oidResult = g_oidInvalid;

    if (!pVM->StackPopInteger(&nObjectType)) {
        return -100;
    }
    if (!pVM->StackPopString(&sTemplate)) {
        return -100;
    }
    if (!pVM->StackPopEngineStructure(2, (void**)&pLocation)) {
        return -100;
    }

    CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
    CGameObject* pObj = pApp->CreateObject(sTemplate.CStr(), nObjectType);
    if (pObj) {
        CNWSObject* pNWSObj = pObj->AsNWSObject();
        if (pNWSObj) {
            pNWSObj->SetPosition(pLocation->m_vPosition);
            pNWSObj->SetOrientation(pLocation->m_vOrientation);
            pObj->FinalizeCreation();
            oidResult = pObj->m_oidSelf;
        }
    }

    if (pLocation) {
        delete pLocation;
        pLocation = 0;
    }

    if (!pVM->StackPushObject(oidResult)) {
        return -99;
    }
    return 0;
}
