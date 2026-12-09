// Function: je_crt_005247e0
// Address:  0x005247e0 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:53:04.102Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005247e0
/*
 * Notes:
 * Updates a GUI list box's bounding extent, resizes its inner content container to account for the scrollbar width (shifting left when the left-aligned scrollbar flag is set), caches the inner extent, and updates scrollbar geometry.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI list-box control (`CGuiListBox::SetExtent`). Keeps the content viewport and scrollbar synchronized whenever the list box is moved or resized.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiListBox*` containing:
 *   - `+0x04`: `SGuiExtent m_extent` (`left, top, width, height`)
 *   - `+0xb0`: `CGuiContentContainer m_contentContainer` (`SetExtent` at `0x528750`, `GetInnerExtent` at `0x526d20`)
 *   - `+0x23c`: `SGuiExtent m_scrollBarExtent`
 *   - `+0x4e0`: `SGuiExtent m_cachedInnerExtent`
 *   - `+0x514`: `unsigned int m_nListFlags` (bit `0x8` = scrollbar positioned on the left side)
 * - `pExtent` (`const SGuiExtent*`), `nChildFlags` (`int`), `nScrollFlags` (`int`).
 * 
 * Algorithm & Side Effects:
 * 1. Copies `*pExtent` into `m_extent` and a local `contentExt`.
 * 2. Copies `m_scrollBarExtent` into a local `scrollExt`. If `m_nListFlags & 8`, increments `contentExt.m_nLeft += scrollExt.m_nWidth`.
 * 3. Subtracts `scrollExt.m_nWidth` from `contentExt.m_nWidth` and calls `m_contentContainer.SetExtent(&contentExt, nChildFlags)`.
 * 4. Queries `m_contentContainer.GetInnerExtent()` and stores the returned 16-byte extent into `m_cachedInnerExtent`.
 * 5. Calls `UpdateScrollBar(nScrollFlags)` (`0x523bd0`).
 * 
 * Edge Cases & Invariants:
 * - Assumes `pExtent` is non-NULL; single conditional branch handles left vs. right scrollbar placement.
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a 0x20-byte stack frame for `contentExt` (`[esp+0x8..0x17]`) and `scrollExt` (`[esp+0x18..0x27]`), reusing `scrollExt`'s 16-byte slot as the sret buffer for `GetInnerExtent()`.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiContentContainer {
public:
    void SetExtent(const SGuiExtent* pExtent, int nFlags);
    SGuiExtent GetInnerExtent();
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x4];
    SGuiExtent m_extent;
    unsigned char m_pad14[0x9c];
    CGuiContentContainer m_contentContainer;
    unsigned char m_padB1[0x18b];
    SGuiExtent m_scrollBarExtent;
    unsigned char m_pad24C[0x294];
    SGuiExtent m_cachedInnerExtent;
    unsigned char m_pad4F0[0x24];
    unsigned int m_nListFlags;

    void UpdateScrollBar(int nUpdateFlags);
    void SetExtent(const SGuiExtent* pExtent, int nChildFlags, int nScrollFlags);
};

void CGuiListBox::SetExtent(const SGuiExtent* pExtent, int nChildFlags, int nScrollFlags) {
    m_extent = *pExtent;
    SGuiExtent contentExt = *pExtent;
    SGuiExtent scrollExt = m_scrollBarExtent;
    if (m_nListFlags & 8) {
        contentExt.m_nLeft += scrollExt.m_nWidth;
    }
    contentExt.m_nWidth -= scrollExt.m_nWidth;
    m_contentContainer.SetExtent(&contentExt, nChildFlags);
    m_cachedInnerExtent = m_contentContainer.GetInnerExtent();
    UpdateScrollBar(nScrollFlags);
}
