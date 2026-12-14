// Function: je_game_004c67d0
// Address:  0x004c67d0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:44:59.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c67d0
/*
 * Notes:
 * Delegates a zero-argument creature controller operation to an embedded member subobject at offset 0x678 with constant slot argument 9 (CNWSCreatureController::ResetPrimaryAbilitySlot, Game_Logic_Core.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX with 0 stack arguments (`ret`).
 * - Calls the 1-argument __thiscall member function at 0x0058b910 on the embedded member at `this + 0x678` passing integer argument 9.
 * 
 * Struct Layout & Fields:
 * - Offset 0x678: embedded CNWSAbilityTracker subobject whose 1-argument method (0x0058b910) updates or queries slot index 9.
 * 
 * Algorithm & Codegen Notes:
 * - Pushes immediate 9 onto the stack, advances ECX by +0x678, invokes 0x0058b910 via `call` (callee cleans the 4-byte argument), and returns immediately with `ret`. Because a stack argument is pushed, MSVC 7.1 emits `call` + `ret` rather than a tail-call jump.
 */

class CNWSAbilityTracker {
public:
    void ClearSlot(int nSlotIndex);
};

class CNWSCreatureController {
public:
    unsigned char m_pad00[0x678];
    CNWSAbilityTracker m_abilityTracker;

    void ResetPrimaryAbilitySlot();
};

void CNWSCreatureController::ResetPrimaryAbilitySlot() {
    m_abilityTracker.ClearSlot(9);
}
