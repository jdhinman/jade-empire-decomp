// Function: je_render_004a5bf0
// Address:  0x004a5bf0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:55.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5bf0
/*
 * Notes:
 * CWorldTimer helper that materializes the cached world-time pair. If the cache-valid flag at +0x20 is already non-zero the function returns without work. Otherwise it converts the base day at +0x08 and base milliseconds at +0x0c through Convert (0x004a5880) into two locals, writes those locals to the cached day at +0x24 and cached milliseconds at +0x28, and sets the flag to 1. Later GetWorldTime calls can then return the cached pair without reconverting. The locals are ordered so the day out sits below the millisecond out on the stack, matching the lea/push order in the listing. The function does not return the cached values; callers that need them still invoke GetWorldTime. Mods that change base time must clear +0x20 or the stale cache remains visible. Re-entering while the flag is 1 is a no-op, so the cache is sticky until something else clears it.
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
    void CacheWorldTime();
};
void CWorldTimer::CacheWorldTime() {
    if (m_bCached == 0) {
        int nDay;
        int nMs;
        Convert(m_nBaseDay, m_nBaseMs, &nDay, &nMs);
        m_nCachedDay = nDay;
        m_nCachedMs = nMs;
        m_bCached = 1;
    }
}
