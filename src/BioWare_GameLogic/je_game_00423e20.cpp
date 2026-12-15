// Function: je_game_00423e20
// Address:  0x00423e20 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:10:24.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423e20
/*
 * Notes:
 * CNWSCreatureStats::GetEffectiveSpirit is a __thiscall clamped integer accessor (BioWare Aurora game logic subsystem, VA 0x00423e20, 17 bytes) paired with its adjacent sibling at 0x00423e00 (+0x940); it reads a signed 32-bit attribute/stat field at offset +0x944 and clamps it to a minimum of 1.
 * 
 * Parameters & Layout:
 * - this (ECX): pointer to the creature/stats instance containing signed 32-bit attribute field m_nBaseSpirit at byte offset +0x944 (immediately following the companion attribute at +0x940).
 * - No stack arguments.
 * - Return (EAX): m_nBaseSpirit if >= 1, otherwise 1.
 * 
 * Algorithm & Side Effects:
 * Pure read-only accessor with no side effects. Loads `[ecx + 0x944]` into EAX, compares signed against 1, skips the clamp on `jge`, and otherwise returns 1. Invoked alongside its +0x940 sibling from 0x00481460 and 0x004eced0 to guarantee strictly positive stat values.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2, compiles to 5 instructions / 17 bytes (`mov eax, [ecx+944h]; cmp eax, 1; jge done; mov eax, 1; ret`) with zero stack frame overhead.
 */

class CNWSCreatureStats {
public:
    unsigned char m_pad000[0x944];
    int m_nBaseSpirit;

    int GetEffectiveSpirit();
};

int CNWSCreatureStats::GetEffectiveSpirit() {
    int nSpirit = m_nBaseSpirit;
    if (nSpirit < 1) {
        return 1;
    }
    return nSpirit;
}
