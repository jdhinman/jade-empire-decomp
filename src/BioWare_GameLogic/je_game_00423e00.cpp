// Function: je_game_00423e00
// Address:  0x00423e00 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:09:54.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423e00
/*
 * Notes:
 * CNWSCreatureStats::GetEffectiveLevel is a __thiscall clamped integer accessor (BioWare Aurora game logic subsystem, VA 0x00423e00, 17 bytes) that reads a signed 32-bit stat/level field at offset +0x940 and enforces a lower bound of 1.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to the creature/stats object containing signed 32-bit field m_nBaseLevel at byte offset +0x940.
 * - No stack arguments.
 * - Return (EAX): m_nBaseLevel if m_nBaseLevel >= 1, otherwise 1.
 * 
 * Algorithm & Side Effects:
 * Pure read-only accessor with no state mutations or external calls. Loads `[ecx + 0x940]` into EAX, performs a signed comparison against 1 (`cmp eax, 1`), branches past the clamp on `jge`, and otherwise loads immediate 1 into EAX before returning. Prevents zero or negative stat/level values from reaching downstream combat or progression formulas (called from 0x00481460 and 0x004eced0).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, the signed lower-bound check compiles to a compact 5-instruction, 17-byte branchless-stack sequence (`mov eax, [ecx+940h]; cmp eax, 1; jge done; mov eax, 1; ret`) with zero stack frame overhead.
 */

class CNWSCreatureStats {
public:
    unsigned char m_pad000[0x940];
    int m_nBaseLevel;

    int GetEffectiveLevel();
};

int CNWSCreatureStats::GetEffectiveLevel() {
    int nLevel = m_nBaseLevel;
    if (nLevel < 1) {
        return 1;
    }
    return nLevel;
}
