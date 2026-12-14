// Function: je_game_00448840
// Address:  0x00448840 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:26:53.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448840
/*
 * Notes:
 * Function Role & Subsystem:
 * CGameCharacterStats::GetCurrentValueInt (BioWare_GameLogic.cpp) is a read-only getter that reads a floating-point stat/meter field on a game character/stats object and returns its value truncated toward zero as a signed 32-bit integer.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX, zero stack arguments, returning `int` in EAX, and allocating an 8-byte local stack frame (`sub esp, 0x8`) for x87 control-word and integer-conversion temporaries.
 * Key object offset:
 * - +0x614 (`float m_fCurrentValue`): floating-point stat value read and truncated to `int`.
 * 
 * Algorithm, Side Effects & Invariants:
 * Loads `m_fCurrentValue` from `[this + 0x614]`, converts it to `int` using C/C++ truncation-toward-zero semantics, and returns the resulting integer in EAX. Pure read-only accessor; preserves the caller's x87 FPU control word and all callee-saved registers. Out-of-range floats or NaN produce the x87 indefinite integer (`0x80000000`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 with `/G7` (Pentium 4 tuning) inlines the float-to-int truncation sequence instead of calling `__ftol2`: it saves the x87 control word with `fnstcw [esp+0x2]`, sets rounding-control bits `RC=11` (truncate toward zero) via `or ah, 0xC`, loads the modified control word (`fldcw`), converts via `fistp DWORD PTR [esp+0x4]`, restores the original control word (`fldcw [esp+0x2]`), and returns EAX.
 */

class CGameCharacterStats {
public:
    uint8_t m_pad00[0x614];
    float m_fCurrentValue;

    int GetCurrentValueInt();
};

int CGameCharacterStats::GetCurrentValueInt() {
    return (int)m_fCurrentValue;
}
