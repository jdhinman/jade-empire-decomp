// Function: je_render_004a5cf0
// Address:  0x004a5cf0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:15.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5cf0
/*
 * Notes:
 * CWorldTimer helper that returns the current seconds field of world time, in the range 0..59. If the cache-valid flag at +0x20 equals 1, the cached millisecond value at +0x28 is used directly. Otherwise Convert (0x004a5880) fills a day local and a millisecond local from the base pair at +0x08/+0x0c, and only the millisecond local is kept. The millisecond count is treated as unsigned, divided by 1000 to whole seconds, then reduced modulo 60. The unsigned path is required: a signed millisecond field emits idiv and a different /1000 sequence. Callers that display a clock or stamp a timeout can use this instead of GetWorldTime when they only need the seconds component. Mods that change the millisecond scale must keep the 1000 and 60 divisors consistent with GetWorldMillis, which returns the leftover milliseconds of the same cached or converted value.
 */

#include "je_common.h"
struct CWorldTimer {
    char pad0[8];
    int m_nBaseDay;
    int m_nBaseMs;
    char pad1[0x10];
    int m_bCached;
    int m_nCachedDay;
    unsigned m_nCachedMs;
    void Convert(int nDay, int nMs, int* pDay, unsigned* pMs);
    int GetWorldSeconds();
};
int CWorldTimer::GetWorldSeconds() {
    unsigned nMs;
    if (m_bCached == 1) {
        nMs = m_nCachedMs;
    } else {
        int nDay;
        Convert(m_nBaseDay, m_nBaseMs, &nDay, &nMs);
    }
    return (nMs / 1000) % 60;
}
