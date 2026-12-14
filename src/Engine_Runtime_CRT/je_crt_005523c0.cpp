// Function: je_crt_005523c0
// Address:  0x005523c0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:28.650Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005523c0
/*
 * Notes:
 * CScreenShop::ClearInventoryList (11 bytes) is a __thiscall forwarding thunk in the Jade Empire UI shop/merchant screen that invokes `Clear()` on an embedded `CUIListWidget` subobject at offset `+0x28c`.
 * 
 * Parameters and struct layout:
 * - `this` (`CScreenShop*` in `ecx`):
 *   - `+0x28c`: `m_InventoryList` (`CUIListWidget`), the embedded shop item list widget.
 * 
 * Algorithm and side effects:
 * - Adjusts `ecx` by `+0x28c` (`add ecx, 0x28c`) to point to `m_InventoryList` and tail-jumps (`jmp`) directly into `CUIListWidget::Clear()`.
 * 
 * Edge cases and codegen details:
 * - Paired directly with `CScreenShop::RefreshInventoryList` (`+0x28c` thunk to `Refresh()`). MSVC 7.1 `/O2` emits a compact 11-byte `add ecx, 0x28c; jmp rel32` tail-call sequence.
 */

struct CUIListWidget {
    void Clear();
};

struct CScreenShop {
    unsigned char m_pad00[0x28c];
    CUIListWidget m_InventoryList;

    void ClearInventoryList();
};

void CScreenShop::ClearInventoryList() {
    m_InventoryList.Clear();
}
