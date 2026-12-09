// Function: je_crt_004dffe0
// Address:  0x004dffe0 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:27:11.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004dffe0
/*
 * Notes:
 * Subsystem: World Timer / Timed Effect Duration Expiration (`CWorldTimer`, `CTimedEffect`).
 * 
 * Role: `CEffectTimerHelper::HasDurationExpired(CTimedEffect* pEffect)` (`__thiscall`, 1 stack parameter, `this` unused) determines whether a finite-duration timed effect has passed its scheduled duration expiration timestamp.
 * 
 * Parameters & Key Struct Offsets:
 * - `pEffect` (`[esp+0x18]` after `sub esp, 0xc` and two pushes, cached in `edi`): Timed effect instance.
 *   - `+0x0c`: `unsigned int m_nDuration` — duration field; sentinel value `0xbf800000` (IEEE 754 bit pattern for `-1.0f`) marks an infinite/permanent effect that never expires.
 *   - `+0x10` / `+0x14`: Duration expiration calendar day and time-of-day retrieved via `CTimedEffect::GetDurationExpireTime(unsigned int*, unsigned int*)` (`0x50faa0`).
 *   - `+0xec`: `int m_bUseGameTimer` — selects `g_pApp->m_pGameTimer` (`+0xd0`) when non-zero or `g_pApp->m_pRealTimer` (`+0xcc`) when zero.
 * - `g_pApp` (`0x76c924`): Global application singleton holding both `CWorldTimer*` instances.
 * 
 * Algorithm & Side Effects:
 * 1. Sets `bExpired = 0` (`ebx`). Checks `pEffect->m_nDuration != 0xbf800000`; if equal (permanent effect), skips all timer calls and returns `0`.
 * 2. Zero-initializes four local `unsigned int` variables (`nCurrentDay`, `nCurrentTime`, `nExpireDay`, `nExpireTime`), selects the timer (`esi`), calls `pTimer->GetWorldTime` (`0x4a5b40`) and `pEffect->GetDurationExpireTime` (`0x50faa0`), then evaluates `pTimer->CompareWorldTime(...) == 1` (`0x4a5940`).
 * 3. Returns `1` if current world time exceeds the expiration timestamp, otherwise `0`.
 * 
 * Compiler Codegen Notes:
 * Because `pEffect` is held in `edi` and never reloaded from its parameter slot, MSVC 7.1 `/O2` reuses the dead parameter slot (`[esp+0x1c]` after shrink-wrapped `push esi`) for `nExpireTime`, shrinking the local stack frame from `0x10` to `0xc` bytes.
 */

struct CWorldTimer {
    void GetWorldTime(unsigned int* pnDay, unsigned int* pnTimeOfDay);
    int CompareWorldTime(unsigned int nDay1, unsigned int nTime1, unsigned int nDay2, unsigned int nTime2);
};

struct CClientApp {
    unsigned char m_pad00[0xcc];
    CWorldTimer* m_pRealTimer;
    CWorldTimer* m_pGameTimer;
};

extern CClientApp* g_pApp;

struct CTimedEffect {
    unsigned char m_pad00[0xc];
    unsigned int m_nDuration;
    unsigned char m_pad10[0xdc];
    int m_bUseGameTimer;

    void GetDurationExpireTime(unsigned int* pnDay, unsigned int* pnTimeOfDay);
};

class CEffectTimerHelper {
public:
    int HasDurationExpired(CTimedEffect* pEffect);
};

int CEffectTimerHelper::HasDurationExpired(CTimedEffect* pEffect) {
    int bExpired = 0;
    if (pEffect->m_nDuration != 0xbf800000) {
        unsigned int nCurrentDay = 0;
        unsigned int nCurrentTime = 0;
        unsigned int nExpireDay = 0;
        unsigned int nExpireTime = 0;

        CWorldTimer* pTimer;
        if (pEffect->m_bUseGameTimer) {
            pTimer = g_pApp->m_pGameTimer;
        } else {
            pTimer = g_pApp->m_pRealTimer;
        }

        pTimer->GetWorldTime(&nCurrentDay, &nCurrentTime);
        pEffect->GetDurationExpireTime(&nExpireDay, &nExpireTime);

        if (pTimer->CompareWorldTime(nCurrentDay, nCurrentTime, nExpireDay, nExpireTime) == 1) {
            bExpired = 1;
        }
    }
    return bExpired;
}
