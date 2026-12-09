// Function: je_crt_00514680
// Address:  0x00514680 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:49:52.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00514680
/*
 * Notes:
 * Subsystem: BioWare Aurora Engine Core Containers (`CExoArrayList<int>`, `exobase.h`).
 * 
 * Role: `CExoArrayList<int>::Allocate(int nSize)` (`__thiscall`, 1 stack parameter) reallocates a dynamic 32-bit element array to capacity `nSize`, copying up to `min(m_nAllocated, m_nNum)` existing entries and freeing the prior buffer.
 * 
 * Parameters & Key Struct Offsets (`CExoArrayList<int>`):
 * - `this` (`ecx`, preserved in `esi`): Target dynamic array instance.
 *   - `+0x0`: `int m_nNum` — active element count (preserved).
 *   - `+0x4`: `int m_nAllocated` — allocated element capacity, updated to `nSize`.
 *   - `+0x8`: `int* m_pElements` — heap-allocated backing array pointer.
 * - `nSize` (`[esp+0x10]`, cached in `edi`): New element capacity.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `nSize > 0`; if `nSize <= 0`, logs an assertion via `g_pExoBase->m_pDebug->AssertFailure(0x742, "../commoninclude\\exobase.h", 0)` (`0x6531f0`).
 * 2. Saves the previous `m_pElements` pointer in `ebx`, writes `m_nAllocated = nSize`, and allocates `new int[nSize]` (`lea ecx, [edi*4+0x0]`, calling `operator new` at `0x6b27aa`).
 * 3. If the allocation returns null, logs an assertion at `exobase.h` line `0x747`.
 * 4. Computes `nCopy = (m_nAllocated < m_nNum) ? m_nAllocated : m_nNum` and copies `nCopy` 32-bit elements from `pOldElements` into `m_pElements`.
 * 5. Frees `pOldElements` via `delete[]` (`0x6b2306`) when non-null.
 * 
 * Compiler Codegen Notes:
 * Using the ternary `(m_nAllocated < m_nNum) ? m_nAllocated : m_nNum` ensures MSVC 7.1 `/O2` loads `m_nAllocated` (`[esi+0x4]`) before `m_nNum` (`[esi]`), emits `lea ecx, [edi*4+0x0]`, and 16-byte aligns the copy loop with `lea ecx, [ecx+0x0]`.
 */

struct CExoDebug {
    void AssertFailure(int nLine, const char* szFile, int bFatal);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);
};

template <typename T>
void CExoArrayList<T>::Allocate(int nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->AssertFailure(
            0x742, "../commoninclude\\exobase.h", 0);
    }

    T* pOldElements = m_pElements;
    m_nAllocated = nSize;
    m_pElements = new T[nSize];
    if (!m_pElements) {
        g_pExoBase->m_pDebug->AssertFailure(
            0x747, "../commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nAllocated < m_nNum) ? m_nAllocated : m_nNum;
    for (int i = 0; i < nCopy; ++i) {
        m_pElements[i] = pOldElements[i];
    }

    if (pOldElements) {
        delete[] pOldElements;
    }
}

template void CExoArrayList<int>::Allocate(int nSize);
