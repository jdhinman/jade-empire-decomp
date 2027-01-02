// Function: je_crt_0045a1d0
// Address:  0x0045a1d0 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:48:48.097Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045a1d0
/*
 * Notes:
 * Two-argument cdecl comparator taking pointers to entry pointers, the shape used by qsort-style sorts. Entries whose bit 0 at +0x38 differ are ordered by that bit: the entry with the bit set returns 1, otherwise -1. Entries with equal bits are ordered by the unsigned dword pair at +0x40 (low) and +0x44 (high), larger first. When the first key is not larger, only the high dwords are tested again: different high dwords return 1 and equal high dwords return 0. So two entries whose high dwords match return 0 when the first low dword is smaller, which makes the comparator asymmetric for that case. The names FileEntry, m_bDirectory and FileTime are inferred from the layout and are not recovered symbols.
 */

struct FileTime {
    unsigned int dwLow;
    unsigned int dwHigh;
};

struct FileEntry {
    unsigned char m_pad00[0x38];
    unsigned char m_bDirectory : 1;
    unsigned char m_pad39[7];
    FileTime m_time;
};

int CompareFileEntries(const FileEntry** ppFirst, const FileEntry** ppSecond) {
    const FileEntry* pFirst = *ppFirst;
    const FileEntry* pSecond = *ppSecond;

    if (pFirst->m_bDirectory == pSecond->m_bDirectory) {
        int nResult = 0;
        if (pFirst->m_time.dwHigh > pSecond->m_time.dwHigh ||
            (pFirst->m_time.dwHigh == pSecond->m_time.dwHigh &&
             pFirst->m_time.dwLow > pSecond->m_time.dwLow)) {
            nResult = -1;
        } else if (pFirst->m_time.dwHigh != pSecond->m_time.dwHigh) {
            nResult = 1;
        }
        return nResult;
    }
    return pFirst->m_bDirectory ? 1 : -1;
}
