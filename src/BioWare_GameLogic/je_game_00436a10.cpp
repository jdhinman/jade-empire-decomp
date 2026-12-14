// Function: je_game_00436a10
// Address:  0x00436a10 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:26:51.147Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436a10
/*
 * Notes:
 * CGameCreature::GetCurrentHealthInt returns the truncated 32-bit signed integer value of a floating-point stat/attribute field stored at offset +0x47C on a game logic entity/creature class (thiscall, 0 stack parameters, returns int32_t in EAX).
 * 
 * Parameters:
 * - this (ECX): Pointer to the CGameCreature instance.
 * 
 * Key struct layout:
 * - CGameCreature+0x47C: m_fCurrentHealth (32-bit IEEE-754 float stat value).
 * 
 * Algorithm & side effects:
 * Pure read-only accessor. Loads the single-precision float at this+0x47C onto the x87 FPU stack and converts it to a 32-bit signed integer using C/C++ truncation-toward-zero semantics, without modifying object state.
 * 
 * Compiler codegen notes:
 * Under MSVC 7.1 with /O2 /Oy /G7 (Pentium 4 tuning), a standalone `(int32_t)float` conversion is inlined rather than calling the CRT `__ftol2` helper: the compiler allocates an 8-byte stack frame (`sub esp, 0x8`), saves the x87 control word via `fnstcw [esp+2]`, sets the round-toward-zero bits (`or ah, 0xC`), loads the modified control word with `fldcw`, executes `fistp DWORD PTR [esp+4]`, restores the original control word with `fldcw [esp+2]`, and returns the integer in EAX (12 instructions, 45 bytes).
 */

#include "je_common.h"

class CGameCreature {
public:
    uint8_t m_pad00[0x47C];
    float m_fCurrentHealth; // +0x47C

    int32_t GetCurrentHealthInt();
};

int32_t CGameCreature::GetCurrentHealthInt() {
    return (int32_t)this->m_fCurrentHealth;
}
