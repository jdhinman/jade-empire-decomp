// Function: je_render_0064a0c0
// Address:  0x0064a0c0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:39:58.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a0c0
/*
 * Notes:
 * CAuroraScrollState::SetScrollPosition (Aurora_Renderer_D3D9.cpp) clamps and updates the scroll offset of an Aurora scrollable subobject and notifies the enclosing host when scrolling backward away from the end.
 * 
 * Parameters and layout:
 * - Implicit `this` in `ECX` (`__thiscall`, 1 arg `int nPosition`, `ret 4`).
 * - `this+0x28` (`int m_nMaxPosition`): upper scroll bound.
 * - `this+0x44` (`int m_nCurrentPosition`): current scroll offset.
 * - `this+0x48` (`int m_nVisibleCount`): visible page span.
 * - Embedded as a secondary base at offset `+0x29c` inside `CAuroraScrollableHost`.
 * 
 * Algorithm and side effects:
 * 1. Clamps `nPosition` to `[0, m_nMaxPosition]` via `if (nPosition > m_nMaxPosition) ... else if (nPosition < 0) ...`.
 * 2. Checks if the prior viewport was at the end (`m_nVisibleCount + oldPos == m_nMaxPosition`) and `nPosition < oldPos`.
 * 3. Writes `m_nCurrentPosition = nPosition`. When scrolling back from the end, adjusts `this` by `-0x29c` and calls `CAuroraScrollableHost::OnScrollChangedFromEnd()`. Returns the clamped `nPosition` in `EAX`.
 * 
 * Edge cases and codegen:
 * - Because clamping uses `if / else if`, a negative `m_nMaxPosition` clamps larger inputs to `m_nMaxPosition` rather than `0`.
 * - MSVC 7.1 (`/O2`) keeps `nPosition` in `esi`, briefly saves/restores `edi` around the sum comparison, emits `add ecx, -0x29c` (`0xfffffd64`) for the `static_cast` to `CAuroraScrollableHost*`, and duplicates the trailing store/return epilogue.
 */

#include "je_common.h"

class CAuroraScrollableHost;

class CAuroraScrollState {
public:
    unsigned char m_pad00[0x28];
    int m_nMaxPosition;
    unsigned char m_pad2c[0x18];
    int m_nCurrentPosition;
    int m_nVisibleCount;

    int SetScrollPosition(int nPosition);
};

class CAuroraScrollableBase {
public:
    unsigned char m_pad00[0x29c];
};

class CAuroraScrollableHost : public CAuroraScrollableBase, public CAuroraScrollState {
public:
    void OnScrollChangedFromEnd();
};

int CAuroraScrollState::SetScrollPosition(int nPosition) {
    if (nPosition > m_nMaxPosition) {
        nPosition = m_nMaxPosition;
    } else if (nPosition < 0) {
        nPosition = 0;
    }

    int nOldPos = m_nCurrentPosition;
    if (m_nVisibleCount + nOldPos == m_nMaxPosition && nPosition < nOldPos) {
        m_nCurrentPosition = nPosition;
        static_cast<CAuroraScrollableHost*>(this)->OnScrollChangedFromEnd();
        return nPosition;
    }

    m_nCurrentPosition = nPosition;
    return nPosition;
}
