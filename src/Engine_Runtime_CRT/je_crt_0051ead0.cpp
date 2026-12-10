// Function: je_crt_0051ead0
// Address:  0x0051ead0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:04:00.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ead0
/*
 * Notes:
 * CGuiContainer::UpdateBounds updates a GUI container's bounding rectangle, propagates layout geometry to its primary and secondary sub-panels, and updates its layout status flags.
 * 
 * Parameters: const SGuiRect* pRect (new 16-byte bounding rectangle), int nMode (layout mode passed to the secondary panel), int nFlags (flags passed to the primary panel).
 * 
 * Key fields on CGuiContainer: m_rectBounds (+0x04, 16-byte SGuiRect), m_nLayoutFlags (+0x38, bitfield/flag word), m_panelPrimary (+0x98), and m_panelSecondary (+0x15C).
 * 
 * Algorithm: Copies *pRect into m_rectBounds as four 32-bit words, invokes m_panelPrimary.SetLayoutRect(&m_rectBounds, nFlags), queries the computed inner rectangle into a 16-byte stack local rectInner via m_panelPrimary.GetInnerRect(&rectInner), forwards &rectInner and nMode to m_panelSecondary.ApplyInnerRect(&rectInner, nMode), and clears bits 3..5 while setting bit 2 on m_nLayoutFlags ((m_nLayoutFlags & ~0x38) | 0x04).
 * 
 * Compiler codegen details: MSVC 7.1 allocates a 0x10-byte stack frame for rectInner, lowers the 16-byte struct copy to four DWORD mov pairs, and narrows the flag update to byte operations and al, 0xc7; or al, 0x4.
 */

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

class CGuiSubPanel {
public:
    void SetLayoutRect(SGuiRect* pRect, int nFlags);
    void GetInnerRect(SGuiRect* pOutRect);
    void ApplyInnerRect(SGuiRect* pRect, int nMode);
};

class CGuiContainer {
public:
    int m_nPad0;
    SGuiRect m_rectBounds;
    int m_nPad14[9];
    unsigned int m_nLayoutFlags;
    int m_nPad3C[23];
    CGuiSubPanel m_panelPrimary;
    int m_nPad9C[48];
    CGuiSubPanel m_panelSecondary;

    void UpdateBounds(const SGuiRect* pRect, int nMode, int nFlags);
};

void CGuiContainer::UpdateBounds(const SGuiRect* pRect, int nMode, int nFlags) {
    m_rectBounds = *pRect;
    m_panelPrimary.SetLayoutRect(&m_rectBounds, nFlags);
    SGuiRect rectInner;
    m_panelPrimary.GetInnerRect(&rectInner);
    m_panelSecondary.ApplyInnerRect(&rectInner, nMode);
    m_nLayoutFlags = (m_nLayoutFlags & ~0x38u) | 0x04u;
}
