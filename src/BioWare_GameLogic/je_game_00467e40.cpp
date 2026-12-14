// Function: je_game_00467e40
// Address:  0x00467e40 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:33.250Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467e40
/*
 * Notes:
 * Subsystem & Role:
 * Game actor state query CGameActor::IsInCombatStance in BioWare_GameLogic.cpp. Safely checks whether the actor's stats/state component at offset +0x30 is present and whether its byte mode field at offset +0xF0 equals 3.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGameActor* with CActorStats* m_pStats at +0x30.
 * - CActorStats::m_nStanceMode (+0xF0): uint8_t state/mode byte compared against 3.
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pStats (+0x30) into EAX and tests for NULL; returns 0 immediately if NULL.
 * 2. Compares m_pStats->m_nStanceMode (+0xF0) against 3 and converts the equality flag into a 32-bit integer (0 or 1) via xor ecx, ecx; sete cl; mov eax, ecx.
 * 
 * Compiler Codegen Notes:
 * Returning the boolean comparison expression directly inside the non-null branch causes MSVC 7.1 /O2 to emit the exact xor/cmp/sete/mov sequence across all 10 instructions.
 */

struct CActorStats {
    unsigned char m_pad00[0xf0];
    uint8_t m_nStanceMode;
};

class CGameActor {
public:
    unsigned char m_pad00[0x30];
    CActorStats* m_pStats;

    int IsInCombatStance();
};

int CGameActor::IsInCombatStance() {
    if (m_pStats != 0) {
        return m_pStats->m_nStanceMode == 3;
    }
    return 0;
}
