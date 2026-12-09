// Function: je_crt_0053c7d0
// Address:  0x0053c7d0 (157 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:19:00.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053c7d0
/*
 * Notes:
 * CGuiBorderPanel::EnsureBackBorder (0x0053c7d0, 157 bytes, __thiscall) manages the shared character-generation back-border overlay panel (ID 0x5F) within the Aurora GUI subsystem.
 * 
 * Object layout:
 * - CGuiBorderPanel: m_nWidth at +0x04, m_nHeight at +0x10, m_pHost (CGuiHost*) at +0x28.
 * - CGuiHost: vtable slot 0 (+0x00) GetGuiManager() returns CGuiManager*.
 * - CGuiPanel: vtable slot 1 (+0x04) SetRect(const SGuiRect*), plus methods SetOwner, SetTexture(CGuiResName), and GetOwner.
 * 
 * Algorithm & side effects:
 * 1. Queries m_pHost->GetGuiManager()->GetPanel(0x5F).
 * 2. If the panel does not yet exist (NULL), invokes CreatePanel(0x5F, 0) on the GUI manager, re-fetches panel 0x5F, binds this panel controller as its owner via SetOwner(this), and assigns the 12-byte CGuiResName texture resource "ui_cg_backbor" by value via SetTexture.
 * 3. Checks whether pPanel->GetOwner() == this; if owned by this instance, constructs a local SGuiRect {0, -16, m_nWidth, m_nHeight} (offset vertically by -16 pixels) and updates the panel geometry through virtual SetRect(&rect).
 * 
 * Edge cases & compiler codegen:
 * - Non-owners skip the SetRect call, preventing competing border panels from clobbering the shared overlay.
 * - CGuiResName has a user-defined copy constructor and trivial inline destructor, causing MSVC 7.1 to allocate a 0x14-byte stack frame (16-byte SGuiRect plus a 4-byte argument-slot pointer saved via mov [esp+0x14], esp) without emitting SEH registration, and to construct "ui_cg_backbor" directly in the outgoing argument slot.
 * - Splitting GetGuiManager() into a local before GetPanel(0x5F) emits the virtual call before pushing 0x5F, whereas chaining CreatePanel(0x5F, 0) pushes arguments prior to the virtual call.
 */

#include "je_common.h"

struct CGuiResName {
    uint32_t m_nData[3];
    CGuiResName(const char* szName);
    CGuiResName(const CGuiResName& rhs);
    ~CGuiResName() {}
};

struct SGuiRect {
    int x;
    int y;
    int w;
    int h;
};

struct CGuiBorderPanel;

struct CGuiPanel {
    virtual void V00();
    virtual void SetRect(const SGuiRect* pRect); // +0x04 (slot 1)

    void SetOwner(CGuiBorderPanel* pOwner);
    void SetTexture(CGuiResName sName);
    CGuiBorderPanel* GetOwner();
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelID);
    void CreatePanel(int nPanelID, int nFlags);
};

struct CGuiHost {
    virtual CGuiManager* GetGuiManager(); // +0x00 (slot 0)
};

struct CGuiBorderPanel {
    uint8_t m_pad00[0x04];
    int m_nWidth;           // +0x04
    uint8_t m_pad08[0x08];
    int m_nHeight;          // +0x10
    uint8_t m_pad14[0x14];
    CGuiHost* m_pHost;      // +0x28

    void EnsureBackBorder();
};

void CGuiBorderPanel::EnsureBackBorder() {
    CGuiManager* pGui = m_pHost->GetGuiManager();
    CGuiPanel* pPanel = pGui->GetPanel(0x5F);
    if (pPanel == 0) {
        m_pHost->GetGuiManager()->CreatePanel(0x5F, 0);
        pGui = m_pHost->GetGuiManager();
        pPanel = pGui->GetPanel(0x5F);
        pPanel->SetOwner(this);
        pPanel->SetTexture(CGuiResName("ui_cg_backbor"));
    }

    if (pPanel->GetOwner() == this) {
        SGuiRect rect;
        rect.x = 0;
        rect.y = -16;
        rect.w = m_nWidth;
        rect.h = m_nHeight;
        pPanel->SetRect(&rect);
    }
}
