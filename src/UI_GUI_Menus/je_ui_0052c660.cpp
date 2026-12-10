// Function: je_ui_0052c660
// Address:  0x0052c660 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:54:21.739Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c660
/*
 * Notes:
 * CGuiTabbedPanel::OnTabButtonSelected (0x0052C660) handles tab-button selection events on a multi-tabbed UI screen, identifying which tab button was clicked, switching the active sub-panel, playing UI navigation audio, updating the header label, and refreshing tab contents.
 * 
 * Parameters (thiscall):
 * - this (ECX): CGuiTabbedPanel* menu/screen instance.
 * - pControl ([esp+4]): CGuiTabButton* UI control pointer that triggered the callback.
 * - nEventType ([esp+8]): int32_t event identifier (unused directly in this handler).
 * 
 * Key Structure Offsets & Globals:
 * - CGuiTabbedPanel vtable + 0x08: virtual void SelectSubPanel(uint32_t nPanelId, int32_t nFlags).
 * - CGuiTabbedPanel + 0xD4: int32_t m_nSelectedTab (active tab index).
 * - CGuiTabbedPanel + 0xD8: int32_t m_nSubSelection (reset to 0 on tab switch).
 * - CGuiTabbedPanel + 0xE0: int32_t m_bSuppressCallbacks guard flag.
 * - CGuiTabbedPanel + 0x6A0: CGuiLabel m_lblTitle (header label updated via SetStrRef).
 * - CGuiTabbedPanel + 0xB8C: CGuiTabButton m_aTabButtons[9] (stride 0x2C4 = 708 bytes).
 * - g_nNumTabConfigs (0x0075B650): static int32_t number of tabs (9).
 * - g_aTabConfigs (0x0075B658): array of 0x30-byte STabConfig records (`m_nTitleStrRef` at +0x00, `m_nPanelId` at +0x28).
 * - g_nDefaultTab (0x0076CBD8): fallback tab index restored if pControl matches no tab button.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_bSuppressCallbacks is non-zero, pControl is null, or pControl already equals &m_aTabButtons[m_nSelectedTab].
 * 2. Resets m_nSelectedTab = -1 and scans m_aTabButtons[0..g_nNumTabConfigs-1] for pControl, storing the matching index.
 * 3. If no tab matched (`m_nSelectedTab < 0`), restores `m_nSelectedTab = g_nDefaultTab` and returns.
 * 4. Invokes `SelectSubPanel(g_aTabConfigs[m_nSelectedTab].m_nPanelId, 0)`.
 * 5. Caches `int32_t nTab = m_nSelectedTab`; if in `[0, g_nNumTabConfigs)`, plays GUI sound 4 via `g_pAppManager->m_pGuiAudio->PlayGuiSound(4)` and sets `m_lblTitle.SetStrRef(g_aTabConfigs[nTab].m_nTitleStrRef)`.
 * 6. Clears `m_nSubSelection = 0` and calls `RefreshTabContents()`.
 * 
 * Compiler Codegen Notes:
 * Declaring `g_nNumTabConfigs` `static` lets MSVC 7.1 prove `m_nSelectedTab = -1` cannot alias `g_nNumTabConfigs`, scheduling the global load before the `-1` store. Caching `m_nSelectedTab` in `int32_t nTab` keeps the tab index in `edi` across `PlayGuiSound(4)`.
 */

#include "je_common.h"

struct STabConfig {
    uint32_t m_nTitleStrRef;
    uint8_t m_pad04[0x24];
    uint32_t m_nPanelId;
    uint32_t m_pad2C;
};

static int32_t g_nNumTabConfigs = 9;
extern STabConfig g_aTabConfigs[];
extern int32_t g_nDefaultTab;

class CGuiAudio {
public:
    void PlayGuiSound(int32_t nSoundId);
};

class CAppManager {
public:
    uint8_t m_pad00[0xB4];
    CGuiAudio* m_pGuiAudio;
};

extern CAppManager* g_pAppManager;

class CGuiLabel {
public:
    uint8_t m_pad00[0x4EC];

    void SetStrRef(uint32_t nStrRef);
};

class CGuiTabButton {
public:
    uint8_t m_pad00[0x2C4];
};

class CGuiTabbedPanel {
public:
    virtual void V00();
    virtual void V01();
    virtual void SelectSubPanel(uint32_t nPanelId, int32_t nFlags);

    uint8_t m_pad04[0xD0];
    int32_t m_nSelectedTab;
    int32_t m_nSubSelection;
    uint32_t m_nFieldDC;
    int32_t m_bSuppressCallbacks;
    uint8_t m_padE4[0x5BC];
    CGuiLabel m_lblTitle;
    CGuiTabButton m_aTabButtons[9];

    void RefreshTabContents();
    void OnTabButtonSelected(CGuiTabButton* pControl, int32_t nEventType);
};

void CGuiTabbedPanel::OnTabButtonSelected(CGuiTabButton* pControl, int32_t nEventType) {
    if (m_bSuppressCallbacks != 0) {
        return;
    }
    if (!pControl) {
        return;
    }
    if (pControl == &m_aTabButtons[m_nSelectedTab]) {
        return;
    }

    m_nSelectedTab = -1;
    for (int32_t i = 0; i < g_nNumTabConfigs; ++i) {
        if (pControl == &m_aTabButtons[i]) {
            m_nSelectedTab = i;
            break;
        }
    }

    if (m_nSelectedTab < 0) {
        m_nSelectedTab = g_nDefaultTab;
        return;
    }

    SelectSubPanel(g_aTabConfigs[m_nSelectedTab].m_nPanelId, 0);

    int32_t nTab = m_nSelectedTab;
    if (nTab >= 0 && nTab < g_nNumTabConfigs) {
        g_pAppManager->m_pGuiAudio->PlayGuiSound(4);
        m_lblTitle.SetStrRef(g_aTabConfigs[nTab].m_nTitleStrRef);
    }

    m_nSubSelection = 0;
    RefreshTabContents();
}
