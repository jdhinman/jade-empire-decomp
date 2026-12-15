// Function: je_crt_0055ef80
// Address:  0x0055ef80 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:52:27.596Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055ef80
/*
 * Notes:
 * GUI widget registration method `CWidget::RegisterWithPanel()` in the UI/runtime layer (`Engine_Runtime_CRT.cpp`), ensuring panel `0x5f` exists and is flagged active before registering `this` with it.
 * 
 * ABI and layout: `__thiscall` method taking `this` in `ecx` with no stack parameters (`ret`). Reads `m_pContext` at `[this+0x28]` and invokes its vtable slot 0 (`GetGuiManager()`) to obtain `CGuiManager*`. `CGuiManager` stores its panel pointer table `m_apPanels` at `+0x8c`, so panel `0x5f` resides at `[m_apPanels + 0x17c]` (`0x5f * 4`). `CGuiPanel` stores its active flag `m_bActive` at `+0x1010` and its widget list at `+0x1004`.
 * 
 * Algorithm and side effects: Queries `pPanel = m_pContext->GetGuiManager()->m_apPanels[0x5f]`. If `pPanel == NULL`, calls `CGuiManager::CreatePanel(0x5f, 0)`, re-fetches `pPanel` from slot `0x5f`, and sets `pPanel->m_bActive = 1`. On both paths, calls `pPanel->AddWidget(this)` (`__thiscall`, `ret 0x4`), which inserts `this` if absent and notifies the widget.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, keeping `pPanel` in `ecx` across both branches satisfies `AddWidget`'s `__thiscall` `this`-register directly at the merge point without an extra register copy.
 */

#include "je_common.h"

class CWidget;

class CGuiPanel {
public:
    uint8_t m_pad0[0x1010];
    int m_bActive;

    void AddWidget(CWidget* pWidget);
};

class CGuiManager {
public:
    uint8_t m_pad0[0x8c];
    CGuiPanel** m_apPanels;

    void CreatePanel(int nPanelId, int nParam);
};

class CGuiContext {
public:
    virtual CGuiManager* GetGuiManager();
};

class CWidget {
public:
    uint8_t m_pad0[0x28];
    CGuiContext* m_pContext;

    void RegisterWithPanel();
};

void CWidget::RegisterWithPanel() {
    CGuiPanel* pPanel = m_pContext->GetGuiManager()->m_apPanels[0x5f];
    if (pPanel == 0) {
        m_pContext->GetGuiManager()->CreatePanel(0x5f, 0);
        pPanel = m_pContext->GetGuiManager()->m_apPanels[0x5f];
        pPanel->m_bActive = 1;
    }
    pPanel->AddWidget(this);
}
