// Function: je_crt_00519880
// Address:  0x00519880 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:54.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00519880
/*
 * Notes:
 * Role and Subsystem:
 * This 22-byte free helper function (`RefreshDualPanels`, `0x00519880`) in the Aurora Engine UI/panel subsystem triggers a synchronized state refresh across a pair of globally registered GUI panel controller singletons.
 * 
 * Parameters and Global State:
 * - Takes no arguments and returns `void`.
 * - `g_pPrimaryPanel` (`0x0076cafc`): Global pointer to the first `CGuiPanelController` singleton instance.
 * - `g_pSecondaryPanel` (`0x0076cb00`): Global pointer to the second `CGuiPanelController` singleton instance, stored adjacent to `g_pPrimaryPanel` in `.data`/`.bss`.
 * 
 * Algorithm and Side Effects:
 * Loads `g_pPrimaryPanel` into `ecx` and invokes `CGuiPanelController::RefreshState()`, then loads `g_pSecondaryPanel` into `ecx` and transfers control to the same `RefreshState()` method via a sibling tail jump. Both global pointers are assumed non-null whenever this refresh hook is called during active UI state transitions.
 * 
 * Edge Cases and Compiler Codegen:
 * Under MSVC 7.1 `/O2`, because both calls target the same `__thiscall` member function with zero stack parameters and the second call is in tail position, the compiler eliminates the epilogue and emits `jmp CGuiPanelController::RefreshState` directly after loading `ecx`, producing an exact 4-instruction 22-byte sequence with zero stack overhead.
 */

class CGuiPanelController {
public:
    void RefreshState();
};

extern CGuiPanelController* g_pPrimaryPanel;
extern CGuiPanelController* g_pSecondaryPanel;

void RefreshDualPanels() {
    g_pPrimaryPanel->RefreshState();
    g_pSecondaryPanel->RefreshState();
}
