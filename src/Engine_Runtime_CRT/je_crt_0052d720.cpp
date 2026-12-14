// Function: je_crt_0052d720
// Address:  0x0052d720 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:49:32.633Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d720
/*
 * Notes:
 * Role & Subsystem: GUI screen panel update method in Engine_Runtime_CRT.cpp (VA 0x0052D720, 47 bytes), immediately preceding sibling GUI event callbacks (0x0052D750, 0x0052D780). Chains to the base GUI panel update and performs a deferred refresh of an embedded sub-panel when flagged.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, callee cleans 4 bytes via ret 4) taking a single 32-bit argument nDeltaMs at [esp+0x4]. CGuiScreenPanel inherits from CGuiPanelBase (whose Update method is at 0x0051B920), embeds a CGuiSubPanel member m_subPanel at offset +0xEAC (with Refresh at 0x00521C00), and stores an int32 dirty/pending flag m_bNeedsRefresh at offset +0x2A50.
 * 
 * Algorithm, Side Effects & Edge Cases: Preserves ESI for `this` and forwards nDeltaMs to CGuiPanelBase::Update (0x0051B920). Upon return, inspects m_bNeedsRefresh (+0x2A50); if non-zero, clears m_bNeedsRefresh to 0 before invoking m_subPanel.Refresh() (0x00521C00) so re-entrant refresh requests during Refresh() are preserved rather than clobbered. When the flag is 0, skips the sub-panel refresh cleanly.
 * 
 * Compiler Codegen: MSVC 7.1 /O2 loads the stack arg before `push esi`, calls the base update, tests `[esi+0x2A50]` directly against 0, and interleaves `lea ecx, [esi+0xEAC]` before zeroing `[esi+0x2A50]` and calling `Refresh()` prior to `pop esi; ret 4`.
 */

#include "je_common.h"

class CGuiSubPanel {
public:
    uint32_t m_nReserved;
    void Refresh();
};

class CGuiPanelBase {
public:
    void Update(int32_t nDeltaMs);
};

class CGuiScreenPanel : public CGuiPanelBase {
public:
    uint8_t m_pad00[0xEAC];
    CGuiSubPanel m_subPanel;
    uint8_t m_padEB0[0x2A50 - 0xEAC - sizeof(CGuiSubPanel)];
    int32_t m_bNeedsRefresh;

    void UpdateScreen(int32_t nDeltaMs);
};

void CGuiScreenPanel::UpdateScreen(int32_t nDeltaMs) {
    CGuiPanelBase::Update(nDeltaMs);
    if (m_bNeedsRefresh != 0) {
        m_bNeedsRefresh = 0;
        m_subPanel.Refresh();
    }
}
