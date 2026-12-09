// Function: je_crt_00539bd0
// Address:  0x00539bd0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:02:29.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00539bd0
/*
 * Notes:
 * Role / Subsystem:
 * `CExoArrayListGuiEntry24::Allocate` is a template instantiation of `CExoArrayList<T>::Allocate(int32_t nSize)` (from `../commoninclude\exobase.h`) for a 24-byte GUI entry struct (`SGuiEntry24`) whose default constructor zero-initializes its first four 32-bit fields while leaving the trailing two fields uninitialized. Called from `0x0053AC50`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CExoArrayListGuiEntry24` (`+0x00` `int32_t m_nNumElements`, `+0x04` `int32_t m_nArraySize`, `+0x08` `SGuiEntry24* m_pElements`).
 * - `nSize` (`[esp+0x4]`, `ret 0x4`): requested element capacity (must be `> 0`).
 * - Global `g_pExoBase` (`0x0076C588`): engine singleton providing `m_pDebug` at `+0x08` for `CExoDebug::Assert` (`0x006531F0`).
 * - `SGuiEntry24` (`0x18` = 24 bytes): six `uint32_t` fields (`+0x00..+0x14`), with a trivial destructor and a default constructor clearing `+0x0C`, `+0x08`, `+0x04`, `+0x00` to `0`.
 * 
 * Algorithm & Edge Cases:
 * Asserts `nSize > 0` (`exobase.h:0x742`), saves `pOld = m_pElements`, updates `m_nArraySize = nSize`, and allocates `new SGuiEntry24[nSize]` (`0x006B27AA`), asserting non-null (`exobase.h:0x747`). Copies `min(m_nArraySize, m_nNumElements)` existing elements via 6-dword struct assignment and frees `pOld` via `delete[]` (`0x006B2306`) if non-null.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /G7` computes `nSize * 24` via `lea ecx, [esi+esi*2]; add ecx, ecx (x3)`, inlines the `new[]` default constructor loop using `ebp = 0` and `[ecx+4], [ecx], [ecx-4], [ecx-8]`, emits an unrolled 6-dword copy loop reusing `ebp` then restoring `xor ebp, ebp` before the null check on `pOld`, matching all 87 instructions cleanly.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SGuiEntry24 {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nField10;
    uint32_t m_nField14;

    SGuiEntry24() {
        m_nField0C = 0;
        m_nField08 = 0;
        m_nField04 = 0;
        m_nField00 = 0;
    }
};

struct CExoArrayListGuiEntry24 {
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    SGuiEntry24* m_pElements;

    void Allocate(int32_t nSize);
};

void CExoArrayListGuiEntry24::Allocate(int32_t nSize) {
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->Assert(0x742, "../commoninclude\\exobase.h", 0);
    }

    SGuiEntry24* pOld = m_pElements;
    m_nArraySize = nSize;
    m_pElements = new SGuiEntry24[nSize];
    if (!m_pElements) {
        g_pExoBase->m_pDebug->Assert(0x747, "../commoninclude\\exobase.h", 0);
    }

    int32_t nCopyCount = (m_nArraySize < m_nNumElements) ? m_nArraySize : m_nNumElements;
    for (int32_t i = 0; i < nCopyCount; ++i) {
        m_pElements[i] = pOld[i];
    }

    if (pOld) {
        delete[] pOld;
    }
}
