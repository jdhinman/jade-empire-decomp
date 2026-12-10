// Function: je_crt_0051ec60
// Address:  0x0051ec60 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:55.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ec60
/*
 * Notes:
 * CGuiFramedControl::SetExtent (Engine_Runtime_CRT.cpp, 0x0051ec60, 96 bytes) updates the outer bounding rectangle of a framed GUI control and propagates the computed interior extent to its child content widget.
 * 
 * Parameters (thiscall, ret 0x4):
 * - pExtent (const SGuiExtent*): Pointer to the 16-byte outer rectangle (left, top, width, height).
 * 
 * Key struct layout (CGuiFramedControl):
 * - m_rcExtent (+0x04, 16 bytes): Stored outer SGuiExtent of the control.
 * - m_cFrame (+0x98): Embedded CGuiBorderFrame exposing virtual SetExtent (+0x04) and non-virtual SGuiExtent GetInnerExtent() (0x526d20).
 * - m_cContent (+0x15C): Embedded CGuiContentBox exposing virtual SetExtent (+0x04).
 * 
 * Algorithm and side effects:
 * 1. Copies *pExtent into m_rcExtent via four 32-bit moves.
 * 2. Calls m_cFrame.SetExtent(&m_rcExtent) through m_cFrame's vtable (+0x04).
 * 3. Calls m_cFrame.GetInnerExtent(), receiving the 16-byte interior SGuiExtent directly in the 0x10-byte stack return slot.
 * 4. Passes the interior extent to m_cContent.SetExtent(&rcInner) through m_cContent's vtable (+0x04).
 * 
 * Compiler codegen notes:
 * Returning SGuiExtent by value from GetInnerExtent() lets MSVC 7.1 apply NRVO directly into rcInner at [esp+0x8], producing a compact 0x10-byte stack frame with esi/edi callee-saved registers.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiBorderFrame {
public:
    virtual void Unused00();
    virtual void SetExtent(const SGuiExtent* pExtent); // +0x04

    uint32_t m_pad04[(0xC4 - 0x04) / 4];

    SGuiExtent GetInnerExtent();
};

class CGuiContentBox {
public:
    virtual void Unused00();
    virtual void SetExtent(const SGuiExtent* pExtent); // +0x04
};

class CGuiFramedControl {
public:
    uint32_t m_pad00;
    SGuiExtent m_rcExtent;    // +0x04 .. +0x14
    uint32_t m_pad14[(0x98 - 0x14) / 4];
    CGuiBorderFrame m_cFrame; // +0x98 .. +0x15C
    CGuiContentBox m_cContent;// +0x15C

    void SetExtent(const SGuiExtent* pExtent);
};

void CGuiFramedControl::SetExtent(const SGuiExtent* pExtent)
{
    m_rcExtent = *pExtent;
    m_cFrame.SetExtent(&m_rcExtent);
    SGuiExtent rcInner = m_cFrame.GetInnerExtent();
    m_cContent.SetExtent(&rcInner);
}
