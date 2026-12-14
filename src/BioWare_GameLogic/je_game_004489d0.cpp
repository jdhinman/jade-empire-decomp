// Function: je_game_004489d0
// Address:  0x004489d0 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:09:12.350Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004489d0
/*
 * Notes:
 * CGameBitfieldState::IsFlagSet (VA 0x004489d0, 44 bytes) is a __thiscall query method in `BioWare_GameLogic.cpp` that tests whether a specific bit in a 14-flag bitmask at object offset +0x14 is set.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the game state object (`CGameBitfieldState`).
 * - `nBitIndex` (`[esp+0x4]`, callee-cleaned via `ret 0x4`): Signed 32-bit flag index; valid range is `0 <= nBitIndex < 14` (`0x0e`).
 * - `this + 0x14`: 32-bit unsigned bitmask (`m_nFlagMask`) holding up to 14 distinct boolean state flags.
 * 
 * Algorithm and Side Effects:
 * 1. Validates `nBitIndex >= 0` (`test ecx, ecx; jl`) and `nBitIndex < 14` (`cmp ecx, 0xe; jge`). Out-of-range indices immediately return `0`.
 * 2. Computes `nBit = 1 << nBitIndex` (`mov eax, 1; shl eax, cl`).
 * 3. Tests `(m_nFlagMask & nBit) == nBit` and returns `1` if the bit is set or `0` otherwise, with no side effects.
 * 
 * Compiler Codegen:
 * - Comparing `(m_nFlagMask & nBit) == nBit` rather than `(m_nFlagMask & nBit) != 0` directly reproduces MSVC 7.1's `and ecx, eax; cmp ecx, eax; sete dl; mov eax, edx` sequence.
 * - The adjacent function at VA 0x00448a00 performs the same `[0, 14)` bounds check for mutating or querying the companion bitfield in the same class.
 */

class CGameBitfieldState {
public:
    unsigned char m_pad00[0x14];
    unsigned int m_nFlagMask;

    int IsFlagSet(int nBitIndex);
};

int CGameBitfieldState::IsFlagSet(int nBitIndex) {
    if (nBitIndex >= 0 && nBitIndex < 14) {
        unsigned int nBit = 1 << nBitIndex;
        return (m_nFlagMask & nBit) == nBit;
    }
    return 0;
}
