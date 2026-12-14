// Function: je_crt_00554500
// Address:  0x00554500 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:30.227Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554500
/*
 * Notes:
 * CScreenMap::RefreshEntries (11 bytes) is a __thiscall forwarding thunk in the Jade Empire UI map/location screen that invokes `Refresh()` on an embedded `CUIListWidget` subobject at offset `+0x85c`.
 * 
 * Parameters and struct layout:
 * - `this` (`CScreenMap*` in `ecx`):
 *   - `+0x85c`: `m_Entries` (`CUIListWidget`), the embedded map entry list widget.
 * 
 * Algorithm and side effects:
 * - Adjusts `ecx` by `+0x85c` (`add ecx, 0x85c`) to address the embedded widget and tail-jumps (`jmp`) directly into `CUIListWidget::Refresh()`.
 * 
 * Edge cases and codegen details:
 * - Standard MSVC 7.1 `/O2` sibling tail-call thunk (`add ecx, 0x85c; jmp rel32`), zero stack usage, preserving all callee-saved registers.
 */

struct CUIListWidget {
    void Refresh();
};

struct CScreenMap {
    unsigned char m_pad00[0x85c];
    CUIListWidget m_Entries;

    void RefreshEntries();
};

void CScreenMap::RefreshEntries() {
    m_Entries.Refresh();
}
