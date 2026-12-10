// Function: je_crt_0055ce30
// Address:  0x0055ce30 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:53.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055ce30
/*
 * Notes:
 * CGuiSubScreen::AlignFollowerToAnchor (Engine_Runtime_CRT.cpp, 0x0055ce30, 97 bytes) repositions a follower GUI widget horizontally adjacent to an anchor widget while preserving the follower's existing width and height.
 * 
 * Key struct layout (CGuiSubScreen):
 * - m_cAnchorWidget (+0x21C4): Embedded CGuiWidget whose 16-byte SGuiExtent (m_nLeft, m_nTop, m_nWidth, m_nHeight) begins at +0x21C8.
 * - m_cFollowerWidget (+0x23F0): Embedded CGuiWidget with virtual SetExtent(const SGuiExtent*) at vtable slot 1 (+0x04) and SGuiExtent at +0x23F4.
 * 
 * Algorithm and side effects:
 * 1. Copies m_cFollowerWidget.m_rcExtent into a local SGuiExtent on the stack (preserving m_nWidth and m_nHeight).
 * 2. Copies m_cAnchorWidget.m_rcExtent into a second local SGuiExtent.
 * 3. Updates rcFollower.m_nLeft = rcAnchor.m_nLeft + 10 and rcFollower.m_nTop = rcAnchor.m_nTop.
 * 4. Calls virtual m_cFollowerWidget.SetExtent(&rcFollower) to commit the updated position and refresh layout.
 * 
 * Compiler codegen notes:
 * Keeping both 16-byte SGuiExtent structs as local value copies reproduces the exact 0x20-byte stack frame, callee-saved esi/edi usage, and interleaved field copy schedule emitted by MSVC 7.1 /O2.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiWidget {
public:
    virtual void Unused00();
    virtual void SetExtent(const SGuiExtent* pExtent); // +0x04

    SGuiExtent m_rcExtent; // +0x04
};

class CGuiSubScreen {
public:
    uint32_t m_pad00[0x21C4 / 4];
    CGuiWidget m_cAnchorWidget;     // +0x21C4 (m_rcExtent at +0x21C8)
    uint32_t m_pad21D8[(0x23F0 - 0x21D8) / 4];
    CGuiWidget m_cFollowerWidget;   // +0x23F0 (m_rcExtent at +0x23F4)

    void AlignFollowerToAnchor();
};

void CGuiSubScreen::AlignFollowerToAnchor()
{
    SGuiExtent rcFollower = m_cFollowerWidget.m_rcExtent;
    SGuiExtent rcAnchor = m_cAnchorWidget.m_rcExtent;
    rcFollower.m_nLeft = rcAnchor.m_nLeft + 10;
    rcFollower.m_nTop = rcAnchor.m_nTop;
    m_cFollowerWidget.SetExtent(&rcFollower);
}
