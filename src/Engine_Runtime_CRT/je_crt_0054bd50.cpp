// Function: je_crt_0054bd50
// Address:  0x0054bd50 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:47.636Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054bd50
/*
 * Notes:
 * CGuiScreen::ApplyExtentAndRefresh reapplies a GUI screen's own stored bounding extent and immediately refreshes its child layout. Using the __thiscall convention with one unused 32-bit stack parameter nUnused (cleaned via ret 0x4), it saves this in esi, computes &m_Extent at offset +0x04, invokes SetBaseExtent(m_Extent), restores this into ecx, and invokes RefreshLayout().
 * 
 * This helper is typically bound to resolution-change or panel-resize callbacks where the screen's cached extent must be pushed through the base control geometry update before recalculating layout.
 * 
 * Under MSVC 7.1 /O2, saving this in esi across the two __thiscall calls emits the exact 9-instruction sequence matching all 23 bytes.
 */

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiScreen {
public:
    unsigned char m_pad00[0x4];
    CGuiExtent m_Extent;

    void SetBaseExtent(const CGuiExtent& rExtent);
    void RefreshLayout();

    void ApplyExtentAndRefresh(int nUnused);
};

void CGuiScreen::ApplyExtentAndRefresh(int nUnused) {
    SetBaseExtent(m_Extent);
    RefreshLayout();
}
