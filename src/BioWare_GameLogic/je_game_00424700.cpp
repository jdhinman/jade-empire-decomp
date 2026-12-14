// Function: je_game_00424700
// Address:  0x00424700 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:44:36.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00424700
/*
 * Notes:
 * Zero-argument wrapper method that delegates to a 4-argument __thiscall transition/state helper on the same object with constant arguments (0, 5, 0, 1) (CGuiMenuController::EnterDefaultTransition, Game_Logic_Core.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX with 0 stack arguments (`ret`).
 * - Preserves ECX (`this`) and invokes the 4-argument __thiscall member function at 0x004601b0 with arguments (0, 5, 0, 1).
 * 
 * Algorithm & Codegen Notes:
 * - Pushes immediate arguments right-to-left (1, 0, 5, 0) using 2-byte `push imm8` encodings, calls 0x004601b0 (which cleans the 16-byte stack frame via `ret 0x10`), and returns via `ret`. Because arguments are pushed onto the stack, MSVC 7.1 emits `call` + `ret` rather than a tail-call jump.
 */

class CGuiMenuController {
public:
    void SetMenuTransition(int nParam0, int nState, int nParam2, int bImmediate);
    void EnterDefaultTransition();
};

void CGuiMenuController::EnterDefaultTransition() {
    SetMenuTransition(0, 5, 0, 1);
}
