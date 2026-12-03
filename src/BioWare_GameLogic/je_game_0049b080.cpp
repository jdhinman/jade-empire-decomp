// Function: je_game_0049b080
// Address:  0x0049b080 (273 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:10:38.334Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049b080
/*
 * Notes:
 * NWScript built-in command handler that checks whether a target object belongs to a tagged container/group object and returns that container object ID (or 0xffffffff / OBJECT_INVALID). It pops a 32-bit object ID (je_crt_00694ca0) and a CExoString tag (je_crt_00694af0) from the virtual machine stack at g_pEngine->m_pVM (+0x9c). If both pops succeed, it looks up the tag through g_pEngine->m_pSubA0 (+0xa0)->je_game_00424710(sTag, 0, 0) and resolves the object pointer via je_game_00461950. When the object exists and virtual downcast slot +0x18 returns a non-null subtype pointer, it tests whether the subobject collection at +0x550 contains nObjId via je_crt_004fc770; if so, it records the container ID from offset +0x8. If either pop fails, it sets error code -100 (0xffffff9c). In all cases it pushes the resulting ID via je_crt_00694cf0 (setting -99 on push failure) and destroys the local CExoString via je_render_005a1a50. Modders calling this NWScript command should note that invalid tags or non-matching objects cleanly return OBJECT_INVALID.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

struct CSub550 {
    int32_t Contains(uint32_t nObjId);
};

struct CGameObj {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual CGameObj* V18();

    int32_t m_nField04;
    uint32_t m_id08;
    char m_pad0C[0x550 - 0xc];
    CSub550* m_pSub550;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pId);
    int32_t StackPopString(CExoString* pStr);
    int32_t StackPushObject(uint32_t nId);
};

struct CSubA0 {
    uint32_t FindByTag(const CExoString& sTag, int32_t a, int32_t b);
    CGameObj* GetObj(const uint32_t& id);
};

struct CEngine {
    char m_pad0[0x9c];
    CVirtualMachine* m_pVM;
    CSubA0* m_pSubA0;

    CVirtualMachine* GetVM() { return m_pVM; }
    CSubA0* GetSubA0() { return m_pSubA0; }
};

extern CEngine* g_pEngine;

struct CScriptCmds {
    int32_t ExecuteCommandCheckTag(int32_t nCmdId, int32_t nNumParams);
};

int32_t CScriptCmds::ExecuteCommandCheckTag(int32_t nCmdId, int32_t nNumParams) {
    int32_t nRet;
    uint32_t nObjId = 0xffffffff;
    CExoString sTag;
    nRet = 0;
    uint32_t idResult = 0xffffffff;
    if (g_pEngine->GetVM()->StackPopObject(&nObjId) && g_pEngine->GetVM()->StackPopString(&sTag)) {
        uint32_t idFound = g_pEngine->GetSubA0()->FindByTag(sTag, 0, 0);
        CGameObj* pObj = g_pEngine->GetSubA0()->GetObj(idFound);
        if (pObj != 0 && pObj->V18() != 0) {
            CGameObj* pSub = pObj->V18();
            if (pSub->m_pSub550->Contains(nObjId)) {
                idResult = pSub->m_id08;
            }
        }
    } else {
        nRet = -100;
    }
    if (!g_pEngine->GetVM()->StackPushObject(idResult)) {
        nRet = -99;
    }
    return nRet;
}
