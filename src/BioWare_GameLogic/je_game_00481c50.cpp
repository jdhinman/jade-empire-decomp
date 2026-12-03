// Function: je_game_00481c50
// Address:  0x00481c50 (247 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:07:06.936Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481c50
/*
 * Notes:
 * CScriptCmds::ExecuteCommandGetName (0x00481c50, 247 bytes) is an NWScript command handler (ret 0x8) servicing script command IDs 0x22 and 0x23. It caches the virtual machine pointer from g_pEngine->m_pVM (+0x9c), initializes an empty 12-byte CExoString sResult on the stack (EH state 0), copies the script caller object ID from this->m_oidCaller (+0x08), and resolves the CGameObject* through g_pEngine->m_pObjMgr (+0xa0)->GetGameObject(oid). If the object exists, nCmd == 0x22 calls GetName22() (0x00479e20) under EH state 1 and nCmd == 0x23 calls GetName23() (0x00479e70) under EH state 2, assigning the returned CExoString temporary into sResult. Finally it pushes sResult onto the VM stack via StackPushString(sResult) (0x00694b40), returning -99 (0xffffff9d) if the stack push fails or 0 on success. Modders adding custom script name/tag queries can extend the nCmd dispatch chain in this handler.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szVal);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CGameObject {
    CExoString GetName22();
    CExoString GetName23();
};

struct CObjectManager {
    CGameObject* GetGameObject(const uint32_t& oid);
};

struct CVirtualMachine {
    int32_t StackPushString(const CExoString& sVal);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CObjectManager* m_pObjMgr;

    CObjectManager* GetObjMgr() { return m_pObjMgr; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t m_nPad00;
    int32_t m_nPad04;
    uint32_t m_oidCaller;

    int32_t ExecuteCommandGetName(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommandGetName(int32_t nCmd, int32_t nParams) {
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    CExoString sResult("");
    uint32_t oid = m_oidCaller;
    CObjectManager* pMgr = g_pEngine->GetObjMgr();
    CGameObject* pObj = pMgr->GetGameObject(oid);
    if (pObj != 0) {
        if (nCmd == 0x22) {
            sResult = pObj->GetName22();
        } else if (nCmd == 0x23) {
            sResult = pObj->GetName23();
        }
    }
    if (!pVM->StackPushString(sResult)) {
        return -99;
    }
    return 0;
}
