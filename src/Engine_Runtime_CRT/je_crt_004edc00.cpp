// Function: je_crt_004edc00
// Address:  0x004edc00 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:45:28.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004edc00
/*
 * Notes:
 * Role/Subsystem:
 * Part of Jade Empire's creature statistics and conversation-skill derivation system (`CNWSCreatureStats::GetIntimidation` in `Engine_Runtime_CRT.cpp`). Computes the creature's effective Intimidation skill by combining the base Intimidation score with half the sum of the creature's Spirit and Mind attributes (each floored to a minimum of `1`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CNWSCreatureStats*` in `ecx` (preserved in `esi`), no stack arguments (`ret`).
 * - `+0x710` (`m_nBaseIntimidation`, `int`): permanent/bonus base Intimidation points added after attribute derivation.
 * - `+0x940` (`m_nMind`, `int`): primary Mind attribute score.
 * - `+0x944` (`m_nSpirit`, `int`): primary Spirit attribute score.
 * 
 * Algorithm & Side Effects:
 * 1. Clamps `m_nSpirit` and `m_nMind` individually to a minimum of `1`.
 * 2. Computes `(unsigned int)(nSpirit + nMind)`, converts to `float`, multiplies by `0.5f`, applies `floor` (`0x6b43f0`), and truncates to `int`.
 * 3. Adds `m_nBaseIntimidation` (`+0x710`) and returns the resulting skill score cleanly with no mutations.
 * 
 * Modding & Codegen Notes:
 * Completes the three-skill derivation triplet alongside `GetCharm` (`0x4edb00`) and `GetIntuition` (`0x4edb80`). Unsigned-to-float promotion produces MSVC 7.1's `fild` + `jge` + `fadd 4f800000h` sequence, followed by `fmul 0.5f`, `floor`, and inline `fnstcw`/`fldcw`/`fistp` truncation.
 */

extern "C" double floor(double x);

class CNWSCreatureStats {
public:
    unsigned char m_pad00[0x710];
    int m_nBaseIntimidation;
    unsigned char m_pad714[0x228];
    int m_nBody;
    int m_nMind;
    int m_nSpirit;

    int GetIntimidation();
};

int CNWSCreatureStats::GetIntimidation() {
    int nSpirit = (m_nSpirit < 1) ? 1 : m_nSpirit;
    int nMind = (m_nMind < 1) ? 1 : m_nMind;
    unsigned int nSum = (unsigned int)(nSpirit + nMind);
    return (int)floor((float)nSum * 0.5f) + m_nBaseIntimidation;
}
