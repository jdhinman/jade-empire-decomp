// Function: je_crt_004e4560
// Address:  0x004e4560 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:37:42.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4560
/*
 * Notes:
 * Subsystem & Role:
 * `CExoArrayList<CResRef>::operator[]` is a `__thiscall` bounds-checked element accessor for the Aurora engine's templated dynamic array container (`CExoArrayList<T>`, instantiated for a 16-byte element type such as `CResRef`) located in `Engine_Runtime_CRT.cpp` / `exobase.h`.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CExoArrayList<CResRef>`, storing the active element count `m_nNum` (`int32_t` at `+0x00`), allocated capacity `m_nArraySize` (`int32_t` at `+0x04`), and contiguous backing buffer `m_pElements` (`CResRef*` at `+0x08`).
 * - `nIndex` (`[esp+0x4]`): signed 32-bit zero-based element index.
 * - `g_pExoBase`: global `CExoBase*` singleton whose `m_pExoDebug` (`CExoDebug*` at `+0x08`) handles runtime assertion reporting.
 * 
 * Algorithm & Side Effects:
 * The accessor checks whether `nIndex < 0 || nIndex >= m_nNum`. If the index is out of bounds, it reports an assertion failure via `g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)`. Regardless of the assertion result (allowing debugger continuation), it computes and returns a reference to `m_pElements[nIndex]` (`m_pElements + nIndex * 16`).
 * 
 * Edge Cases & Codegen:
 * Out-of-bounds indexing triggers an assertion dialog/log in debug-enabled builds and still dereferences the computed pointer if execution continues; callers must ensure `nIndex` is within `[0, m_nNum)` and `m_pElements` is allocated. Under MSVC 7.1 `/O2`, the 16-byte element stride compiles cleanly to `shl eax, 4` followed by `add eax, DWORD PTR [esi+8]` and `ret 4`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    uint8_t m_aHeader[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int32_t m_nNum;
    int32_t m_nArraySize;
    T* m_pElements;

    T& operator[](int32_t nIndex);
};

template <typename T>
T& CExoArrayList<T>::operator[](int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}

template CResRef& CExoArrayList<CResRef>::operator[](int32_t nIndex);
