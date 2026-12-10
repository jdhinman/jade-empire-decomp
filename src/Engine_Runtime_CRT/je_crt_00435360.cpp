// Function: je_crt_00435360
// Address:  0x00435360 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:09:59.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435360
/*
 * Notes:
 * CCategoryGrid::GetCellValue (VA 0x00435360, 123 B, Engine_Runtime_CRT.cpp / 2D category grid table lookup) validates a category index (0..5) and a 7-column 1-based linear cell index, asserts outer array bounds against exobase.h line 0x72b, and returns the integer value stored in the resolved item record (or 0 if out of range).
 * 
 * Parameters & Layout:
 * - this (ECX): CCategoryGrid* inheriting/embedding CExoArrayList<CCategoryRowArray>:
 *   - +0x00: m_nNum (int32 outer category count)
 *   - +0x04: m_nAlloc (int32 allocated capacity)
 *   - +0x08: m_pElements (CCategoryRowArray*, 12-byte stride; each entry stores inner m_nNum at +0x00)
 * - nCategory (int, [esp+0x4]): category index, valid range [0, 5].
 * - nCol (int, [esp+0x8]): zero-based column offset within a 7-column row.
 * - nRow (int, [esp+0xc]): zero-based row index (scaled by 7 via `nRow*8 - nRow`).
 * - Returns: integer value from *GetItemRecord(nCategory, nIndex)->GetValuePtr(), or 0 if out of bounds.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if nCategory < 0 || nCategory > 5.
 * 2. Computes nIndex = nRow * 7 + nCol + 1.
 * 3. Accesses (*this)[nCategory].m_nNum; because nCategory >= 0 is already proven, MSVC elides the lower-bound test and emits only `cmp esi, [edi]` before calling AssertFail (0x6531f0) on overflow.
 * 4. If nIndex < m_pElements[nCategory].m_nNum, calls GetItemRecord(nCategory, nIndex) (VA 0x00478740), invokes GetValuePtr() (VA 0x0040a8e0), and dereferences the returned int*; otherwise returns 0.
 * 
 * Modding & Codegen Notes:
 * The 6-category limit (0..5) and 7-column row stride are hard-coded constants. Using CExoArrayList operator[] reproduces both the elided `< 0` check and the 12-byte element indexing (`lea ecx, [esi+esi*2]`).
 */

struct CAssertHandler {
    void AssertFail(int nLine, const char* sFile, const char* sMsg);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;

struct CGridItemRecord {
    int* GetValuePtr();
};

struct CCategoryRowArray {
    int m_nNum;                       // +0x00
    int m_nAlloc;                     // +0x04
    void* m_pElements;                // +0x08 (12 bytes total)
};

class CCategoryGrid {
public:
    int m_nNum;                       // +0x00
    int m_nAlloc;                     // +0x04
    CCategoryRowArray* m_pElements;   // +0x08

    CGridItemRecord* GetItemRecord(int nCategory, int nIndex);
    int GetCellValue(int nCategory, int nCol, int nRow);
};

int CCategoryGrid::GetCellValue(int nCategory, int nCol, int nRow) {
    int nResult = 0;
    if (nCategory >= 0 && nCategory <= 5) {
        int nIndex = nRow * 7 + nCol + 1;
        if (nCategory >= m_nNum) {
            g_pApp->m_pAssert->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        if (nIndex < m_pElements[nCategory].m_nNum) {
            nResult = *GetItemRecord(nCategory, nIndex)->GetValuePtr();
        }
    }
    return nResult;
}
