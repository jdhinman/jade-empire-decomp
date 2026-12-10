// Function: je_crt_004edb00
// Address:  0x004edb00 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:44:46.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004edb00
/*
 * Notes:
 * Role/Subsystem:
 * Part of Jade Empire's creature statistics and conversation-skill derivation system (`CNWSCreatureStats::GetCharm` in `Engine_Runtime_CRT.cpp`). Computes the creature's effective Charm skill by combining the base Charm value with half the sum of the creature's Body and Mind attributes (each floored to a minimum of `1`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CNWSCreatureStats*` in `ecx` (preserved in `esi`), no stack arguments (`ret`).
 * - `+0x708` (`m_nBaseCharm`, `int`): permanent/bonus base Charm points added after attribute derivation.
 * - `+0x93c` (`m_nBody`, `int`): primary Body attribute score.
 * - `+0x940` (`m_nMind`, `int`): primary Mind attribute score.
 * 
 * Algorithm & Side Effects:
 * 1. Clamps `m_nBody` and `m_nMind` individually to at least `1`.
 * 2. Sums the two clamped scores as an unsigned integer, converts to `float`, multiplies by `0.5f`, and takes `floor(...)` (`0x6b43f0`) before truncating back to `int`.
 * 3. Adds `m_nBaseCharm` (`+0x708`) and returns the total without mutating any object state.
 * 
 * Modding & Codegen Notes:
 * Modders rebalancing Jade Empire's conversational skill progression (Charm, Intuition, Intimidation) can tune the `0.5f` scaling factor (`0x6e1914`) or base skill offsets. Converting the unsigned sum to `float` emits the characteristic `test eax, eax; fild; jge; fadd 4f800000h` sequence, and casting `floor(...)` to `int` emits inline `fnstcw` / `or ah, 0ch` / `fldcw` / `fistp` truncation.
 */

extern "C" double floor(double x);

class CNWSCreatureStats {
public:
    unsigned char m_pad00[0x708];
    int m_nBaseCharm;
    unsigned char m_pad70C[0x230];
    int m_nBody;
    int m_nMind;
    int m_nSpirit;

    int GetCharm();
};

int CNWSCreatureStats::GetCharm() {
    int nBody = (m_nBody < 1) ? 1 : m_nBody;
    int nMind = (m_nMind < 1) ? 1 : m_nMind;
    unsigned int nSum = (unsigned int)(nBody + nMind);
    return (int)floor((float)nSum * 0.5f) + m_nBaseCharm;
}
