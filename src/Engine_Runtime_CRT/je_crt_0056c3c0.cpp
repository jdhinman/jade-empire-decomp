// Function: je_crt_0056c3c0
// Address:  0x0056c3c0 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:55:08.211Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056c3c0
/*
 * Notes:
 * Subsystem & Role: Aurora GUI screen destructor for CGuiJournalScreen (derived from CGuiScreenBase), releasing its dynamic buffer, fading HUD panel 0x6A back in, and tearing down nine embedded GUI controls.
 * 
 * Parameters & Layout: __thiscall destructor with no stack arguments. Base class CGuiScreenBase (size 0xD4) stores CGuiManager* at +0x28. Nine derived GUI controls are packed contiguously from +0xD4 to +0x1E00 with zero padding: CGuiButton m_btnPrimary (+0xD4, 0x2C4 B), CGuiButton m_btnSecondary (+0x398, 0x2C4 B), CGuiLabel m_lblHeader (+0x65C, 0x1F0 B), CGuiListBox m_listCategories (+0x84C, 0x54C B), CGuiLabel m_lblSubHeader (+0xD98, 0x1F0 B), CGuiListBox m_listEntries (+0xF88, 0x54C B), CGuiListBox m_listDetails (+0x14D4, 0x54C B), CGuiLabel m_lblFooterA (+0x1A20, 0x1F0 B), and CGuiLabel m_lblFooterB (+0x1C10, 0x1F0 B), followed by uint8_t* m_pBuffer at +0x1E00.
 * 
 * Algorithm & Side Effects:
 * Frees m_pBuffer via delete[] and zeroes it. Queries m_pGuiManager->GetContext()->GetPanel(0x6A); if non-null, re-fetches panel 0x6A and calls m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1) at panel +0x80. Unwinds all nine GUI controls in reverse order (EH states 8..0) and calls ~CGuiScreenBase() (EH state -1).
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) enters at EH state 9; splitting the context/panel locals prevents `push 0x6a` hoisting before the virtual GetContext() call and emits `lea ecx, [eax+0x80]`.
 */

#include "je_common.h"

class CGuiFadeController {
public:
    void StartFade(float fStartAlpha, float fEndAlpha, float fStep, float fMid, float fDuration, int32_t nMode);
};

class CGuiPanel {
public:
    uint8_t m_pad00[0x80];
    CGuiFadeController m_fadeController;
};

class CGuiContext {
public:
    CGuiPanel* GetPanel(int32_t nPanelId);
};

class CGuiManager {
public:
    virtual CGuiContext* GetContext() = 0;
};

class CGuiLabel {
public:
    CGuiLabel();
    ~CGuiLabel();

    uint8_t m_pad[0x1f0];
};

class CGuiListBox {
public:
    CGuiListBox();
    ~CGuiListBox();

    uint8_t m_pad[0x54c];
};

class CGuiButton {
public:
    CGuiButton();
    ~CGuiButton();

    uint8_t m_pad[0x2c4];
};

class CGuiScreenBase {
public:
    virtual ~CGuiScreenBase();

    uint8_t m_pad04[0x24];
    CGuiManager* m_pGuiManager;
    uint8_t m_pad2c[0xa8];
};

class CGuiJournalScreen : public CGuiScreenBase {
public:
    virtual ~CGuiJournalScreen();

    CGuiButton m_btnPrimary;
    CGuiButton m_btnSecondary;
    CGuiLabel m_lblHeader;
    CGuiListBox m_listCategories;
    CGuiLabel m_lblSubHeader;
    CGuiListBox m_listEntries;
    CGuiListBox m_listDetails;
    CGuiLabel m_lblFooterA;
    CGuiLabel m_lblFooterB;
    uint8_t* m_pBuffer;
};

CGuiJournalScreen::~CGuiJournalScreen() {
    delete[] m_pBuffer;
    m_pBuffer = 0;
    CGuiContext* pCtx = m_pGuiManager->GetContext();
    if (pCtx->GetPanel(0x6a)) {
        CGuiContext* pCtx2 = m_pGuiManager->GetContext();
        CGuiPanel* pPanel = pCtx2->GetPanel(0x6a);
        pPanel->m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, 1);
    }
}
