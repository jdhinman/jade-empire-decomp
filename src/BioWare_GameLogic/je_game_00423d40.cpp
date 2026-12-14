// Function: je_game_00423d40
// Address:  0x00423d40 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:26:49.973Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423d40
/*
 * Notes:
 * CGameCreatureStats::GetTruncatedValue (VA 0x00423d40, 45 bytes) is a __thiscall getter in `BioWare_GameLogic.cpp` that reads a 32-bit floating-point field at offset 0x478 and returns its value truncated toward zero as a 32-bit signed integer.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the owning game entity or stats object (`CGameCreatureStats`).
 * - `this + 0x478`: 32-bit IEEE-754 float member (`m_fCurrentValue`).
 * - Return value (EAX): Signed 32-bit integer truncation `(int)m_fCurrentValue`.
 * 
 * Algorithm and Side Effects:
 * 1. Allocates 8 bytes of local stack scratch space (`sub esp, 0x8`) and loads `m_fCurrentValue` onto the x87 FPU stack (`fld DWORD PTR [ecx+0x478]`).
 * 2. Saves the current x87 control word (`fnstcw [esp+0x2]`), sets the round-toward-zero bits (`or ah, 0xc`), and loads the modified control word (`fldcw [esp+0x4]`).
 * 3. Converts and pops the top of the x87 stack into `[esp+0x4]` via `fistp`, restores the original x87 control word (`fldcw [esp+0x2]`), and returns the integer in `eax` with no object side effects.
 * 
 * Compiler Codegen:
 * - Under MSVC 7.1 `/O2 /G7`, a single `(int)float` conversion inlines the x87 control-word truncation sequence instead of calling `__ftol2`, matching all 12 instructions and the 8-byte stack frame exactly.
 */

class CGameCreatureStats {
public:
    unsigned char m_pad0000[0x478];
    float m_fCurrentValue;

    int GetTruncatedValue();
};

int CGameCreatureStats::GetTruncatedValue() {
    return (int)m_fCurrentValue;
}
