// Function: je_game_0050fa80
// Address:  0x0050fa80 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:11:07.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fa80
/*
 * Notes:
 * CGameEffect::SetExpiryTime (VA 0x0050fa80, 17 bytes, BioWare_GameLogic.cpp / cgameeffect.cpp) is a leaf __thiscall mutator on BioWare's Aurora/Odyssey gameplay effect class CGameEffect. It sits directly after SetString (0x0050fa40, asserting against ".\cgameeffect.cpp") and immediately before its paired getter GetExpiryTime (0x0050faa0, writing [this+0x10] and [this+0x14] to two output pointers).
 * 
 * Parameters & Layout:
 * - Implicit `this` pointer in ECX (`CGameEffect*`).
 * - `uint32_t nCalendarDay` (`[esp+0x4]`): world calendar day component of the effect's expiration timestamp, stored at `+0x10` (`m_nExpiryCalendarDay`).
 * - `uint32_t nTimeOfDay` (`[esp+0x8]`): time-of-day millisecond/tick component of the expiration timestamp, stored at `+0x14` (`m_nExpiryTimeOfDay`).
 * 
 * Behavior & Usage:
 * Invoked by the effect application pipeline (e.g., 0x004e0d90) after computing the world clock expiry from the current game time and effect duration (`m_fDuration` at `+0x0C`). Performs two 32-bit stores with no validation or side effects and cleans 8 bytes of stack arguments via `ret 0x8`. MSVC 7.1 loads both arguments into EAX/EDX before issuing the paired stores (`mov [ecx+0x10], eax; mov [ecx+0x14], edx`) with zero frame overhead.
 */

#include "je_common.h"

class CGameEffect {
public:
    unsigned char m_pad00[0x10];
    uint32_t m_nExpiryCalendarDay;
    uint32_t m_nExpiryTimeOfDay;

    void SetExpiryTime(uint32_t nCalendarDay, uint32_t nTimeOfDay);
};

void CGameEffect::SetExpiryTime(uint32_t nCalendarDay, uint32_t nTimeOfDay) {
    m_nExpiryCalendarDay = nCalendarDay;
    m_nExpiryTimeOfDay = nTimeOfDay;
}
