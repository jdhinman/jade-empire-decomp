// Function: je_crt_00550870
// Address:  0x00550870 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:48:20.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00550870
/*
 * Notes:
 * CGuiPanel::InitializeListWidget is a __thiscall UI setup helper in Engine_Runtime_CRT.cpp (70 bytes, VA 0x00550870, taking no stack arguments). Called from panel initialization (0x005508e0), it binds an event callback on the panel's child list widget and assigns three default configuration values.
 * 
 * Struct layout and callees:
 * - m_pListWidget (+0xd8 on CGuiPanel): pointer to a CGuiListWidget instance.
 * - `CGuiListWidget::SetEventCallback(CGuiPanel*, GuiPanelCallback)` (0x00520540, __thiscall, 2 stack args): invoked with `(this, &CGuiPanel::OnListSelectionChanged)` (callback VA 0x00550840).
 * - Widget fields initialized after callback registration:
 *   - `+0x200`: float `m_fScrollSpeed = 0.7f` (IEEE-754 `0x3f333333`).
 *   - `+0x208`: float `m_fFadeScale = 1.0f` (IEEE-754 `0x3f800000`).
 *   - `+0x210`: int32_t `m_nSelectedIndex = -1` (`0xffffffff`).
 * 
 * MSVC 7.1 (/O2) codegen: Because MSVC 7.1 does not apply type-based alias analysis between unrelated pointer writes and `this->m_pListWidget`, it reloads `[esi+0xd8]` into EAX, ECX, and EDX sequentially before each immediate store, and emits direct 32-bit integer `mov DWORD PTR` immediates for the float literals `0.7f` and `1.0f`.
 */

#include "je_common.h"

class CGuiPanel;

typedef void (CGuiPanel::*GuiPanelCallback)();

class CGuiListWidget {
public:
    uint8_t m_pad00[0x200];
    float m_fScrollSpeed;
    uint32_t m_nReserved204;
    float m_fFadeScale;
    uint32_t m_nReserved20c;
    int32_t m_nSelectedIndex;

    void SetEventCallback(CGuiPanel* pTarget, GuiPanelCallback pCallback);
};

class CGuiPanel {
public:
    uint8_t m_pad00[0xd8];
    CGuiListWidget* m_pListWidget;

    void OnListSelectionChanged();
    void InitializeListWidget();
};

void CGuiPanel::InitializeListWidget() {
    m_pListWidget->SetEventCallback(this, &CGuiPanel::OnListSelectionChanged);
    m_pListWidget->m_fScrollSpeed = 0.7f;
    m_pListWidget->m_fFadeScale = 1.0f;
    m_pListWidget->m_nSelectedIndex = -1;
}
