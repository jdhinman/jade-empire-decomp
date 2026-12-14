// Function: je_game_00681560
// Address:  0x00681560 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:42.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00681560
/*
 * Notes:
 * Subsystem & Role:
 * Flying shooter minigame projectile classifier CShooterProjectile::IsPlayerProjectile in BioWare_GameLogic.cpp. Tests whether the projectile type field at offset +0x04 matches any of the three player-fired projectile types (1, 2, or 4), returning 1 if so and 0 otherwise.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): const CShooterProjectile* with int m_nProjectileType at +0x04.
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_nProjectileType into EAX and compares sequentially against 1, 2, and 4.
 * 2. Returns 1 (mov eax, 1; ret) if any comparison matches, or 0 (xor eax, eax; ret) otherwise.
 * 
 * Compiler Codegen Notes:
 * Matches all 11 instructions of the MSVC 7.1 /O2 triple-equality predicate cleanly with zero stack delta.
 */

class CShooterProjectile {
public:
    unsigned char m_pad00[0x4];
    int m_nProjectileType;

    int IsPlayerProjectile() const;
};

int CShooterProjectile::IsPlayerProjectile() const {
    if (m_nProjectileType == 1 || m_nProjectileType == 2 || m_nProjectileType == 4) {
        return 1;
    }
    return 0;
}
