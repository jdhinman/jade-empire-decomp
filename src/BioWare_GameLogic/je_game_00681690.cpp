// Function: je_game_00681690
// Address:  0x00681690 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:16:42.692Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681690
/*
 * Notes:
 * Subsystem & Role:
 * Flying shooter minigame actor predicate CShooterActor::IsInvulnerable in BioWare_GameLogic.cpp. Determines whether the shooter actor is currently invulnerable or inactive by checking if its state equals 4 or its explicit invulnerability flag byte at offset +0x100 is non-zero.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CShooterActor* containing:
 *   - +0x04: int m_nState (state 4 indicates invulnerable/exempt state).
 *   - +0x100: uint8_t m_bForceInvulnerable (non-zero overrides damageability).
 * 
 * Algorithm & Side Effects:
 * 1. Compares m_nState against 4; if equal, returns 1.
 * 2. Compares m_bForceInvulnerable against 0; if non-zero, returns 1.
 * 3. Otherwise returns 0. Pure read-only predicate with no side effects.
 * 
 * Compiler Codegen Notes:
 * Using an explicit if (cond) return 1; return 0; yields the exact MSVC 7.1 /O2 branch layout (je/jne to mov eax, 1; ret with xor eax, eax; ret fallthrough) across all 8 instructions.
 */

class CShooterActor {
public:
    unsigned char m_pad00[0x4];
    int m_nState;
    unsigned char m_pad08[0xf8];
    uint8_t m_bForceInvulnerable;

    int IsInvulnerable();
};

int CShooterActor::IsInvulnerable() {
    if (m_nState == 4 || m_bForceInvulnerable != 0) {
        return 1;
    }
    return 0;
}
