// Function: je_game_00486270
// Address:  0x00486270 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:39:53.401Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00486270
/*
 * Notes:
 * NWScript virtual machine command handler at 0x00486270 (BioWare_GameLogic.cpp), a sister routine to 0x00482930 that queries a distinct 16-byte CResRef property (via 0x004d9ca0) on a game object. It fetches the VM from g_pApp+0x9c, initializes a local 12-byte engine string, and pops an object ID (returning -100 on pop failure). If the popped ID is OBJECT_INVALID (0xFFFFFFFF), it substitutes the current script caller object ID from g_pApp+0xa0 -> GetCurrentObject() -> vtable+0x7c -> +0x78. It resolves the CGameObject through inline FindObject(uint32_t), checks both the object and its vtable+0x7c interface, converts the returned 16-byte CResRef to a C string, assigns it to the local string, and pushes it onto the VM stack (returning -99 on push failure or 0 on success). Modders writing scripts that inspect object resource references can expect an empty string when the target object is missing or lacks the vtable+0x7c interface.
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
    CResRef16 GetTemplateResRef();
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
    int32_t ExecuteCommandGetTemplateResRef(int32_t nCmd, int32_t nArgs);
};

int32_t CCommandHandler::ExecuteCommandGetTemplateResRef(int32_t nCmd, int32_t nArgs) {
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
        sOut = pObj->GetSub7C()->GetTemplateResRef().GetResRefStr();
    }
    if (!pVM->StackPushString(sOut)) {
        return -99;
    }
    return 0;
}
