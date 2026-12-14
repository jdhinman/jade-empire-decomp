// Function: je_crt_0055d920
// Address:  0x0055d920 (18 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:00.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055d920
/*
 * Notes:
 * CGuiPanelHost::IsPanelReady queries whether the host's attached sub-panel is ready, defaulting to ready (1) if no sub-panel is currently bound. Using the __thiscall convention with zero stack parameters (ret), the method loads CGuiSubPanel* m_pSubPanel from offset +0x50 directly into ecx and tests whether it is non-null.
 * 
 * If m_pSubPanel is non-null, it tail-calls CGuiSubPanel::IsReady() directly with ecx already holding m_pSubPanel. If m_pSubPanel is null, it returns 1 in eax. No state on CGuiPanelHost is modified by this query.
 * 
 * Under MSVC 7.1 /O2, expressing the guard as if (m_pSubPanel) return m_pSubPanel->IsReady(); return 1; enables sibling tail-call optimization (jmp CGuiSubPanel::IsReady), emitting the exact 6-instruction sequence matching all 18 bytes.
 */

class CGuiSubPanel {
public:
    int IsReady();
};

class CGuiPanelHost {
public:
    unsigned char m_pad00[0x50];
    CGuiSubPanel* m_pSubPanel;

    int IsPanelReady();
};

int CGuiPanelHost::IsPanelReady() {
    if (m_pSubPanel) {
        return m_pSubPanel->IsReady();
    }
    return 1;
}
