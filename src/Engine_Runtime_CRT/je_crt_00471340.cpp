// Function: je_crt_00471340
// Address:  0x00471340 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:07:46.350Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471340
/*
 * Notes:
 * CPopupHelper::ShowNotificationPopup (0x00471340, 319 bytes) in Engine_Runtime_CRT.cpp.
 * 
 * Role & Subsystem:
 * Displays GUI notification panel 0x5c (92), resolves localized text from a TLK string reference using the active player's gender, horizontally centers the panel on screen, and sets its display duration to 5.0 seconds.
 * 
 * Parameters & Key Offsets:
 * - sTitle (CGuiExoString by value, 12 bytes, +0x38): unused in body, destroyed on exit (SEH state 1)
 * - sSubtitle (CGuiExoString by value, 12 bytes, +0x44): unused in body, destroyed on exit (SEH state 0)
 * - nStrRef (int, +0x50): TLK string reference ID assigned to local CGuiLocString
 * - g_pExoApp+0xa0: m_pWorld (CWorldManager*), GetPlayer() returns CPlayerObject* whose vtable+0xc4 is GetGender()
 * - g_pExoApp+0xb4: m_pGuiManager (CGuiManager*), m_nScreenWidth (int16) at +0x10
 * - CGuiPanel: m_rect (CGuiRect: x, y, w, h) at +0x04, m_fDisplayDuration (float) at +0x74, SetExtent at vtable+0x04
 * 
 * Algorithm & Codegen:
 * Shows and fetches panel 0x5c, constructs local CGuiLocString (SEH state 2), assigns nStrRef and empty fallback text, passes locStr.GetString(gender) by value to SetText(..., 1) via MSVC 7.1 copy elision (non-trivial copy constructor constructs sret directly into the callee stack slot), centers rect.x = (screenWidth - rect.w) / 2 using a local CGuiManager* pointer to match scratch register phase, calls SetExtent, stores 5.0f, and destroys locStr, sTitle, and sSubtitle.
 */

#include "je_common.h"

struct CGuiExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nExtra;

    CGuiExoString();
    CGuiExoString(const CGuiExoString& rhs);
    ~CGuiExoString();
    CGuiExoString& operator=(const char* pStr);
};

struct CGuiLocString {
    CGuiExoString m_sString;
    int m_nStrRef;
    int m_bFlag;

    CGuiLocString() : m_sString(), m_bFlag(1) {}
    ~CGuiLocString() {}

    CGuiExoString GetString(int nGender);
};

struct CGuiRect {
    int x;
    int y;
    int w;
    int h;
};

struct CGuiPanel {
    virtual void Destroy();
    virtual void SetExtent(const CGuiRect* pRect);

    CGuiRect m_rect;
    unsigned char m_pad14[0x60];
    float m_fDisplayDuration;

    void SetText(CGuiExoString sText, int bFlag);
};

struct CGuiManager {
    unsigned char m_pad00[0x10];
    short m_nScreenWidth;

    void ShowPanel(int nPanelId, int bParam);
    CGuiPanel* GetPanel(int nPanelId);
};

struct CPlayerObject {
    virtual void Dummy00();
    virtual void Dummy04();
    virtual void Dummy08();
    virtual void Dummy0c();
    virtual void Dummy10();
    virtual void Dummy14();
    virtual void Dummy18();
    virtual void Dummy1c();
    virtual void Dummy20();
    virtual void Dummy24();
    virtual void Dummy28();
    virtual void Dummy2c();
    virtual void Dummy30();
    virtual void Dummy34();
    virtual void Dummy38();
    virtual void Dummy3c();
    virtual void Dummy40();
    virtual void Dummy44();
    virtual void Dummy48();
    virtual void Dummy4c();
    virtual void Dummy50();
    virtual void Dummy54();
    virtual void Dummy58();
    virtual void Dummy5c();
    virtual void Dummy60();
    virtual void Dummy64();
    virtual void Dummy68();
    virtual void Dummy6c();
    virtual void Dummy70();
    virtual void Dummy74();
    virtual void Dummy78();
    virtual void Dummy7c();
    virtual void Dummy80();
    virtual void Dummy84();
    virtual void Dummy88();
    virtual void Dummy8c();
    virtual void Dummy90();
    virtual void Dummy94();
    virtual void Dummy98();
    virtual void Dummy9c();
    virtual void DummyA0();
    virtual void DummyA4();
    virtual void DummyA8();
    virtual void DummyAc();
    virtual void DummyB0();
    virtual void DummyB4();
    virtual void DummyB8();
    virtual void DummyBc();
    virtual void DummyC0();
    virtual int GetGender();
};

struct CWorldManager {
    CPlayerObject* GetPlayer();
};

struct CExoApp {
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
};

extern CExoApp* g_pExoApp;

class CPopupHelper {
public:
    void ShowNotificationPopup(CGuiExoString sTitle, CGuiExoString sSubtitle, int nStrRef);
};

void CPopupHelper::ShowNotificationPopup(CGuiExoString sTitle, CGuiExoString sSubtitle, int nStrRef) {
    g_pExoApp->m_pGuiManager->ShowPanel(0x5c, 0);
    CGuiPanel* pPanel = g_pExoApp->m_pGuiManager->GetPanel(0x5c);

    CGuiLocString locStr;
    locStr.m_nStrRef = nStrRef;
    locStr.m_sString = "";
    locStr.m_bFlag = 0;

    pPanel->SetText(locStr.GetString(g_pExoApp->m_pWorld->GetPlayer()->GetGender()), 1);

    CGuiRect rect = pPanel->m_rect;
    CGuiManager* pGui = g_pExoApp->m_pGuiManager;
    rect.x = (pGui->m_nScreenWidth - rect.w) / 2;
    pPanel->SetExtent(&rect);

    pPanel->m_fDisplayDuration = 5.0f;
}
