// Function: je_crt_004dff40
// Address:  0x004dff40 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:26:31.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004dff40
/*
 * Notes:
 * Subsystem: World Timer / Timed Effect Expiration (`CWorldTimer`, `CTimedEffect`).
 * 
 * Role: `CEffectTimerHelper::HasEffectExpired(CTimedEffect* pEffect)` (`__thiscall`, 1 stack parameter, `this` unused) checks whether a timed effect's expiration timestamp has passed relative to either the game world timer or the real-time world timer.
 * 
 * Parameters & Key Struct Offsets:
 * - `pEffect` (`[esp+0x20]`, cached in `edi`): Timed effect object.
 *   - `+0xe4` / `+0xe8`: Expiration calendar day and time-of-day read via `CTimedEffect::GetExpireTime(unsigned int*, unsigned int*)` (`0x50fc20`).
 *   - `+0xec`: `int m_bUseGameTimer` — non-zero selects `g_pApp->m_pGameTimer` (`+0xd0`), zero selects `g_pApp->m_pRealTimer` (`+0xcc`).
 * - `g_pApp` (`0x76c924`): Global application instance holding both `CWorldTimer*` instances at `+0xcc` and `+0xd0`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `bExpired = 0` (`ebx`) and four zeroed stack locals (`nCurrentDay`, `nCurrentTime`, `nExpireDay`, `nExpireTime` in a 0x10-byte local frame).
 * 2. Selects the appropriate `CWorldTimer*` (`esi`) based on `pEffect->m_bUseGameTimer`.
 * 3. Queries current world time via `pTimer->GetWorldTime(&nCurrentDay, &nCurrentTime)` (`0x4a5b40`) and the effect's expiration time via `pEffect->GetExpireTime(&nExpireDay, &nExpireTime)` (`0x50fc20`).
 * 4. Calls `pTimer->CompareWorldTime(nCurrentDay, nCurrentTime, nExpireDay, nExpireTime)` (`0x4a5940`); sets `bExpired = 1` if it returns `1` (current time strictly greater than expiration time) and returns `bExpired`.
 * 
 * Compiler Codegen Notes:
 * Declaring `bExpired = 0` alongside the four zero-initialized `unsigned int` locals causes MSVC 7.1 `/O2` to allocate `bExpired` in `ebx` (`xor ebx, ebx`), zero the four stack slots in descending address order (`esp+0x18..0xc`), and emit `cmp eax, 1; mov eax, 1; je ...; mov eax, ebx` at the epilogue.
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
    unsigned char m_pad00[0xec];
    int m_bUseGameTimer;

    void GetExpireTime(unsigned int* pnDay, unsigned int* pnTimeOfDay);
};

class CEffectTimerHelper {
public:
    int HasEffectExpired(CTimedEffect* pEffect);
};

int CEffectTimerHelper::HasEffectExpired(CTimedEffect* pEffect) {
    int bExpired = 0;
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
    pEffect->GetExpireTime(&nExpireDay, &nExpireTime);

    if (pTimer->CompareWorldTime(nCurrentDay, nCurrentTime, nExpireDay, nExpireTime) == 1) {
        bExpired = 1;
    }

    return bExpired;
}
