// Function: je_crt_0057ecc0
// Address:  0x0057ecc0 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:02:35.986Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057ecc0
/*
 * Notes:
 * Searches a GUI panel's checked array of keyed region entries for a matching key ID and, when found, optionally copies its 16-byte bounding extent into an output pointer.
 * 
 * Subsystem & Role:
 * Part of the Aurora GUI hit-test/region lookup panel (`CGuiRegionLookupPanel::FindRegionBounds`). Scans a `CExoArrayList<SGuiRegionEntry*>` linearly, returning `1` on match (`0` otherwise) and populating `*pOutBounds` if non-NULL.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiRegionLookupPanel*` with `CExoArrayList<SGuiRegionEntry*> m_aRegions` at `+0x4b4` (`+0x4b4` count, `+0x4b8` capacity, `+0x4bc` data).
 * - Each `SGuiRegionEntry` has `int m_nKeyId` at `+0x00` and `SGuiExtent m_bounds` (16 bytes) at `+0x08`.
 * - `nKeyId` (`int`): target region key to find.
 * - `pOutBounds` (`SGuiExtent*`): optional output buffer receiving the matched entry's 16-byte extent.
 * 
 * Algorithm & Side Effects:
 * 1. Caches `nCount = m_aRegions.m_nCount` and loops `i = 0 .. nCount - 1`.
 * 2. Indexes `m_aRegions[i]` (with `exobase.h:0x72b` bounds assertion) and compares `m_nKeyId == nKeyId`.
 * 3. On the first match, sets `nFound = 1`, re-indexes `m_aRegions[i]` to copy the 16-byte `m_bounds` if `pOutBounds != NULL`, breaks out of the loop, and returns `1`.
 * 4. Returns `0` if the list is empty or no entry matches.
 * 
 * Edge Cases & Invariants:
 * - Passing `pOutBounds == NULL` acts as a pure existence query without dereferencing the output pointer.
 * 
 * Compiler Codegen:
 * MSVC 7.1 caches `nCount` in `edi`, keeps `nKeyId` in `ebp` across the loop, emits the second `exobase.h:0x72b` bounds check inside the `pOutBounds != NULL` copy block, and copies the 16-byte extent with four 32-bit `mov` pairs.
 */

struct CExoDebugAssert {
    void FailAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CExoDebugAssert* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct SGuiRegionEntry {
    int m_nKeyId;
    int m_nReserved;
    SGuiExtent m_bounds;
};

template <typename T>
struct CExoCheckedArray {
    int m_nCount;
    int m_nCapacity;
    T* m_pData;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->FailAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CGuiRegionLookupPanel {
public:
    unsigned char m_pad00[0x4b4];
    CExoCheckedArray<SGuiRegionEntry*> m_aRegions;

    int FindRegionBounds(int nKeyId, SGuiExtent* pOutBounds);
};

int CGuiRegionLookupPanel::FindRegionBounds(int nKeyId, SGuiExtent* pOutBounds) {
    int nFound = 0;
    int nCount = m_aRegions.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        if (m_aRegions[i]->m_nKeyId == nKeyId) {
            nFound = 1;
            if (pOutBounds) {
                *pOutBounds = m_aRegions[i]->m_bounds;
            }
            break;
        }
    }
    return nFound;
}
