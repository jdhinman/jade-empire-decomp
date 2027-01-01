// Function: je_render_004a5b40
// Address:  0x004a5b40 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:52.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5b40
/*
 * Notes:
 * CWorldTimer::GetWorldTime writes the current calendar day and millisecond-of-day through two caller out-pointers. The timer keeps a base day at +0x08 and base milliseconds at +0x0c, plus a cache-valid flag at +0x20 and cached outputs at +0x24/+0x28. When the flag equals 1 the cached pair is copied out with no conversion. Otherwise the base pair is passed to Convert (0x004a5880) together with the two out-pointers. The base values are snapshotted into registers before the flag test, matching the original load order. Callers in AI, game logic, and animation use this to stamp expiry times and cooldowns. Neither out-pointer is null-checked. Mods that freeze world time can set the cache flag and cached fields; mods that advance time must either clear the flag or update the cached pair, because a stale cache is returned verbatim.
 */

#include "je_common.h"

struct CWorldTimer {
    char pad0[8];
    int m_nBaseDay;
    int m_nBaseMs;
    char pad1[0x10];
    int m_bCached;
    int m_nCachedDay;
    int m_nCachedMs;
    void Convert(int nDay, int nMs, int* pDay, int* pMs);
    void GetWorldTime(int* pDay, int* pMs);
};
void CWorldTimer::GetWorldTime(int* pDay, int* pMs) {
    int nDay = m_nBaseDay;
    int nMs = m_nBaseMs;
    if (m_bCached == 1) {
        *pDay = m_nCachedDay;
        *pMs = m_nCachedMs;
    } else {
        Convert(nDay, nMs, pDay, pMs);
    }
}
