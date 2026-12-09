// Function: je_ui_0054e670
// Address:  0x0054e670 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:02:54.270Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054e670
/*
 * Notes:
 * Subsystem: UI GUI Scroll Panel / Drag-Edge Auto-Scroll (`CGuiScrollPanel`, `CGuiMouseEvent`, `CGuiExtent`).
 * 
 * Role: `CGuiScrollPanel::OnDragScroll(CGuiTarget* pTarget, CGuiMouseEvent* pMouse)` (`__thiscall`, 2 stack parameters) checks whether a mouse position during an active drag falls within the left or right edge threshold of `pTarget`, invoking horizontal scroll handlers on `m_SecondaryList`.
 * 
 * Parameters & Key Struct Offsets (`CGuiScrollPanel`):
 * - `this` (`ecx`, preserved in `edi`): Scroll panel instance.
 *   - `+0x628`: `m_SecondaryList` — target list passed to `OnScrollLeft` (`0x54db10`) and `OnScrollRight` (`0x54dee0`).
 *   - `+0x1994`: `CGuiExtent m_DragRegion` (16-byte extent; `m_nWidth` at `+0x199c` is cached in `esi` as the edge margin).
 *   - `+0x19c8`: `unsigned char m_nDragFlags` — bit 1 (`0x2`) gates drag scrolling.
 * - `pTarget` (`[esp+0x20]`, cached in `ebx`): Control whose width (`+0xc`) defines the right edge boundary.
 * - `pMouse` (`[esp+0x28]`): Mouse event object (`m_nX` at `+0x0`, `m_nY` at `+0x4`, `TransformToControl(CGuiTarget*, int*, int*)` at `0x51c290`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `(m_nDragFlags & 2) == 0`.
 * 2. Copies `ext = m_DragRegion` into a local 16-byte `CGuiExtent`, copies `nX = pMouse->m_nX` and `nY = pMouse->m_nY`, and calls `pMouse->TransformToControl(pTarget, &nX, &nY)`.
 * 3. If `nX < ext.m_nWidth`, calls `OnScrollLeft(m_SecondaryList, -1)`.
 * 4. Else if `nX > pTarget->m_nWidth - ext.m_nWidth`, calls `OnScrollRight(m_SecondaryList, 1)`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push ebx` and `push esi` inside the `m_nDragFlags & 2` guard, allocates `0x14` bytes for `ext` (`0x10`) and `nY` (`0x4`), and reuses the dead `pMouse` parameter slot (`[esp+0x28]`) for `nX`.
 */

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiTarget {
    unsigned char m_pad00[0xc];
    int m_nWidth;
};

struct CGuiMouseEvent {
    int m_nX;
    int m_nY;

    void TransformToControl(CGuiTarget* pControl, int* pnX, int* pnY);
};

class CGuiScrollPanel {
public:
    unsigned char m_pad00[0x628];
    unsigned char m_SecondaryList[0x136c];
    CGuiExtent m_DragRegion;
    unsigned char m_pad19A4[0x24];
    unsigned char m_nDragFlags;

    void OnScrollLeft(void* pList, int nDelta);
    void OnScrollRight(void* pList, int nDelta);
    void OnDragScroll(CGuiTarget* pTarget, CGuiMouseEvent* pMouse);
};

void CGuiScrollPanel::OnDragScroll(CGuiTarget* pTarget, CGuiMouseEvent* pMouse) {
    if (m_nDragFlags & 2) {
        CGuiExtent ext = m_DragRegion;
        int nX = pMouse->m_nX;
        int nY = pMouse->m_nY;
        pMouse->TransformToControl(pTarget, &nX, &nY);
        if (nX < ext.m_nWidth) {
            OnScrollLeft(m_SecondaryList, -1);
        } else if (nX > pTarget->m_nWidth - ext.m_nWidth) {
            OnScrollRight(m_SecondaryList, 1);
        }
    }
}
