// Function: je_crt_00589d40
// Address:  0x00589d40 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:37:26.674Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589d40
/*
 * Notes:
 * CGuiPanel::AlignToExtent (0x00589d40, 75 bytes, Engine_Runtime_CRT.cpp) repositions a UI panel relative to an anchor extent rectangle while preserving its own width and height. It is called from UI layout logic (caller at 0x00541130) to align a panel flush with the bottom-left corner of a target control with a 2-pixel border overhang.
 * 
 * Parameters and ABI:
 * - __thiscall on CGuiPanel (this in ECX, 16-byte by-value struct argument cleaned by ret 0x10).
 * - rcAnchor (CGuiExtent passed by value on the stack at [esp+0x4..+0x13] before prologue): four 32-bit signed integers representing (m_nLeft, m_nTop, m_nWidth, m_nHeight). Only m_nLeft, m_nTop, and m_nHeight are read; m_nWidth is unused.
 * 
 * Struct layout and vtable:
 * - CGuiPanel+0x00: vtable pointer; slot 1 (vtable+0x04) is virtual void SetExtent(const CGuiExtent& rcExtent).
 * - CGuiPanel+0x04 (CGuiExtent m_rcExtent): 16-byte rectangle storing the panel's current m_nLeft, m_nTop, m_nWidth, and m_nHeight.
 * 
 * Algorithm and side effects:
 * - Copies this->m_rcExtent into a 16-byte stack temporary rcExtent, keeping m_nWidth and m_nHeight unchanged.
 * - Sets rcExtent.m_nLeft = rcAnchor.m_nLeft - 2.
 * - Sets rcExtent.m_nTop = rcAnchor.m_nHeight + rcAnchor.m_nTop - rcExtent.m_nHeight + 2, aligning the bottom edge of the panel 2 pixels below the bottom edge of rcAnchor.
 * - Invokes the virtual SetExtent(rcExtent) method so derived panel classes can update child layouts or rendering bounds.
 * 
 * Compiler codegen notes:
 * - MSVC 7.1 (/O2) performs the 16-byte struct copy with four dword moves and folds the final addition of m_nHeight and constant +2 into a single lea edx, [edx + eax*1 + 0x2] instruction.
 * - Writing rcAnchor.m_nHeight + rcAnchor.m_nTop - rcExtent.m_nHeight + 2 reproduces the exact load ordering of [esp+0x18] into edx before [esp+0x20] into eax.
 */

#include "je_common.h"

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiPanel {
public:
    CGuiExtent m_rcExtent;

    virtual ~CGuiPanel();
    virtual void SetExtent(const CGuiExtent& rcExtent);

    void AlignToExtent(CGuiExtent rcAnchor);
};

void CGuiPanel::AlignToExtent(CGuiExtent rcAnchor) {
    CGuiExtent rcExtent = m_rcExtent;
    rcExtent.m_nLeft = rcAnchor.m_nLeft - 2;
    rcExtent.m_nTop = rcAnchor.m_nHeight + rcAnchor.m_nTop - rcExtent.m_nHeight + 2;
    SetExtent(rcExtent);
}
