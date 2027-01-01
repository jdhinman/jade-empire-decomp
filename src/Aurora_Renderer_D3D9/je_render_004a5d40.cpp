// Function: je_render_004a5d40
// Address:  0x004a5d40 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:16.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a5d40
/*
 * Notes:
 * CWorldTimer helper that returns the millisecond remainder of world time, 0..999. When the cache flag at +0x20 is 1 it reads the cached milliseconds at +0x28; otherwise it converts the base day and base milliseconds through 0x004a5880 and uses the converted millisecond out-parameter. The value is reduced modulo 1000 with unsigned division. This is the companion of GetWorldSeconds: seconds uses (ms/1000)%60 while this function returns ms%1000. Both share the same cache and convert paths, so a stale cache affects them together. The unsigned type is part of the matching contract; a signed field changes the divide sequence. Mods that freeze or scale world time should update or invalidate the cache flag at +0x20, because a valid cache bypasses Convert entirely and this helper will keep returning the frozen remainder.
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
    int GetWorldMillis();
};
int CWorldTimer::GetWorldMillis() {
    unsigned nMs;
    if (m_bCached == 1) {
        nMs = m_nCachedMs;
    } else {
        int nDay;
        Convert(m_nBaseDay, m_nBaseMs, &nDay, &nMs);
    }
    return nMs % 1000;
}
