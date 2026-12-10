// Function: je_crt_0051f0e0
// Address:  0x0051f0e0 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:43:11.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051f0e0
/*
 * Notes:
 * Role & Subsystem:
 * CGuiCompositePanel::SetRect (VA 0x0051f0e0, 254 bytes, Engine_Runtime_CRT.cpp) updates the bounding rectangle of a five-part composite GUI widget (four border/corner child widgets plus one central inner widget), queries the resulting rectangles of the four outer children, computes their combined union rectangle, and applies the bounds to the inner widget.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CGuiCompositePanel*`): polymorphic GUI container with vtable pointer at `+0x00`, `CGuiRect m_rcBounds` (16 bytes: `left`, `top`, `right`, `bottom`) at `+0x04`, and five embedded child widgets:
 *   - `m_widgetA` (`CGuiChildWidget`, size `0xc4`) at `+0xa8`
 *   - `m_widgetB` (`CGuiChildWidget`, size `0xc4`) at `+0x16c`
 *   - `m_widgetMiddle` (`CGuiInnerWidget`, size `0x9c`) at `+0x230`
 *   - `m_widgetC` (`CGuiChildWidget`, size `0xc4`) at `+0x2cc`
 *   - `m_widgetD` (`CGuiChildWidget`, size `0xc4`) at `+0x390`
 * - `rc` (`const CGuiRect&`): incoming 16-byte bounding rectangle passed by const reference.
 * - Child virtual `SetRect` sits at vtable offset `+0x04`; `CGuiChildWidget::GetRect` (`0x00526d20`) returns a 16-byte `CGuiRect` via hidden sret pointer; `UnionRect` (`0x0051b6b0`) is a `__cdecl` 16-byte sret binary helper taking two `const CGuiRect&` arguments.
 * 
 * Algorithm & Side Effects:
 * Copies `rc` into `m_rcBounds` via four 32-bit moves, then invokes virtual `SetRect(rc)` on `m_widgetA`, `m_widgetB`, `m_widgetC`, and `m_widgetD` in order. Calls `GetRect()` on each of the four children into four 16-byte stack locals (`rcA..rcD`) and evaluates `UnionRect(UnionRect(rcA, rcB), UnionRect(rcC, rcD))` (discarding the final combined temporary). Finishes by invoking virtual `SetRect(rc)` on `m_widgetMiddle`.
 * 
 * Edge Cases & Codegen Details:
 * Giving `CGuiRect` a trivial user-declared default constructor (`CGuiRect() {}`) makes it non-POD under MSVC 7.1, which allows the compiler to pass the sret `eax` returned by each inner `UnionRect` call directly via `push eax` as a `const CGuiRect&` argument instead of copying 16-byte POD temporaries, matching the exact `0x70`-byte stack frame (seven 16-byte `CGuiRect` slots) and right-to-left evaluation order.
 */

#include "je_common.h"

struct CGuiRect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;

    CGuiRect() {}
};

extern CGuiRect UnionRect(const CGuiRect& rcA, const CGuiRect& rcB);

struct CGuiChildWidget {
    uint8_t m_pad00[0xc0];

    virtual ~CGuiChildWidget();
    virtual void SetRect(const CGuiRect& rc);

    CGuiRect GetRect();
};

struct CGuiInnerWidget {
    uint8_t m_pad00[0x98];

    virtual ~CGuiInnerWidget();
    virtual void SetRect(const CGuiRect& rc);
};

struct CGuiCompositePanel {
    CGuiRect        m_rcBounds;
    uint8_t         m_pad14[0x94];
    CGuiChildWidget m_widgetA;
    CGuiChildWidget m_widgetB;
    CGuiInnerWidget m_widgetMiddle;
    CGuiChildWidget m_widgetC;
    CGuiChildWidget m_widgetD;

    virtual ~CGuiCompositePanel();
    virtual void SetRect(const CGuiRect& rc);
};

void CGuiCompositePanel::SetRect(const CGuiRect& rc) {
    m_rcBounds = rc;
    m_widgetA.SetRect(rc);
    m_widgetB.SetRect(rc);
    m_widgetC.SetRect(rc);
    m_widgetD.SetRect(rc);

    CGuiRect rcA = m_widgetA.GetRect();
    CGuiRect rcB = m_widgetB.GetRect();
    CGuiRect rcC = m_widgetC.GetRect();
    CGuiRect rcD = m_widgetD.GetRect();

    UnionRect(UnionRect(rcA, rcB), UnionRect(rcC, rcD));

    m_widgetMiddle.SetRect(rc);
}
