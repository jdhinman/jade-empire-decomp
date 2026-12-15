// Function: je_game_0047f470
// Address:  0x0047f470 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:41:17.193Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047f470
/*
 * Notes:
 * NWScript virtual machine command handler that dispatches a type-3 server popup/notification message to the script-running object (CVirtualMachineCommands::ExecuteCommandShowPopupMessage, __thiscall, 2 stack args, ret 0x8).
 * 
 * Parameters & globals:
 * - this (ECX): CVirtualMachineCommands instance; m_oidObjectRunScript sits at offset 0x08.
 * - nCommandId, nNumParameters: unused command dispatch args (ret 0x8).
 * - g_pExoBase (0x76c924): m_pVirtualMachine at 0x9c, m_pGameObjectArray at 0xa0.
 * - g_nGameObjectArraySuccess (0x6e8470): unsigned char constant (0) indicating CGameObjectArray::GetGameObject succeeded.
 * 
 * Algorithm & side effects:
 * 1. Constructs a 16-byte CExoLocStringEntry (SEH state 0) and a 12-byte CExoString (SEH state 1).
 * 2. Pops oidTarget via StackPopObject and nValue via StackPopInteger. If either pop fails, unwinds both strings and returns -100 (0xffffff9c, VM stack underflow).
 * 3. Resolves m_oidObjectRunScript through g_pExoBase->GetGameObjectArray()->GetGameObject(..., &pObject).
 * 4. If the returned status equals g_nGameObjectArraySuccess, constructs a stack CServerPopupMessage (inline virtual dtor, SEH state 2), calls SendToObject(pObject, 3, nValue), and returns 0.
 * 
 * Codegen: Local frame is 0x2c bytes under MSVC 7.1 /EHsc. Separate early-return checks, int nRes promotion, and inline GetGameObjectArray()/GetScriptObjectId() match all 83 instructions.
 */

class CExoString {
public:
    CExoString();
    ~CExoString();

    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nAllocId;
};

struct CExoLocStringEntry {
    CExoString m_sText;
    int m_nExtra;
};

class CGameObject;

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopObject(unsigned long* pObjectId);
};

class CGameObjectArray {
public:
    unsigned char GetGameObject(const unsigned long& oid, CGameObject** ppObject);
};

class CExoBase {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pGameObjectArray;
    CGameObjectArray* GetGameObjectArray() { return m_pGameObjectArray; }
};

extern CExoBase* g_pExoBase;
extern const unsigned char g_nGameObjectArraySuccess;

class CServerPopupMessage {
public:
    CServerPopupMessage() {}
    virtual ~CServerPopupMessage() {}
    void SendToObject(CGameObject* pObject, int nType, int nValue);
};

class CVirtualMachineCommands {
public:
    unsigned long GetScriptObjectId() { return m_oidObjectRunScript; }
    int ExecuteCommandShowPopupMessage(int nCommandId, int nNumParameters);

    unsigned char m_pad00[0x08];
    unsigned long m_oidObjectRunScript;
};

int CVirtualMachineCommands::ExecuteCommandShowPopupMessage(int nCommandId, int nNumParameters) {
    CVirtualMachine* pVM = g_pExoBase->m_pVirtualMachine;
    CExoLocStringEntry sTitle;
    CExoString sBody;
    unsigned long oidTarget;
    int nValue;

    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    CGameObject* pObject;
    int nRes = g_pExoBase->GetGameObjectArray()->GetGameObject(GetScriptObjectId(), &pObject);
    if (nRes == g_nGameObjectArraySuccess) {
        CServerPopupMessage msg;
        msg.SendToObject(pObject, 3, nValue);
    }

    return 0;
}
