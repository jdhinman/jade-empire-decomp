// Function: je_crt_004383b0
// Address:  0x004383b0 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:55:52.670Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004383b0
/*
 * Notes:
 * Instantiates `CExoArrayList<CArrayElement24>::Allocate(int nSize)` from `commoninclude\exobase.h` (assertions at lines `0x742` and `0x747`, `Engine_Runtime_CRT.cpp`, `__thiscall`, `ret 0x4`, called by `0x00438490` and `0x00439620`).
 * 
 * Key structs & offsets:
 * - `CExoArrayList24`: standard BioWare `CExoArrayList` layout (`int m_nNum` at `+0x00`, `int m_nArraySize` at `+0x04`, `CArrayElement24* m_pElement` at `+0x08`).
 * - `CArrayElement24` (24 = `0x18` bytes): three uninitialized 4-byte fields (`+0x00..+0x0b`) followed by an embedded 12-byte `CExoInnerArrayList` (`+0x0c..+0x17`) whose default constructor zeroes `m_nNum`, `m_nArraySize`, and `m_pElement` with a trivial destructor.
 * 
 * Algorithm & side effects:
 * 1. Asserts `exobase.h:0x742` via `g_pExoBase->m_pDebug->Assert` (`0x006531f0`) if `nSize <= 0`.
 * 2. Saves `pOld = m_pElement`, sets `m_nArraySize = nSize`, and allocates `new CArrayElement24[nSize]` (`operator new(nSize * 24)` at `0x006b27aa`, running the inline `CExoInnerArrayList()` zero-init loop over offsets `+0x0c`, `+0x10`, `+0x14` of each 24-byte element).
 * 3. Asserts `exobase.h:0x747` if allocation returns `NULL`.
 * 4. Copies `min(m_nArraySize, m_nNum)` elements (6 dwords each) from `pOld` into `m_pElement`.
 * 5. Frees `pOld` via `delete[] pOld` (`0x006b2306`) if non-null.
 * 
 * Compiler codegen notes:
 * - Modeling `+0x0c..+0x17` as an embedded `CExoInnerArrayList` with body assignments (`m_nNum = 0; m_nArraySize = 0; m_pElement = 0;`) shifts the compiler's IV pointer base to `eax + 0x14` (`mov [ecx-8], [ecx-4], [ecx]`), matching all 85 instructions verbatim under `/O2 /G7`.
 */

struct CExoDebug {
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

struct CExoBase {
    uint8_t m_aPad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoInnerArrayList {
    int m_nNum;
    int m_nArraySize;
    void* m_pElement;

    CExoInnerArrayList() {
        m_nNum = 0;
        m_nArraySize = 0;
        m_pElement = 0;
    }
};

struct CArrayElement24 {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    CExoInnerArrayList m_aSubList; // +0x0c..+0x17
};

struct CExoArrayList24 {
    int m_nNum;
    int m_nArraySize;
    CArrayElement24* m_pElement;

    void Allocate(int nSize);
};

void CExoArrayList24::Allocate(int nSize)
{
    if (nSize <= 0) {
        g_pExoBase->m_pDebug->Assert(0x742, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    CArrayElement24* pOld = m_pElement;
    m_nArraySize = nSize;
    m_pElement = new CArrayElement24[nSize];
    if (!m_pElement) {
        g_pExoBase->m_pDebug->Assert(0x747, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }

    int nCopy = (m_nArraySize < m_nNum) ? m_nArraySize : m_nNum;
    for (int i = 0; i < nCopy; i++) {
        m_pElement[i] = pOld[i];
    }

    if (pOld) {
        delete[] pOld;
    }
}
