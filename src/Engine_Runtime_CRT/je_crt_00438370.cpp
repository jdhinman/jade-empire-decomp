// Function: je_crt_00438370
// Address:  0x00438370 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:43:55.536Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438370
/*
 * Notes:
 * CExoArrayList24::operator[] (55 bytes, __thiscall, 1 stack parameter, ret 0x4) is the checked subscript operator for a `CExoArrayList<T>` template instantiation with 24-byte (0x18) elements, originating from BioWare's `commoninclude/exobase.h` (line 1835 / 0x72B).
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CExoArrayList24*` with `m_nNum` (`int32_t`, active element count) at +0x00, `m_nAllocated` (`int32_t`) at +0x04, and `m_pElements` (`SExoArrayEntry24*`) at +0x08.
 * - `nIndex` ([esp+0x4]): signed 32-bit zero-based element index.
 * - `g_pExoBase`: global pointer to `CExoBase` with `CExoDebug* m_pExoDebug` at +0x08.
 * 
 * Algorithm and side effects:
 * 1. Checks whether `nIndex < 0 || nIndex >= m_nNum`.
 * 2. If out of range, invokes `g_pExoBase->m_pExoDebug->Assert(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)` (standard Aurora `EXOASSERT` macro).
 * 3. Computes `&m_pElements[nIndex]` (`m_pElements + nIndex * 24`) and returns the reference in EAX.
 * 
 * Edge cases and codegen notes:
 * - Because `Assert` is non-fatal in release builds (logging/ignoring rather than aborting), execution still falls through to index `m_pElements[nIndex]` after an assertion trigger.
 * - Under MSVC 7.1 `/O2`, `nIndex` and `this` are preserved in ESI and EDI across the conditional `Assert` call, and the 24-byte stride is emitted via `lea ecx, [esi+esi*2]; lea eax, [edx+ecx*8]`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct SExoArrayEntry24 {
    uint8_t m_data[24];
};

class CExoArrayList24 {
public:
    int32_t m_nNum;
    int32_t m_nAllocated;
    SExoArrayEntry24* m_pElements;

    SExoArrayEntry24& operator[](int32_t nIndex);
};

SExoArrayEntry24& CExoArrayList24::operator[](int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pExoDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
