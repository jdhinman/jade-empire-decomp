// Function: je_game_00682460
// Address:  0x00682460 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:24:07.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00682460
/*
 * Notes:
 * CGameWorldState::ReleaseCombatMusic (BioWare_GameLogic.cpp) decrements the active combat/override music reference counter and restores the area's default background music track when the last active reference is released.
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CGameWorldState instance storing m_nCombatMusicCount (int32_t) at byte offset +0x2ac24.
 * - Global g_pAudioMusicManager (CAudioMusicManager*): global audio/music manager singleton storing the area's 16-bit default music track ID (m_wDefaultTrackId, uint16_t) at +0x2f0 and combat track ID (m_wCombatTrackId, uint16_t) at +0x2f2, and exposing RequestMusicTrack(uint16_t wTrackId, int bSkipQueue, int nTransitionMode).
 * 
 * Algorithm and side effects:
 * - Checks whether m_nCombatMusicCount == 1 (meaning this release transitions active combat music from 1 to 0).
 * - If so, loads g_pAudioMusicManager->m_wDefaultTrackId (+0x2f0) and calls g_pAudioMusicManager->RequestMusicTrack(wDefaultTrackId, 0, 0) to queue the default track transition.
 * - Unconditionally decrements m_nCombatMusicCount. (Its companion acquire method checks m_nCombatMusicCount == 0, requests m_wCombatTrackId at +0x2f2, and increments the counter.)
 * 
 * Edge cases and codegen notes:
 * - Does not clamp m_nCombatMusicCount at zero; mismatched acquire/release pairs will underflow the counter.
 * - Compiled under MSVC 7.1 (/O2 /G7 /Oy), preserving this in ESI, passing the 16-bit track ID via "mov ax, WORD PTR [ecx+0x2f0]; push eax", and emitting "add DWORD PTR [esi+0x2ac24], -1" under Pentium 4 tuning.
 */

#include "je_common.h"

class CAudioMusicManager {
public:
    unsigned char m_pad0[0x2f0];
    uint16_t m_wDefaultTrackId;
    uint16_t m_wCombatTrackId;

    void RequestMusicTrack(uint16_t wTrackId, int bSkipQueue, int nTransitionMode);
};

extern CAudioMusicManager* g_pAudioMusicManager;

class CGameWorldState {
public:
    unsigned char m_pad0[0x2ac24];
    int m_nCombatMusicCount;

    void ReleaseCombatMusic();
};

void CGameWorldState::ReleaseCombatMusic() {
    if (m_nCombatMusicCount == 1) {
        g_pAudioMusicManager->RequestMusicTrack(g_pAudioMusicManager->m_wDefaultTrackId, 0, 0);
    }
    --m_nCombatMusicCount;
}
