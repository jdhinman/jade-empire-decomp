// Function: je_crt_004edb80
// Address:  0x004edb80 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:45:06.598Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004edb80
/*
 * Notes:
 * Role/Subsystem:
 * Part of Jade Empire's creature statistics and conversation-skill derivation system (`CNWSCreatureStats::GetIntuition` in `Engine_Runtime_CRT.cpp`). Computes the creature's effective Intuition skill by combining the base Intuition score with half the sum of the creature's Body and Spirit attributes (each floored to a minimum of `1`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CNWSCreatureStats*` in `ecx` (preserved in `esi`), no stack arguments (`ret`).
 * - `+0x70c` (`m_nBaseIntuition`, `int`): permanent/bonus base Intuition points added after attribute derivation.
 * - `+0x93c` (`m_nBody`, `int`): primary Body attribute score.
 * - `+0x944` (`m_nSpirit`, `int`): primary Spirit attribute score.
 * 
 * Algorithm & Side Effects:
 * 1. Clamps `m_nBody` and `m_nSpirit` individually to at least `1`.
 * 2. Sums the two clamped values as an unsigned integer, converts to `float`, multiplies by `0.5f`, calls `floor` (`0x6b43f0`), and truncates the `double` result to `int`.
 * 3. Adds `m_nBaseIntuition` (`+0x70c`) and returns the effective score with no side effects.
 * 
 * Modding & Codegen Notes:
 * Sibling of `GetCharm` (`0x4edb00`) and `GetIntimidation` (`0x4edc00`). The unsigned-to-float conversion triggers MSVC 7.1's `fild` + `jge` + `fadd 2^32` adjustment, while casting `floor` back to `int` generates inline x87 control-word rounding (`or ah, 0xc`) around `fistp`.
 */

extern "C" double floor(double x);

class CNWSCreatureStats {
public:
    unsigned char m_pad00[0x70C];
    int m_nBaseIntuition;
    unsigned char m_pad710[0x22C];
    int m_nBody;
    int m_nMind;
    int m_nSpirit;

    int GetIntuition();
};

int CNWSCreatureStats::GetIntuition() {
    int nBody = (m_nBody < 1) ? 1 : m_nBody;
    int nSpirit = (m_nSpirit < 1) ? 1 : m_nSpirit;
    unsigned int nSum = (unsigned int)(nBody + nSpirit);
    return (int)floor((float)nSum * 0.5f) + m_nBaseIntuition;
}
