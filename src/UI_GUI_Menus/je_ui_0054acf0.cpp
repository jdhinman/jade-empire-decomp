// Function: je_ui_0054acf0
// Address:  0x0054acf0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:28:47.715Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054acf0
/*
 * Notes:
 * GUI menu event handler CSWGuiMenu::OnMenuControlEvent(int nParam, uintptr_t nControlId) in UI_GUI_Menus.cpp at VA 0x0054ACF0 (40 bytes).
 * 
 * Role & Subsystem:
 * Filters incoming UI control/event notifications on a Jade Empire menu panel (CSWGuiMenu) and triggers a menu state reset when the event matches either the primary action ID (`1`) or the static control/action tag address at `0x0075B528`.
 * 
 * Parameters & Calling Convention:
 * - `this` (ECX, `__thiscall`): pointer to the CSWGuiMenu instance, passed straight through to the tail-called reset method.
 * - `nParam` ([esp+0x4]): unused input parameter slot overwritten with `0` before the sibling tail call.
 * - `nControlId` ([esp+0x8], cleaned via `ret 0x8`): control identifier or static tag pointer tested against `1` and `&g_nGuiActionTag` (0x0075B528).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `nControlId` from `[esp+0x8]` into EAX.
 * 2. Tests whether `nControlId == 1` (`cmp eax, 0x1; je`) or `nControlId == &g_nGuiActionTag` (`cmp eax, 0x0075B528; jne`).
 * 3. If neither condition matches, returns immediately via `ret 0x8` with no side effects.
 * 4. If either matches, rewrites the incoming stack slots in place (`[esp+0x8] = 1`, `[esp+0x4] = 0`) and tail-jumps directly to `CSWGuiMenu::ResetMenuState(0, 1)` at VA 0x0054AC60, which clears the active selection block at `[this+0x41D8]` and refreshes panel sub-controls.
 * 
 * Edge Cases & Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), performing sibling tail-call optimization by overwriting the caller's two 4-byte stack argument slots and jumping directly to `0x0054AC60` without allocating a stack frame.
 */

#include "je_common.h"

extern uint32_t g_nGuiActionTag;

class CSWGuiMenu {
public:
    void ResetMenuState(int nMode, int nForceRefresh);
    void OnMenuControlEvent(int nParam, uintptr_t nControlId);
};

void CSWGuiMenu::OnMenuControlEvent(int nParam, uintptr_t nControlId) {
    if (nControlId == 1 || nControlId == reinterpret_cast<uintptr_t>(&g_nGuiActionTag)) {
        ResetMenuState(0, 1);
    }
}
