// Function: je_crt_00471830
// Address:  0x00471830 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:07:35.970Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471830
/*
 * Notes:
 * Posts a localized floating-text notification above the active player character for the given TLK string reference.
 * 
 * Signature: __thiscall void CGameNotificationHelper::ShowFloatingText(int32_t nStrRef) (ret 0x4; `this` unused).
 * 
 * Stack Frame & Types (0x7c bytes):
 * - [esp+0x24]..[esp+0x7b]: CFloatingTextMessage msg (0x58 bytes, constructed via 0x00518800, destroyed via 0x004715a0, SEH state 0). Key fields: float m_fParam04 (+0x04 = 2.0f), float m_fParam08 (+0x08 = 1.8f), float m_fParam0C (+0x0c = 2.5f), CPlayerObject* m_pTarget (+0x18), CExoString m_sText (+0x30).
 * - [esp+0x10]..[esp+0x23]: CExoLocString locStr (0x14 bytes, SEH state 1).
 * - [esp+0x04]..[esp+0x0f]: temporary CExoString returned by CExoLocString::GetString (SEH state 2 -> 1).
 * - [esp+0x00]..[esp+0x03]: temporary CFloatingTextDispatcher (vftable 0x006e2878, SEH state 3 -> 0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes msg and locStr, sets locStr's StrRef to nStrRef with empty override text.
 * 2. Queries g_pClientApp->m_pPlayerManager (+0xa0)->GetActivePlayer() (0x00424700)->GetGender() (vtable+0xc4, returns uint8_t), resolves the gender-specific string via CExoLocString::GetString (0x00654960), and assigns it to msg.m_sText (0x00653700).
 * 3. Sets msg.m_pTarget to the active player and configures timing/motion floats (2.0f, 1.8f, 2.5f).
 * 4. Constructs a temporary CFloatingTextDispatcher and calls Post(&msg) (0x005198f0), then unwinds dispatcher, locStr, and msg.
 * 
 * Codegen: Matching Aurora's uint8_t GetGender()/GetString(uint8_t) signature schedules lea ecx,[esp+0x10] before pushing the gender argument.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoStringObj();
    CExoStringObj(const CExoStringObj& other);
    ~CExoStringObj();
    CExoStringObj& operator=(const char* szText);
    CExoStringObj& operator=(const CExoStringObj& other);
};

class CExoLocStringObj {
public:
    CExoStringObj m_sText;
    int32_t m_nStrRef;
    int32_t m_bCustom;

    CExoLocStringObj()
        : m_sText()
    {
        m_bCustom = 1;
    }

    ~CExoLocStringObj() {}

    void SetStrRef(int32_t nStrRef) {
        m_nStrRef = nStrRef;
        m_sText = "";
        m_bCustom = 0;
    }

    CExoStringObj GetString(uint8_t nGender);
};

class CPlayerObject {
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
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual uint8_t GetGender();
};

class CPlayerManager {
public:
    CPlayerObject* GetActivePlayer();
};

class CClientApp {
public:
    unsigned char m_pad00[0xa0];
    CPlayerManager* m_pPlayerManager;
};

extern CClientApp* g_pClientApp;

class CFloatingTextMessage {
public:
    uint32_t m_nField00;
    float m_fParam04;
    float m_fParam08;
    float m_fParam0C;
    uint32_t m_nField10;
    uint32_t m_nField14;
    CPlayerObject* m_pTarget;
    uint32_t m_nField1C[5];
    CExoStringObj m_sText;
    uint32_t m_nField3C[7];

    CFloatingTextMessage();
    ~CFloatingTextMessage();
};

class CFloatingTextDispatcher {
public:
    CFloatingTextDispatcher() {}
    virtual ~CFloatingTextDispatcher() {}

    void Post(CFloatingTextMessage* pMsg);
};

class CGameNotificationHelper {
public:
    void ShowFloatingText(int32_t nStrRef);
};

void CGameNotificationHelper::ShowFloatingText(int32_t nStrRef) {
    CFloatingTextMessage msg;
    CExoLocStringObj locStr;
    locStr.SetStrRef(nStrRef);

    msg.m_sText = locStr.GetString(g_pClientApp->m_pPlayerManager->GetActivePlayer()->GetGender());
    msg.m_pTarget = g_pClientApp->m_pPlayerManager->GetActivePlayer();
    msg.m_fParam04 = 2.0f;
    msg.m_fParam08 = 1.8f;
    msg.m_fParam0C = 2.5f;

    CFloatingTextDispatcher().Post(&msg);
}
