// Function: je_crt_00471200
// Address:  0x00471200 (314 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:03:46.519Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471200
/*
 * Notes:
 * Displays the timed on-screen notification banner (GUI panel 0x5c) with localized text for the given TLK string reference.
 * 
 * Signature: __thiscall void CGameNotificationHelper::ShowNotification(CExoStringObj sUnused, int32_t nStrRef) (ret 0x10; 12-byte CExoString passed by value and destroyed on exit + 4-byte nStrRef; `this` unused).
 * 
 * Key Offsets & Globals:
 * - g_pClientApp (0x0076c924): CPlayerManager* m_pPlayerManager at +0xa0, CGuiManager* m_pGuiManager at +0xb4.
 * - CGuiManager: int16_t m_nScreenWidth at +0x10.
 * - CGuiNotificationPanel: CGuiRect m_rect at +0x04 (x, y, width, height), float m_fDisplayTimer at +0x74, virtual SetRect(const CGuiRect*) at vtable+0x04.
 * - g_bCustomPanelPosition (0x0076cbe8): suppresses horizontal centering when non-zero.
 * 
 * Behavior:
 * 1. Opens GUI panel 0x5c via OpenPanel(0x5c, 0) (0x005653b0) and retrieves its pointer via GetPanel(0x5c) (0x0055d9f0).
 * 2. Builds a local CExoLocString (20 bytes), assigns nStrRef with empty override text, resolves the gender-appropriate string via active player's vtable+0xc4 and CExoLocString::GetString (0x00654960), and passes it by value to pPanel->SetText(..., 1) (0x0058b120).
 * 3. Copies pPanel->m_rect, centers rect.x = (m_nScreenWidth - rect.width) / 2 when g_bCustomPanelPosition == 0, applies pPanel->SetRect(&rect), and sets m_fDisplayTimer = 5.0f.
 * 
 * Codegen: Non-trivial CExoString copy ctor enables copy elision directly into SetText's 0x0c-byte stack arg slot; inline GetGuiManager() matches the exact eax/edx scratch-register phase.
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

    CExoStringObj GetString(int32_t nGender);
};

struct CGuiRect {
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
};

class CGuiNotificationPanel {
public:
    CGuiRect m_rect;
    unsigned char m_pad14[0x60];
    float m_fDisplayTimer;

    virtual ~CGuiNotificationPanel();
    virtual void SetRect(const CGuiRect* pRect);

    void SetText(CExoStringObj sText, int32_t bResize);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x10];
    int16_t m_nScreenWidth;

    void OpenPanel(int32_t nPanelId, int32_t bModal);
    CGuiNotificationPanel* GetPanel(int32_t nPanelId);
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
    virtual int32_t GetGender();
};

class CPlayerManager {
public:
    CPlayerObject* GetActivePlayer();
};

class CClientApp {
public:
    unsigned char m_pad00[0xa0];
    CPlayerManager* m_pPlayerManager;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CClientApp* g_pClientApp;
extern int32_t g_bCustomPanelPosition;

class CGameNotificationHelper {
public:
    void ShowNotification(CExoStringObj sUnused, int32_t nStrRef);
};

void CGameNotificationHelper::ShowNotification(CExoStringObj sUnused, int32_t nStrRef) {
    g_pClientApp->m_pGuiManager->OpenPanel(0x5c, 0);
    CGuiNotificationPanel* pPanel = g_pClientApp->m_pGuiManager->GetPanel(0x5c);

    CExoLocStringObj locStr;
    locStr.SetStrRef(nStrRef);

    pPanel->SetText(locStr.GetString(g_pClientApp->m_pPlayerManager->GetActivePlayer()->GetGender()), 1);

    CGuiRect rect = pPanel->m_rect;
    if (g_bCustomPanelPosition == 0) {
        rect.x = (g_pClientApp->GetGuiManager()->m_nScreenWidth - rect.width) / 2;
    }
    pPanel->SetRect(&rect);
    pPanel->m_fDisplayTimer = 5.0f;
}
