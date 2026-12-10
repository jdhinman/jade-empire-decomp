// Function: je_game_0050fac0
// Address:  0x0050fac0 (274 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:37:19.279Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fac0
/*
 * Notes:
 * CTimedActionEffect::ExtendDuration extends an active timed effect's remaining duration by `fAdditionalSeconds` (`ret 0x8`), clamping the combined total to either 5.0 seconds (`bShortCap != 0`) or 20.0 seconds, and recomputing its world-calendar expiration timestamp (`m_fDuration` at `+0x0c`, `m_nExpireDay` at `+0x10`, `m_nExpireTimeOfDay` at `+0x14`).
 * 
 * After caching `nExpireTime = m_nExpireTimeOfDay`, it selects either `g_pAppManager->m_pAlternateTimer` (`+0xd0`) or `m_pPrimaryTimer` (`+0xcc`) depending on `m_bUseAlternateTimer` (`+0xec`). It queries current world time `(nCurDay, nCurTime)` via `CWorldTimer::GetWorldTime` (0x004a5b40), adds the unsigned remaining milliseconds `(float)(nExpireTime - nCurTime) / (float)g_nMillisecondsPerSecond` (global `uint32_t` at 0x006ec8a0, value 1000) to `fAdditionalSeconds`, and clamps the result with `if (bShortCap && fAdditionalSeconds > 5.0f) fAdditionalSeconds = 5.0f; else if (fAdditionalSeconds > 20.0f) fAdditionalSeconds = 20.0f;`.
 * 
 * Finally, it converts the clamped duration into `(nAddDays, nAddTime)` via `GetWorldTimeCalendarDayFromSeconds` (0x004a5a00) and `GetWorldTimeTimeOfDayFromSeconds` (0x004a5a70), adds them to `(nCurDay, nCurTime)` via `AddWorldTimes` (0x004a58f0), and stores the new duration and expiration pair back onto `this`. Under MSVC 7.1 `/O2`, hoisting `nExpireTime` before the timer branch places it in `ebx` and zero in `ebp`, reproducing both unsigned `uint32 -> float` conversions (`+4294967296.0f`) and all 87 instructions identically.
 */

#include "je_common.h"

class CWorldTimer {
public:
    void GetWorldTime(uint32_t* pDay, uint32_t* pTimeOfDay);
    uint32_t GetWorldTimeCalendarDayFromSeconds(float fSeconds);
    uint32_t GetWorldTimeTimeOfDayFromSeconds(float fSeconds);
    void AddWorldTimes(uint32_t nDayA, uint32_t nTimeA,
                       uint32_t nDayB, uint32_t nTimeB,
                       uint32_t* pOutDay, uint32_t* pOutTime);
};

struct CAppManager {
    uint8_t m_pad00[0xCC];
    CWorldTimer* m_pPrimaryTimer;
    CWorldTimer* m_pAlternateTimer;
};

extern CAppManager* g_pAppManager;
extern uint32_t g_nMillisecondsPerSecond;

class CTimedActionEffect {
public:
    uint8_t m_pad00[0x0C];
    float m_fDuration;
    uint32_t m_nExpireDay;
    uint32_t m_nExpireTimeOfDay;
    uint8_t m_pad18[0xD4];
    int32_t m_bUseAlternateTimer;

    void ExtendDuration(float fAdditionalSeconds, int32_t bShortCap);
};

void CTimedActionEffect::ExtendDuration(float fAdditionalSeconds, int32_t bShortCap) {
    uint32_t nExpireTime = m_nExpireTimeOfDay;
    CWorldTimer* pTimer;
    if (m_bUseAlternateTimer) {
        pTimer = g_pAppManager->m_pAlternateTimer;
    } else {
        pTimer = g_pAppManager->m_pPrimaryTimer;
    }

    uint32_t nCurDay = 0;
    uint32_t nCurTime = 0;
    pTimer->GetWorldTime(&nCurDay, &nCurTime);

    fAdditionalSeconds += (float)(nExpireTime - nCurTime) / (float)g_nMillisecondsPerSecond;

    if (bShortCap && fAdditionalSeconds > 5.0f) {
        fAdditionalSeconds = 5.0f;
    } else if (fAdditionalSeconds > 20.0f) {
        fAdditionalSeconds = 20.0f;
    }

    uint32_t nAddDays = pTimer->GetWorldTimeCalendarDayFromSeconds(fAdditionalSeconds);
    uint32_t nAddTime = pTimer->GetWorldTimeTimeOfDayFromSeconds(fAdditionalSeconds);

    uint32_t nOutDay = 0;
    uint32_t nOutTime = 0;
    pTimer->AddWorldTimes(nCurDay, nCurTime, nAddDays, nAddTime, &nOutDay, &nOutTime);

    m_fDuration = fAdditionalSeconds;
    m_nExpireDay = nOutDay;
    m_nExpireTimeOfDay = nOutTime;
}
