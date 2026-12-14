// Function: je_game_00412500
// Address:  0x00412500 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:27.487Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412500
/*
 * Notes:
 * Subsystem & Role:
 * Game state predicate CGameInputState::HasPendingInput in BioWare_GameLogic.cpp. Returns 1 if either of two integer state flags at offsets +0x84 or +0x94 is non-zero, or 0 if both are zero.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CGameInputState* with int m_bPrimaryActive at +0x84 and int m_bSecondaryActive at +0x94.
 * 
 * Algorithm & Side Effects:
 * 1. Tests m_bPrimaryActive != 0; if true, branches to mov eax, 1; ret.
 * 2. Tests m_bSecondaryActive != 0; if true, branches to mov eax, 1; ret.
 * 3. Otherwise returns 0 via xor eax, eax; ret.
 * 
 * Compiler Codegen Notes:
 * Explicit if (a != 0 || b != 0) return 1; return 0; reproduces the exact 8-instruction branch layout.
 */

class CGameInputState {
public:
    unsigned char m_pad00[0x84];
    int m_bPrimaryActive;
    unsigned char m_pad88[0xc];
    int m_bSecondaryActive;

    int HasPendingInput() const;
};

int CGameInputState::HasPendingInput() const {
    if (m_bPrimaryActive != 0 || m_bSecondaryActive != 0) {
        return 1;
    }
    return 0;
}
