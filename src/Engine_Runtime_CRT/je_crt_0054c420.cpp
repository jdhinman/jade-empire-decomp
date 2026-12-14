// Function: je_crt_0054c420
// Address:  0x0054c420 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:43:27.535Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054c420
/*
 * Notes:
 * CGuiCategoryScreen::SetSelectedCategory (VA 0x0054c420, 29 bytes) is a `__thiscall` UI screen setter in `Engine_Runtime_CRT.cpp` that updates the active category/tab identifier at offset +0x1080 and immediately refreshes the screen's entry list and visual presentation via two sequential member calls.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the GUI screen instance. Offset +0x1080 holds the 32-bit selected category/filter value (`m_nSelectedCategory`).
 * - `nCategory` (`[esp+0x4]`, `int`): New category/filter ID to activate.
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi` and writes `nCategory` to `this+0x1080`.
 * 2. Calls `RefreshEntries()` (0x0054c320) to repopulate the screen's entries for the newly selected category.
 * 3. Reloads `ecx = esi` and calls `UpdateSelectionVisuals()` (0x0054c1e0) to synchronize highlight/text widgets.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, `this` is preserved in `esi` across both zero-argument `__thiscall` helpers, compiling to 9 instructions ending in `pop esi; ret 0x4`.
 */

class CGuiCategoryScreen {
public:
    unsigned char m_pad00[0x1080];
    int m_nSelectedCategory; // +0x1080

    void RefreshEntries();
    void UpdateSelectionVisuals();
    void SetSelectedCategory(int nCategory);
};

void CGuiCategoryScreen::SetSelectedCategory(int nCategory) {
    m_nSelectedCategory = nCategory;
    RefreshEntries();
    UpdateSelectionVisuals();
}
