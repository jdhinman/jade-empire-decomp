// Function: je_res_00650a20
// Address:  0x00650a20 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:05:47.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650a20
/*
 * Notes:
 * CResGFF::AddLabel interns a 16-byte Aurora GFF field label into the resource's label table, returning an existing table index when present or appending a newly allocated slot otherwise.
 * 
 * Signature & Parameters:
 * - this (ECX): CResGFF* with m_nLabelGrowSize at +0x30 (exponential growth increment), m_pHeader at +0x40 (holding m_nLabelCount at header +0x1c), m_pLabelArray at +0x54 (contiguous array of 16-byte CResGFFLabel entries), and m_nLabelArraySize at +0x58 (allocated entry capacity).
 * - pLabel (esp+0x04): const char* NUL-terminated label name truncated/zero-padded to 16 bytes.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against uninitialized state: if m_pHeader or m_pLabelArray is null, returns 0xFFFFFFFF.
 * 2. Reads nLabelCount = m_pHeader->m_nLabelCount, zero-initializes a stack 16-byte CResGFFLabel via memset, and copies up to 16 bytes with strncpy.
 * 3. Scans backward from nLabelCount - 1 down to 0, comparing all four 32-bit words of the normalized label against m_pLabelArray[i - 1]; returns the matching index immediately on hit (favoring recently added labels).
 * 4. If nLabelCount >= m_nLabelArraySize, expands capacity by m_nLabelGrowSize, doubles m_nLabelGrowSize, allocates a new CResGFFLabel[] buffer via operator new[], copies existing entries via memcpy, releases the old buffer with delete[], and updates m_pLabelArray.
 * 5. Increments m_pHeader->m_nLabelCount, stores the 16-byte label at m_pLabelArray[nLabelCount], and returns nLabelCount.
 * 
 * Codegen Details:
 * Using memset(&label, 0, sizeof(label)) after loading nLabelCount emits four interleaved dword zero stores without triggering MSVC 7.1's global zero-register hoisting into esi, freeing esi for the third dword comparison in the reverse scan loop under /G7.
 */

#include <string.h>

union CResGFFLabel {
    char m_szLabel[16];
    unsigned long m_nWords[4];
};

struct CResGFFHeader {
    unsigned long m_nPad[7];
    unsigned long m_nLabelCount;
};

class CResGFF {
public:
    unsigned long m_nPad0[12];
    unsigned long m_nLabelGrowSize;
    unsigned long m_nPad34[3];
    CResGFFHeader* m_pHeader;
    unsigned long m_nPad44[4];
    CResGFFLabel* m_pLabelArray;
    unsigned long m_nLabelArraySize;

    unsigned long AddLabel(const char* pLabel);
};

unsigned long CResGFF::AddLabel(const char* pLabel) {
    if (m_pHeader == 0 || m_pLabelArray == 0) {
        return 0xFFFFFFFF;
    }

    unsigned long nLabelCount = m_pHeader->m_nLabelCount;

    CResGFFLabel label;
    memset(&label, 0, sizeof(label));
    strncpy(label.m_szLabel, pLabel, 16);

    for (unsigned long i = nLabelCount; i > 0; i--) {
        CResGFFLabel& cur = m_pLabelArray[i - 1];
        if (label.m_nWords[0] == cur.m_nWords[0] &&
            label.m_nWords[1] == cur.m_nWords[1] &&
            label.m_nWords[2] == cur.m_nWords[2] &&
            label.m_nWords[3] == cur.m_nWords[3]) {
            return i - 1;
        }
    }

    if (nLabelCount >= m_nLabelArraySize) {
        m_nLabelArraySize = nLabelCount + m_nLabelGrowSize;
        m_nLabelGrowSize *= 2;
        CResGFFLabel* pNewArray = new CResGFFLabel[m_nLabelArraySize];
        memcpy(pNewArray, m_pLabelArray, nLabelCount * sizeof(CResGFFLabel));
        delete[] m_pLabelArray;
        m_pLabelArray = pNewArray;
    }

    m_pHeader->m_nLabelCount = nLabelCount + 1;
    m_pLabelArray[nLabelCount] = label;
    return nLabelCount;
}
