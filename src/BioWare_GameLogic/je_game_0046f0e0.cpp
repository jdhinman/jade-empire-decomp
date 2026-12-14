// Function: je_game_0046f0e0
// Address:  0x0046f0e0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:30.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f0e0
/*
 * Notes:
 * Subsystem & Role:
 * Creature combat state predicate CCreatureCombatState::IsBusy in BioWare_GameLogic.cpp. Checks whether either of two consecutive combat state flags at offsets +0x65C or +0x660 is non-zero, returning 1 if busy or 0 if idle.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CCreatureCombatState* with int m_bActionActive at +0x65C and int m_bRecoveryActive at +0x660.
 * 
 * Algorithm & Side Effects:
 * 1. Compares [ecx+0x65C] against 0; if non-zero, returns 1.
 * 2. Compares [ecx+0x660] against 0; if non-zero, returns 1.
 * 3. Otherwise returns 0 (xor eax, eax; ret).
 * 
 * Compiler Codegen Notes:
 * Matches all 8 instructions of the MSVC 7.1 /O2 dual-flag predicate identically.
 */

class CCreatureCombatState {
public:
    unsigned char m_pad00[0x65c];
    int m_bActionActive;
    int m_bRecoveryActive;

    int IsBusy() const;
};

int CCreatureCombatState::IsBusy() const {
    if (m_bActionActive != 0 || m_bRecoveryActive != 0) {
        return 1;
    }
    return 0;
}
