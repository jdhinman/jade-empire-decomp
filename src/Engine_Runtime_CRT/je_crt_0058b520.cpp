// Function: je_crt_0058b520
// Address:  0x0058b520 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:13:04.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058b520
/*
 * Notes:
 * Subsystem: World Timer / Timed Effect Expiration Calculation (`CTimedEffect`, `CWorldTimer`).
 * 
 * Role: `CTimedEffect::ComputeExpiration()` (`__thiscall`, 0 stack parameters) converts the effect's float duration (`m_fDuration`) into calendar days and time-of-day milliseconds, adds them to the current real-time world clock, and stores the resulting expiration timestamp onto the effect.
 * 
 * Parameters & Key Struct Offsets (`CTimedEffect`):
 * - `this` (`ecx`, preserved in `edi`): Timed effect instance.
 *   - `+0x0c`: `float m_fDuration` (read through inline `GetDuration()`).
 *   - `+0x10`: `unsigned int m_nExpireDay` — written with the computed expiration calendar day.
 *   - `+0x14`: `unsigned int m_nExpireTime` — written with the computed expiration time-of-day.
 * - `g_pApp` (`0x76c924`) -> `m_pRealTimer` (`+0xcc`, cached in `esi`): `CWorldTimer*` (`GetWorldTime` at `0x4a5b40`, `GetCalendarDayFromSeconds` at `0x4a5a00`, `GetTimeOfDayFromSeconds` at `0x4a5a70`, `AddWorldTime` at `0x4a58f0`).
 * 
 * Algorithm & Side Effects:
 * 1. Reads `pTimer = g_pApp->m_pRealTimer`; returns immediately if null.
 * 2. Queries `(nCurDay, nCurTime)` via `pTimer->GetWorldTime(&nCurDay, &nCurTime)`.
 * 3. Converts `GetDuration()` to `(nAddDay, nAddTime)` via `GetCalendarDayFromSeconds` and `GetTimeOfDayFromSeconds`.
 * 4. Sums `(nCurDay, nCurTime) + (nAddDay, nAddTime)` via `AddWorldTime(..., &nExpDay, &nExpTime)` and stores `m_nExpireDay = nExpDay`, `m_nExpireTime = nExpTime`.
 * 
 * Compiler Codegen Notes:
 * Inlining `float GetDuration() { return m_fDuration; }` causes MSVC 7.1 `/O2` to allocate a 5th 4-byte return-temporary slot in the `0x14`-byte frame (`[esp+0x24]`) and emit the exact `mov ecx, eax; push ecx; mov [esp+0x24], eax` sequence before both duration conversion calls.
 */

struct CWorldTimer {
    void GetWorldTime(unsigned int* pnDay, unsigned int* pnTimeOfDay);
    unsigned int GetCalendarDayFromSeconds(float fSeconds);
    unsigned int GetTimeOfDayFromSeconds(float fSeconds);
    void AddWorldTime(unsigned int nCurDay, unsigned int nCurTime,
                      unsigned int nAddDay, unsigned int nAddTime,
                      unsigned int* pnOutDay, unsigned int* pnOutTime);
};

struct CClientApp {
    unsigned char m_pad00[0xcc];
    CWorldTimer* m_pRealTimer;
};

extern CClientApp* g_pApp;

class CTimedEffect {
public:
    unsigned char m_pad00[0xc];
    float m_fDuration;
    unsigned int m_nExpireDay;
    unsigned int m_nExpireTime;

    float GetDuration() { return m_fDuration; }
    void ComputeExpiration();
};

void CTimedEffect::ComputeExpiration() {
    CWorldTimer* pTimer = g_pApp->m_pRealTimer;
    if (pTimer) {
        unsigned int nCurDay = 0;
        unsigned int nCurTime = 0;
        pTimer->GetWorldTime(&nCurDay, &nCurTime);

        unsigned int nAddDay = pTimer->GetCalendarDayFromSeconds(GetDuration());
        unsigned int nAddTime = pTimer->GetTimeOfDayFromSeconds(GetDuration());

        unsigned int nExpDay = 0;
        unsigned int nExpTime = 0;
        pTimer->AddWorldTime(nCurDay, nCurTime, nAddDay, nAddTime, &nExpDay, &nExpTime);

        m_nExpireDay = nExpDay;
        m_nExpireTime = nExpTime;
    }
}
