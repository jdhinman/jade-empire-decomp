// Function: je_crt_0057b760
// Address:  0x0057b760 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:42:41.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b760
/*
 * Notes:
 * Inserts a `CExoString` at a specified index in a `CExoArrayList<CExoString>` (`../commoninclude\exobase.h`), asserting index validity before and after shifting trailing elements upward.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CExoArrayList<CExoString>` (here `CExoStringArray`).
 *   - `+0x00`: `int m_nNum` (current element count).
 *   - `+0x04`: `int m_nArraySize` (allocated capacity).
 *   - `+0x08`: `CExoString* m_pElements` (contiguous array of 12-byte `CExoString` elements).
 * - `sElem`: `const CExoString&` element to insert.
 * - `nIndex`: `int` insertion index (`0 <= nIndex <= m_nNum`).
 * 
 * Algorithm and edge cases:
 * - Checks `nIndex < 0 || nIndex >= m_nNum + 1`; on failure calls `g_pExoBaseApp->m_pLogger->AssertFail(2104, "../commoninclude\\exobase.h", 0)` (0x006531f0, line `0x838`).
 * - Captures `i = m_nNum` before appending `sElem` via `Add(sElem)` (0x00478f30), which grows capacity if needed and increments `m_nNum`.
 * - Shifts elements upward while `i > nIndex` via `m_pElements[i] = m_pElements[i - 1]` (`CExoString::operator=` at 0x00653700).
 * - Verifies post-condition `i == nIndex` (asserting at line 2112 / `0x840` on mismatch) and assigns `m_pElements[nIndex] = sElem`.
 * 
 * Compiler codegen notes:
 * - MSVC 7.1 strength-reduces the backward shift loop into a byte-offset stride (`sub esi, 0xc`) and a countdown register `edi = oldNum - nIndex`, updating `ebp -= edi` before entering the loop so `cmp ebp, esi` after the loop checks the post-condition with zero local stack frame.
 */

struct CExoAssertLogger {
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBaseApp {
    unsigned char m_pad00[0x8];
    CExoAssertLogger* m_pLogger;
};

extern CExoBaseApp* g_pExoBaseApp;

class CExoString {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;

    CExoString& operator=(const CExoString& sOther);
};

class CExoStringArray {
public:
    int m_nNum;
    int m_nArraySize;
    CExoString* m_pElements;

    void Add(const CExoString& sElem);
    void Insert(const CExoString& sElem, int nIndex);
};

void CExoStringArray::Insert(const CExoString& sElem, int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum + 1) {
        g_pExoBaseApp->m_pLogger->AssertFail(2104, "../commoninclude\\exobase.h", 0);
    }

    int i = m_nNum;
    Add(sElem);
    for (; i > nIndex; --i) {
        m_pElements[i] = m_pElements[i - 1];
    }

    if (i != nIndex) {
        g_pExoBaseApp->m_pLogger->AssertFail(2112, "../commoninclude\\exobase.h", 0);
    }

    m_pElements[nIndex] = sElem;
}
