// Function: je_anim_004d9d80
// Address:  0x004d9d80 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:54:04.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004d9d80
/*
 * Notes:
 * CGameEffect::SetExpiryTime (0x004d9d80, 206 B) computes and stores the world-clock expiry timestamp (calendar day and time of day) for a game effect given a duration in seconds and an original duration value.
 * 
 * Parameters & Layout:
 * - this (CGameEffect*): stores m_nExpiryCalendarDay (uint32_t) at +0x7C, m_nExpiryTimeOfDay (uint32_t) at +0x80, and m_fDuration (float) at +0x84.
 * - fSeconds (float): duration offset in seconds, or sentinel values +FLT_MAX (0x7F7FFFFF) / -FLT_MAX (0xFF7FFFFF).
 * - fDuration (float): effect duration written unconditionally to m_fDuration (+0x84).
 * - Global g_pAppManager (0x0076c924): accesses CWorldTimer* m_pWorldTimer at +0xD0.
 * 
 * Algorithm & Side Effects:
 * 1. Stores m_fDuration = fDuration.
 * 2. Checks sentinel fSeconds == +FLT_MAX: sets both m_nExpiryCalendarDay and m_nExpiryTimeOfDay to 0xFFFFFFFF (permanent/infinite) and returns.
 * 3. Checks sentinel fSeconds == -FLT_MAX: sets both expiry fields to 0xFFFFFFFE (special indefinite/paused sentinel) and returns.
 * 4. Otherwise converts fSeconds into relative calendar days via CWorldTimer::GetCalendarDayFromSeconds (0x004a5a00) and milliseconds via CWorldTimer::GetTimeOfDayFromSeconds (0x004a5a70).
 * 5. Queries current world time via CWorldTimer::GetWorldTime(&nCurrentDay, &nCurrentTime) (0x004a5b40) and adds (nAddDays, nAddTime + 1) via CWorldTimer::AddWorldTimes (0x004a58f0), writing directly to m_nExpiryCalendarDay and m_nExpiryTimeOfDay.
 * 
 * Codegen Notes:
 * - Because fSeconds is never address-taken, MSVC 7.1 caches it in edi across both Get*FromSeconds calls and coalesces the local uint32_t variables nCurrentTime and nCurrentDay onto the dead parameter stack slots [esp+0x10] and [esp+0x14], producing a zero-frame function with shrink-wrapped push ebx/edi and an exact 64/64 match.
 */

#include "je_common.h"

class CWorldTimer {
public:
    uint32_t GetCalendarDayFromSeconds(float fSeconds);
    uint32_t GetTimeOfDayFromSeconds(float fSeconds);
    void GetWorldTime(uint32_t* pnCalendarDay, uint32_t* pnTimeOfDay);
    void AddWorldTimes(
        uint32_t nCalendarDay1, uint32_t nTimeOfDay1,
        uint32_t nCalendarDay2, uint32_t nTimeOfDay2,
        uint32_t* pnResultCalendarDay, uint32_t* pnResultTimeOfDay
    );
};

class CAppManager {
public:
    uint8_t m_pad00[0xD0];
    CWorldTimer* m_pWorldTimer; // +0xD0
};

extern CAppManager* g_pAppManager;

class CGameEffect {
public:
    uint8_t m_pad00[0x7C];
    uint32_t m_nExpiryCalendarDay; // +0x7C
    uint32_t m_nExpiryTimeOfDay;   // +0x80
    float m_fDuration;             // +0x84

    void SetExpiryTime(float fSeconds, float fDuration);
};

void CGameEffect::SetExpiryTime(float fSeconds, float fDuration) {
    m_fDuration = fDuration;

    if (fSeconds == 3.402823466e+38f) {
        m_nExpiryCalendarDay = 0xFFFFFFFF;
        m_nExpiryTimeOfDay = 0xFFFFFFFF;
        return;
    }

    if (fSeconds == -3.402823466e+38f) {
        m_nExpiryCalendarDay = 0xFFFFFFFE;
        m_nExpiryTimeOfDay = 0xFFFFFFFE;
        return;
    }

    uint32_t nAddDays = g_pAppManager->m_pWorldTimer->GetCalendarDayFromSeconds(fSeconds);
    uint32_t nAddTime = g_pAppManager->m_pWorldTimer->GetTimeOfDayFromSeconds(fSeconds);
    uint32_t nCurrentDay;
    uint32_t nCurrentTime;
    g_pAppManager->m_pWorldTimer->GetWorldTime(&nCurrentDay, &nCurrentTime);
    g_pAppManager->m_pWorldTimer->AddWorldTimes(
        nCurrentDay, nCurrentTime, nAddDays, nAddTime + 1,
        &m_nExpiryCalendarDay, &m_nExpiryTimeOfDay
    );
}
