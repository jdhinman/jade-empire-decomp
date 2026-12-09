// Function: je_crt_0066a8b0
// Address:  0x0066a8b0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:56:54.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066a8b0
/*
 * Notes:
 * Allocates or resizes the backing element array of a `CExoArrayList<T*>` (`..\commoninclude\exobase.h`, `CExoArrayList::Allocate`), copying existing elements up to `min(m_nArraySize, m_nNum)` and freeing the old buffer. Called from array growth paths across audio and core containers (0x00653380, 0x0066bf70, 0x0066bfd0, 0x00679620, 0x0067c000).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CExoArrayList<void*>`.
 *   - `+0x00`: `int m_nNum` (active element count).
 *   - `+0x04`: `int m_nArraySize` (allocated slot capacity).
 *   - `+0x08`: `void** m_pElements` (heap-allocated pointer array).
 * - `nSize`: `int` requested capacity (must be `> 0`).
 * 
 * Algorithm and edge cases:
 * - Asserts `nSize > 0` via `g_pExoBaseApp->m_pLogger->AssertFail(1858, "..\\commoninclude\\exobase.h", 0)` (0x006531f0, line `0x742`).
 * - Saves `pOld = m_pElements`, sets `m_nArraySize = nSize`, allocates `new void*[nSize]` (0x006b27aa), and asserts non-null via `AssertFail(1863, ...)` (line `0x747`).
 * - Copies `nCopy = min(m_nArraySize, m_nNum)` elements from `pOld` into `m_pElements`.
 * - Frees `pOld` via `delete[]` (0x006b2306) if non-null.
 * 
 * Compiler codegen notes:
 * - Computing `nCopy = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum` reloads both fields after the assertion call and produces the exact `cmp eax, ecx; jge; mov ecx, eax` branchless-min sequence, with zero local stack frame.
 */

struct CExoAssertLogger {
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBaseApp {
    unsigned char m_pad00[0x8];
    CExoAssertLogger* m_pLogger;
};

extern CExoBaseApp* g_pExoBaseApp;

template <typename T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    void Allocate(int nSize);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBaseApp->m_pLogger->AssertFail(1858, "..\\commoninclude\\exobase.h", 0);
    }

    T* pOld = m_pElements;
    m_nArraySize = nSize;
    m_pElements = new T[nSize];
    if (!m_pElements) {
        g_pExoBaseApp->m_pLogger->AssertFail(1863, "..\\commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopy; ++i) {
        m_pElements[i] = pOld[i];
    }

    if (pOld) {
        delete[] pOld;
    }
}

template void CExoArrayList<void*>::Allocate(int nSize);
