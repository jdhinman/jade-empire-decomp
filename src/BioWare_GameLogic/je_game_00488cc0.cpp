// Function: je_game_00488cc0
// Address:  0x00488cc0 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:25:34.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488cc0
/*
 * Notes:
 * NWScript virtual machine command handler implementing GetTag(object oObject). It constructs an empty CExoString sTag, pops the target object ID from the VM stack (returning VM error -100 on underflow), and resolves the object pointer through the game object array at g_pEngine->m_pSubA0 (+0xa0). If the lookup succeeds (status byte matches g_bOk) and the object pointer is non-null, it copies the object's tag CExoString at offset +0x20 into sTag; otherwise sTag remains empty. Finally it pushes sTag onto the VM stack (returning -99 on push failure, 0 on success).
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CGameObj {
    char m_pad0[0x20];
    CExoString m_sTag;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pnOut);
    int32_t StackPushString(const CExoString& s);
};

struct CSubA0 {
    uint8_t GetObject(const uint32_t& rId, CGameObj** ppObj);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;
    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;
extern uint8_t g_bOk;

struct CServer {
    int32_t ExecuteCommandGetTag(int32_t nCmd, int32_t nParams);
};

int32_t CServer::ExecuteCommandGetTag(int32_t nCmd, int32_t nParams) {
    CExoString sTag;
    CVirtualMachine* pVM = g_pEngine->m_pVM;
    uint32_t nObjId;
    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    uint32_t nLookupId = nObjId;
    CGameObj* pObj;
    CSubA0* pSubA0 = g_pEngine->GetSubA0();
    if (pSubA0->GetObject(nLookupId, &pObj) == g_bOk && pObj != 0) {
        sTag = pObj->m_sTag;
    }
    if (!pVM->StackPushString(sTag)) {
        return -99;
    }
    return 0;
}
