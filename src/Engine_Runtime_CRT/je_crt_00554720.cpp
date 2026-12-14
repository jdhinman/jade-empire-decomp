// Function: je_crt_00554720
// Address:  0x00554720 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:09.761Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554720
/*
 * Notes:
 * Subsystem & Role:
 * UI scroll-view helper CPanelScrollView::ScrollByDelta. Computes the new scroll index by adding nDelta to the current index at offset +0x360 and passes it (with notify flag 0) to the embedded CUIListBox at offset +0x2C4 via SetScrollIndex (0x0051F920).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelScrollView* containing:
 *   - +0x2C4: CUIListBox m_listBox.
 *   - +0x360: int m_nScrollIndex.
 * - nDelta ([esp+0x04]): int signed scroll offset delta.
 * 
 * Algorithm & Side Effects:
 * 1. Computes EAX = m_nScrollIndex + nDelta.
 * 2. Pushes 0 and EAX, offsets ECX by +0x2C4, calls SetScrollIndex(m_nScrollIndex + nDelta, 0), and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 zero-frame __thiscall forwarding method with zero stack delta.
 */

class CUIListBox {
public:
    void SetScrollIndex(int nIndex, int bNotify);
};

class CPanelScrollView {
public:
    unsigned char m_pad00[0x2c4];
    CUIListBox m_listBox;
    unsigned char m_pad2c5[0x9b];
    int m_nScrollIndex;

    void ScrollByDelta(int nDelta);
};

void CPanelScrollView::ScrollByDelta(int nDelta) {
    m_listBox.SetScrollIndex(m_nScrollIndex + nDelta, 0);
}
