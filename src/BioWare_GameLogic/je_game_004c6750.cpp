// Function: je_game_004c6750
// Address:  0x004c6750 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:44:47.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6750
/*
 * Notes:
 * Queries a 1-argument __thiscall lookup method on `this` with argument 0 and normalizes the returned pointer/integer into a 0/1 boolean integer (CNWSCombatSystem::HasDefaultTarget, Game_Logic_Core.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX with 0 stack arguments (`ret`), returning `int` (0 or 1) in EAX.
 * - Calls the 1-argument __thiscall member function at 0x0040eca0 with argument 0.
 * 
 * Algorithm & Codegen Notes:
 * - Pushes immediate 0, calls 0x0040eca0 (callee cleans 4 bytes), and converts the return value in EAX to a normalized 0/1 boolean via the classic MSVC 7.1 branchless idiom `neg eax; sbb eax, eax; neg eax` (evaluating `result != 0`), then returns with `ret`.
 */

class CNWSCombatSystem {
public:
    void* GetActiveTarget(int nSlot);
    int HasDefaultTarget();
};

int CNWSCombatSystem::HasDefaultTarget() {
    return GetActiveTarget(0) != 0;
}
