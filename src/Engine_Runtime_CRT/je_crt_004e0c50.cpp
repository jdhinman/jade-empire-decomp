// Function: je_crt_004e0c50
// Address:  0x004e0c50 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:24:39.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0c50
/*
 * Notes:
 * CEffectScheduler::UpdateEffectTimer evaluates whether an active game effect should be removed immediately or whether its periodic/temporary expiration timestamp has elapsed, rescheduling the next expiration timestamp when a periodic effect triggers.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CEffectScheduler*`, `ecx`): effect list owner exposing `IsEffectImmediate(CGameEffect*)` (`0x4dffe0`) and `RemoveEffectById(uint32_t, uint32_t, int32_t)` (`0x4e09c0`).
 * - `pEffect` (`CGameEffect*`, `[esp+0x4]`):
 *   - `+0x00` / `+0x04`: `uint32_t m_nIdLo`, `uint32_t m_nIdHi` (64-bit effect ID).
 *   - `+0x0a`: `uint16_t m_nDurationType : 3` bitfield compared against global duration-type constants `g_nDurationTypeTemp` (`0x6f5614`) and `g_nDurationTypePeriodic` (`0x6f561c`).
 *   - `+0xc8`: `float m_fDuration` (duration in seconds, read via `GetDuration()`).
 *   - `+0xec`: `int32_t m_bUseRealTime` (selects `g_pAppManager->m_pRealTimer` at `+0xd0` vs `m_pGameTimer` at `+0xcc`).
 * 
 * Algorithm and codegen notes:
 * - Initializes `int32_t bExpired = 0`. If `IsEffectImmediate(pEffect)` is true, removes the effect via `RemoveEffectById(m_nIdLo, m_nIdHi, 0)` and falls through to the shared `return bExpired` epilogue (`mov eax, ebx`).
 * - Otherwise, if `m_nDurationType` matches either temporary or periodic type, selects the appropriate `CWorldTimer`, fetches `(nCurDay, nCurTime)` and `(nExpDay, nExpTime)`, and sets `bExpired = (CompareWorldTime(...) == 1)` (`sub edi, 1; neg edi; sbb edi, edi; inc edi`).
 * - When expired, converts `pEffect->GetDuration()` to days and time-of-day via `SecondsToDays` and `SecondsToTimeOfDay` (returning `float` through a local `f` inside `GetDuration()` produces the exact 24-byte stack frame and redundant float spill slot at `-0x4`), adds the delta to `(nCurDay, nCurTime)`, and stores the updated expiration time with `SetExpireTime`.
 */

#include "je_common.h"

class CWorldTimer {
public:
    void GetWorldTime(uint32_t* pOutDay, uint32_t* pOutTime);
    int32_t CompareWorldTime(uint32_t nDayA, uint32_t nTimeA, uint32_t nDayB, uint32_t nTimeB);
    uint32_t SecondsToDays(float fSeconds);
    uint32_t SecondsToTimeOfDay(float fSeconds);
    void AddWorldTime(uint32_t nDayA, uint32_t nTimeA, uint32_t nAddDays, uint32_t nAddTime, uint32_t* pOutDay, uint32_t* pOutTime);
};

class CAppManager {
public:
    uint8_t m_pad00[0xcc];
    CWorldTimer* m_pGameTimer;
    CWorldTimer* m_pRealTimer;
};

extern CAppManager* g_pAppManager;
extern uint16_t g_nDurationTypeTemp;
extern uint16_t g_nDurationTypePeriodic;

class CGameEffect {
public:
    uint32_t m_nIdLo;
    uint32_t m_nIdHi;
    uint16_t m_nField08;
    uint16_t m_nDurationType : 3;
    uint16_t m_nOtherFlags : 13;
    uint8_t m_pad0C[0xbc];
    float m_fDuration;
    uint8_t m_padCC[0x20];
    int32_t m_bUseRealTime;

    float GetDuration() const { float f = m_fDuration; return f; }
    void GetExpireTime(uint32_t* pOutDay, uint32_t* pOutTime);
    void SetExpireTime(uint32_t nDay, uint32_t nTime);
};

class CEffectScheduler {
public:
    int32_t IsEffectImmediate(CGameEffect* pEffect);
    void RemoveEffectById(uint32_t nIdLo, uint32_t nIdHi, int32_t bFlag);
    int32_t UpdateEffectTimer(CGameEffect* pEffect);
};

int32_t CEffectScheduler::UpdateEffectTimer(CGameEffect* pEffect) {
    int32_t bExpired = 0;
    if (IsEffectImmediate(pEffect)) {
        RemoveEffectById(pEffect->m_nIdLo, pEffect->m_nIdHi, 0);
    } else if (pEffect->m_nDurationType == g_nDurationTypeTemp || pEffect->m_nDurationType == g_nDurationTypePeriodic) {
        CWorldTimer* pTimer;
        if (pEffect->m_bUseRealTime) {
            pTimer = g_pAppManager->m_pRealTimer;
        } else {
            pTimer = g_pAppManager->m_pGameTimer;
        }

        uint32_t nCurDay = 0;
        uint32_t nCurTime = 0;
        uint32_t nExpDay = 0;
        uint32_t nExpTime = 0;
        pTimer->GetWorldTime(&nCurDay, &nCurTime);
        pEffect->GetExpireTime(&nExpDay, &nExpTime);

        bExpired = (pTimer->CompareWorldTime(nCurDay, nCurTime, nExpDay, nExpTime) == 1);
        if (bExpired) {
            uint32_t nNewDay = 0;
            uint32_t nNewTime = 0;
            uint32_t nAddDays = pTimer->SecondsToDays(pEffect->GetDuration());
            uint32_t nAddTime = pTimer->SecondsToTimeOfDay(pEffect->GetDuration());
            pTimer->AddWorldTime(nCurDay, nCurTime, nAddDays, nAddTime, &nNewDay, &nNewTime);
            pEffect->SetExpireTime(nNewDay, nNewTime);
        }
    }

    return bExpired;
}
