// Function: je_crt_005523d0
// Address:  0x005523d0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:29.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005523d0
/*
 * Notes:
 * CScreenShop::RefreshInventoryList (11 bytes) is a __thiscall forwarding thunk in the Jade Empire UI shop/merchant screen that invokes `Refresh()` on an embedded `CUIListWidget` subobject at offset `+0x28c`.
 * 
 * Parameters and struct layout:
 * - `this` (`CScreenShop*` in `ecx`):
 *   - `+0x28c`: `m_InventoryList` (`CUIListWidget`), the embedded shop item list widget.
 * 
 * Algorithm and side effects:
 * - Adjusts `ecx` by `+0x28c` (`add ecx, 0x28c`) to point to `m_InventoryList` and tail-jumps (`jmp`) directly into `CUIListWidget::Refresh()`.
 * 
 * Edge cases and codegen details:
 * - Immediately follows `CScreenShop::ClearInventoryList` in the binary and targets the same `+0x28c` subobject. MSVC 7.1 `/O2` emits a 6-byte `add ecx, 0x28c` plus 5-byte relative `jmp`.
 */

struct CUIListWidget {
    void Refresh();
};

struct CScreenShop {
    unsigned char m_pad00[0x28c];
    CUIListWidget m_InventoryList;

    void RefreshInventoryList();
};

void CScreenShop::RefreshInventoryList() {
    m_InventoryList.Refresh();
}
