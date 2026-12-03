// Function: je_game_00482930
// Address:  0x00482930 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:33:36.890Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482930
/*
 * Notes:
 * NWScript virtual machine command handler at 0x00482930 (BioWare_GameLogic.cpp) implementing a string-returning object ResRef query (such as GetResRef). It reads the active script VM from g_pApp+0x9c, constructs a local 12-byte string result, and pops an object ID from the VM stack (returning error code -100 if the pop fails). When the popped ID equals OBJECT_INVALID (0xFFFFFFFF), it resolves the current script caller via g_pApp+0xa0 -> GetCurrentObject() -> vtable+0x7c -> field +0x78. It then looks up the CGameObject through an inline FindObject(uint32_t) wrapper around GetGameObject(const uint32_t*). If the object and its vtable+0x7c sub-object are non-null, it retrieves the 16-byte CResRef by value, converts it to a C string, assigns it to the local string, and pushes the string onto the VM stack (returning -99 on push failure or 0 on success). Modders inspecting custom NWScript object ResRef lookups can trace missing or empty strings to either a null vtable+0x7c cast or an unresolved object ID.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    CString0C();
    ~CString0C();
    CString0C& operator=(const char* psz);
};

struct CResRef16 {
    int32_t m_nData[4];
    const char* GetResRefStr();
};

struct CSub7C {
    int32_t m_pad[30];
    uint32_t m_o78;
    CResRef16 GetResRef();
};

struct CGameObject {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual CSub7C* GetSub7C();
};

struct CVM {
    int32_t StackPopObject(uint32_t* pOut);
    int32_t StackPushString(const CString0C& sVal);
};

struct CObjectMgr {
    CGameObject* GetCurrentObject();
    CGameObject* GetGameObject(const uint32_t* pOid);
    CGameObject* FindObject(uint32_t oid) {
        return GetGameObject(&oid);
    }
};

struct CApp {
    int32_t m_pad[39];
    CVM* m_pVM;
    CObjectMgr* m_pObjMgr;
};

extern CApp* g_pApp;

struct CCommandHandler {
    int32_t ExecuteCommandGetResRef(int32_t nCmd, int32_t nArgs);
};

int32_t CCommandHandler::ExecuteCommandGetResRef(int32_t nCmd, int32_t nArgs) {
    CVM* pVM = g_pApp->m_pVM;
    CString0C sOut;
    uint32_t oObj;
    if (!pVM->StackPopObject(&oObj)) {
        return -100;
    }
    if (oObj == 0xffffffff) {
        oObj = g_pApp->m_pObjMgr->GetCurrentObject()->GetSub7C()->m_o78;
    }
    CGameObject* pObj = g_pApp->m_pObjMgr->FindObject(oObj);
    if (pObj && pObj->GetSub7C()) {
        sOut = pObj->GetSub7C()->GetResRef().GetResRefStr();
    }
    if (!pVM->StackPushString(sOut)) {
        return -99;
    }
    return 0;
}
