// Function: je_crt_00518ad0
// Address:  0x00518ad0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:08:50.718Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518ad0
/*
 * Notes:
 * CResCache payload getter at 0x00518AD0. this is ECX. Offset +0x28 holds an optional primary resource pointer and +0x2C holds the fallback used when the primary is null. The function returns the selected pointer advanced by 4 bytes, which skips a header dword and yields the payload address. There is no null check on the fallback: a cache with both pointers null returns 4. Callers must treat the result as an interior pointer, not as the allocation base. Modders who relocate the header must keep the +4 bias, and anyone who clears the primary pointer must ensure the fallback is valid before this getter runs.
 */

struct CResCache {
    char m_pad[0x28];
    char* m_pPrimary;
    char* m_pFallback;
    char* GetPayload();
};
char* CResCache::GetPayload() {
    if (m_pPrimary)
        return m_pPrimary + 4;
    return m_pFallback + 4;
}
