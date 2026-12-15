// Function: je_game_004e73f0
// Address:  0x004e73f0 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:52:00.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e73f0
/*
 * Notes:
 * AddItemToHenchmanStore looks up the henchman store object tagged "j00h_henchstorea" in the active server world and invokes its virtual item-addition handler (vtable slot +0x50) if found.
 * 
 * Parameters & Struct Layout:
 * - nItemParam, nQuantityParam: forwarded directly to CGameObject::AddItemToStore (vtable offset +0x50) via __stdcall (ret 0x8).
 * - Global g_pClientExoApp->m_pWorld (+0xA0): CServerWorld providing FindObjectByTag and GetObjectById.
 * - Local CExoString sTag (12 bytes at -0x18) and uint32 nStoreId (4 bytes at -0x1C).
 * 
 * Algorithm & Edge Cases:
 * - Initializes bResult = 0.
 * - Constructs a scoped CExoString("j00h_henchstorea") and queries FindObjectByTag(&sTag, 0, 0), storing the returned object ID in nStoreId and immediately destroying sTag on scope exit.
 * - Resolves pStore via GetObjectById(&nStoreId). If non-null, calls pStore->AddItemToStore(nItemParam, nQuantityParam) and sets bResult = 1; otherwise returns 0 without side effects.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) uses one SEH state for sTag and a 0x10-byte local frame; initializing bResult = 0 hoists constant 0 into callee-saved esi across both world calls, and inline CClientExoApp::GetWorld() aligns the eax/ecx/edx scratch register phase.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString(const char* pSource);
    ~CExoString();
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void AddItemToStore(int nItemParam, int nQuantityParam);
};

class CServerWorld {
public:
    unsigned int FindObjectByTag(CExoString* pTag, int nNth, int bFlag);
    CGameObject* GetObjectById(unsigned int* pObjectId);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xA0];
    CServerWorld* m_pWorld;

    inline CServerWorld* GetWorld() {
        return m_pWorld;
    }
};

extern CClientExoApp* g_pClientExoApp;

int __stdcall AddItemToHenchmanStore(int nItemParam, int nQuantityParam) {
    int bResult = 0;
    unsigned int nStoreId;
    {
        CExoString sTag("j00h_henchstorea");
        nStoreId = g_pClientExoApp->GetWorld()->FindObjectByTag(&sTag, 0, 0);
    }
    CGameObject* pStore = g_pClientExoApp->GetWorld()->GetObjectById(&nStoreId);
    if (pStore) {
        pStore->AddItemToStore(nItemParam, nQuantityParam);
        bResult = 1;
    }
    return bResult;
}
