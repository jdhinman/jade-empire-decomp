// Function: je_crt_004b9520
// Address:  0x004b9520 (149 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:24:22.475Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b9520
/*
 * Notes:
 * Subsystem: BioWare Aurora Engine Core Containers (`CExoArrayList<unsigned short>`, declared in `exobase.h`).
 * 
 * Role: `CExoArrayList<unsigned short>::Allocate(int nSize)` (`__thiscall`, 1 stack parameter) reallocates the backing buffer of a dynamic 16-bit unsigned integer array to hold `nSize` elements, preserving up to `min(m_nAllocated, m_nNum)` existing entries and releasing the prior buffer.
 * 
 * Parameters & Key Struct Offsets (`CExoArrayList<unsigned short>`):
 * - `this` (`ecx`, preserved in `esi`): Target array list instance.
 *   - `+0x0`: `int m_nNum` — active element count (unchanged by `Allocate`).
 *   - `+0x4`: `int m_nAllocated` — allocated element capacity, updated to `nSize`.
 *   - `+0x8`: `unsigned short* m_pElements` — heap-allocated backing array pointer.
 * - `nSize` (`[esp+0x10]`, cached in `edi`): Requested new capacity in elements.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `nSize > 0`; if `nSize <= 0`, logs an assertion via `g_pExoBase->m_pDebug->AssertFailure(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)` (`0x6531f0`).
 * 2. Saves the existing `m_pElements` pointer in `ebx`, stores `m_nAllocated = nSize`, and allocates `new unsigned short[nSize]` (`nSize * 2` bytes via `operator new` at `0x6b27aa`).
 * 3. If the allocation returns null, logs an assertion at `exobase.h` line `0x747`.
 * 4. Computes `nCopy = (m_nAllocated < m_nNum) ? m_nAllocated : m_nNum` and copies `nCopy` 16-bit elements from `pOldElements` into `m_pElements`.
 * 5. If `pOldElements` is non-null, frees it with `delete[] pOldElements` (`0x6b2306`).
 * 
 * Compiler Codegen Notes:
 * Using the ternary `(m_nAllocated < m_nNum) ? m_nAllocated : m_nNum` causes MSVC 7.1 `/O2` to load `m_nAllocated` (`[esi+0x4]`) into `eax` before `m_nNum` (`[esi]`) into `ecx`, matching the exact instruction sequence and 16-byte loop alignment (`lea esp, [esp+0x0]`).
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
            0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    T* pOldElements = m_pElements;
    m_nAllocated = nSize;
    m_pElements = new T[nSize];
    if (!m_pElements) {
        g_pExoBase->m_pDebug->AssertFailure(
            0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nAllocated < m_nNum) ? m_nAllocated : m_nNum;

    for (int i = 0; i < nCopy; ++i) {
        m_pElements[i] = pOldElements[i];
    }

    if (pOldElements) {
        delete[] pOldElements;
    }
}

template void CExoArrayList<unsigned short>::Allocate(int nSize);
