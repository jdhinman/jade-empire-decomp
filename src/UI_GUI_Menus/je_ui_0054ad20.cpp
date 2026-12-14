// Function: je_ui_0054ad20
// Address:  0x0054ad20 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:06:51.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ad20
/*
 * Notes:
 * CGuiSelectionList::OnSelectionReset (0x0054ad20, 17 B) handles a two-argument UI selection callback and, when the second argument nIndex equals -1 (invalid/cleared selection), invokes SetSelectedIndex(-1) (0x0054aba0) on the same list object.
 * 
 * Parameters & Calling Convention:
 * - this (ecx): CGuiSelectionList instance forwarded in ecx to SetSelectedIndex (0x0054aba0).
 * - nArg1 (int, [esp+0x04]): unused first callback parameter.
 * - nIndex (int, [esp+0x08]): selection index checked against -1 (0xffffffff); callee cleans 8 bytes (ret 0x8).
 * 
 * Behavior & Invariants:
 * 1. Compares nIndex against -1.
 * 2. Only when nIndex == -1 does it call this->SetSelectedIndex(-1) to clear the current selection state.
 * 3. For all other values of nIndex, returns immediately without side effects.
 * 
 * Compiler Codegen Notes:
 * Compiles to a 5-instruction __thiscall guard (cmp dword ptr [esp+8], -1; jne; push -1; call; ret 8) in 17 bytes with zero stack frame.
 */

struct CGuiSelectionList {
    void SetSelectedIndex(int nIndex);
    void OnSelectionReset(int nArg1, int nIndex);
};

void CGuiSelectionList::OnSelectionReset(int nArg1, int nIndex) {
    if (nIndex == -1) {
        SetSelectedIndex(-1);
    }
}
